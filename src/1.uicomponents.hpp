#pragma once
#include "dmapper.hpp"

// === UI Component Base Class ===
struct UIComponent : Container {
	bool visible = true;
	int width = 10, height = 10;
	shared_ptr<ShapeRectangle> bg = make_shared<ShapeRectangle>();

	UIComponent() {
		bg->id = "background";
		bg->color = COL_BG;
		append(bg);
	}

	virtual void reflow() {}
	virtual void refresh() {}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		bg->x = bg->y = 0;
		bg->width = width, bg->height = height;
		Container::paint(xoff, yoff);
	}

	virtual int collide(int xoff, int yoff) {
		return xoff >= x && yoff >= y && xoff < x + width && yoff < y + height;
	}
};


// === Title Bar Panel ===
struct TitleBar : UIComponent {
	string statustext = "hello world!";

	TitleBar() {
		height = 16;
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		UIComponent::paint(xoff, yoff);
		gfx.font.selected = 13;
		gfx.print(statustext, xoff + x + 2, yoff + y + 2);
	}
};


// === Tile Preview Box ===
struct TilePreview : UIComponent {
	int index = 0, scale = 2;
	
	TilePreview() {
		id = "tilepreview";
		bg->color = COL_BGGRAY;
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		width = height = state.tileset.tilew * scale;
		UIComponent::paint(xoff, yoff);
		// draw tile pixel data directly
		if (index >= (int)state.tileset.tiles.size())
			return;
		auto  tilew   = state.tileset.tilew;
		auto& imgdata = state.tileset.tiles.at(index).data;
		for (int xx = 0; xx < tilew; xx++)
		for (int yy = 0; yy < tilew; yy++) {
			int palindex = imgdata.at(yy * tilew + xx);
			auto col = state.palette.getcolor(palindex);
			DrawRectangle(xoff + x + xx*scale, yoff + y + yy*scale, scale, scale, col);
		}
	}
};

// === Tile Selector Panel ===
struct TileSelector : UIComponent {
	const int scale = 2;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();

	TileSelector() {
		width = height = 100;

		selectbox->id = "selectbox";
		selectbox->width = selectbox->height = 16 * scale;
		selectbox->color = COL_HIGHLIGHT;
		append(selectbox);

		refresh();
	}

	virtual void refresh() {
		auto tilew = state.tileset.tilew;
		width = (1 + (tilew + 1) * 8) * scale;
		selectbox->width = selectbox->height = (tilew + 2) * scale;
		remove("tilepreview");
		for (int i = 0; i < (int)state.tileset.tiles.size(); i++) {
			auto box = make_shared<TilePreview>();
			box->x = (1 + i * (tilew+1)) * scale;
			box->y = 1 * scale;
			box->index = i;
			append(box);
		}
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		selectbox->x = state.tile1 * (state.tileset.tilew + 1) * 2;
		UIComponent::paint(xoff, yoff);
	}

	int click(int xoff, int yoff) {
		for (auto c : children) {
			if (auto tile = dynamic_pointer_cast<TilePreview>(c))
				if (tile->collide(xoff - x, yoff - y))
					return state.tile1 = tile->index, true;
		}
		return false;
	}
};


// === Map Selector Line ===
struct MapSelectLine : UIComponent {
	int index = 0;
	string name;

	MapSelectLine() {
		height = 16;
		bg->color = GRAY;
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		UIComponent::paint(xoff, yoff);
		int pad = SCREEN_PADDING;
		gfx.font.selected = 13;
		auto col = index == state.map1 ? COL_HIGHLIGHT : WHITE;
		gfx.print(name, xoff + x + pad + 6, yoff + y + pad, col);
	}
};

// === Map Select Panel ===
struct MapSelector : UIComponent {
	static const int pad = SCREEN_PADDING;

	MapSelector() {
		width  = 100;
		height = 200;
		refresh();
	}

	virtual void refresh() {
		remove("mapline");
		for (int i = 0; i < (int)state.tilemaps.maps.size(); i++) {
			auto box = make_shared<MapSelectLine>();
			box->id = "mapline";
			box->x = pad;
			box->y = pad + i * (box->height + pad);
			box->index = i;
			box->name = state.tilemaps.maps.at(i).name;
			append(box);
		}
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		for (auto p : children)
			if (auto mline = dynamic_pointer_cast<MapSelectLine>(p))
				mline->width = width - pad*2;
		UIComponent::paint(xoff, yoff);
	}

	int click(int xoff, int yoff) {
		for (auto p : children)
			if (auto mline = dynamic_pointer_cast<MapSelectLine>(p))
				if (mline->collide(xoff - x, yoff - y))
					return state.map1 = mline->index, true;
		return false;
	}
};


// === Palette Selector Panel ===
struct PaletteSelector : UIComponent {
	struct ColorBox : UIComponent { int index = 0; };
	const int tilew = 16;
	int transparent = 0;
	shared_ptr<ShapeRectangle> selectbox1     = make_shared<ShapeRectangle>();
	shared_ptr<ShapeRectangle> selectbox2     = make_shared<ShapeRectangle>();
	shared_ptr<ShapeCircle>    transparentbox = make_shared<ShapeCircle>();

	PaletteSelector() {
		const int pad = SCREEN_PADDING;
		height = pad*2 + tilew + tilew/2;

		transparentbox->id = "transparentbox";
		transparentbox->radius = tilew/2;
		transparentbox->y = tilew + pad;
		transparentbox->color = COL_HIGHLIGHT3;
		append(transparentbox);

		selectbox2->id = "selectbox2";
		selectbox2->width = selectbox2->height = tilew + pad*2;
		selectbox2->color = COL_HIGHLIGHT2;
		append(selectbox2);

		selectbox1->id = "selectbox1";
		selectbox1->width = selectbox1->height = tilew + pad*2;
		selectbox1->color = COL_HIGHLIGHT;
		append(selectbox1);

		refresh();
	}

	virtual void refresh() {
		remove("color");
		const int pad = SCREEN_PADDING;
		for (size_t i = 0; i < state.palette.colors.size(); i++) {
			auto box = make_shared<ColorBox>();
			box->id = "color";
			box->width = box->height = tilew;
			box->x = pad + i * (tilew + pad);
			box->y = pad;
			box->bg->color = state.palette.getcolor(i);
			box->index = i;
			append(box);
		}
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		const int pad = SCREEN_PADDING;
		transparentbox->x = state.palette.transparent * (tilew + pad) + tilew/2 + pad;
		transparentbox->color = state.palette.transparent == -1 ? BLANK : COL_HIGHLIGHT3;
		selectbox1->x = state.color1 * (tilew + pad);
		selectbox2->x = state.color2 * (tilew + pad);
		UIComponent::paint(xoff, yoff);
	}

	int click(int xoff, int yoff, int btn) {
		if (!visible)  return false;
		for (auto c : children)
			if (auto box = dynamic_pointer_cast<ColorBox>(c))
				if (box->collide(xoff - x, yoff - y)) {
					if (btn == 1 && state.modctrl)
						state.palette.transparent = state.palette.transparent == box->index ? -1 : box->index;
					else if (btn == 1)
						state.color1 = box->index;
					else if (btn == 2)
						state.color2 = box->index;
					return true;
				}
		return false;
	}
};


// === Pixel Grid for Drawing ===
struct PixelGrid : UIComponent {
	int zoom = 10;
	bool showgrid = false;

	virtual void reflow() {
		width = height = zoom * state.tileset.tilew;
	}

	Tileset::Tile* currenttile() {
		if (state.tile1 < (int)state.tileset.tiles.size())
			return &state.tileset.tiles.at(state.tile1);
		return NULL;
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible || !currenttile())  return;
		// UIComponent::paint(xoff, yoff);
		// draw image as a grid of rectangles
		auto& imgdata = currenttile()->data;
		for (int yy = 0; yy < state.tileset.tilew; yy++)
		for (int xx = 0; xx < state.tileset.tilew; xx++) {
			int palindex = imgdata.at(yy * state.tileset.tilew + xx);
			auto col = state.palette.getcolor(palindex);
			int x1 = xoff+x + xx*zoom;
			int y1 = yoff+y + yy*zoom;
			DrawRectangle(x1, y1, zoom, zoom, col);
			if (showgrid)
				DrawRectangleLines(x1, y1, zoom, zoom, COL_GRID);
		}
	}

	int click(int xoff, int yoff, int btn) {
		if (!visible || !collide(xoff, yoff) || !currenttile())
			return false;
		int px = (xoff - x) / zoom, py = (yoff - y) / zoom;
		int pxpos = py * state.tileset.tilew + px;
		currenttile()->data.at(pxpos) = btn == 2 ? state.color2 : state.color1;
		return true;
	}
};


// === Drawing Panel ===
struct DrawPanel : UIComponent {
	const int ZOOM_MAX = 20;
	shared_ptr<PixelGrid> pixelgrid = make_shared<PixelGrid>();
	int drawing = 0;

	DrawPanel() {
		bg->color = COL_BGGRAY;
		pixelgrid->id = "pixelgrid";
		pixelgrid->zoom = ZOOM_MAX;
		append(pixelgrid);
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		pixelgrid->reflow();
		pixelgrid->x = (width  - pixelgrid->width ) / 2;
		pixelgrid->y = (height - pixelgrid->height) / 2;
		BeginScissorMode(xoff + x, yoff + y, width, height);
		UIComponent::paint(xoff, yoff);
		EndScissorMode();
	}

	int mousedown(int xoff, int yoff, int btn) {
		if (!visible || !collide(xoff, yoff) || drawing)
			return false;
		drawing = btn;
		return true;
	}

	int mouseup(int xoff, int yoff) {
		drawing = 0;
		return false;
	}

	int mousemove(int xoff, int yoff) {
		if (!visible || !drawing)
			return false;
		return pixelgrid->click(xoff - x, yoff - y, drawing);
	}

	int mousescroll(int xoff, int yoff, int dir) {
		if (!visible || !dir || !collide(xoff, yoff))
			return false;
		if (dir >= 1)
			pixelgrid->zoom = min(ZOOM_MAX, pixelgrid->zoom+1);
		else if (dir <= -1)
			pixelgrid->zoom = max(1, pixelgrid->zoom-1);
		return true;
	}
};


// === Map Grid ===
struct MapGrid : UIComponent {
	Texture texture;
	int zoom = 2;
	bool showgrid = true;

	virtual void reflow() {
		if (!currentmap())
			return width = height = 0, void();
		auto& tmap = *currentmap();
		width  = tmap.width  * state.tileset.tilew * zoom;
		height = tmap.height * state.tileset.tilew * zoom;
	}

	Tilemap* currentmap() {
		if (state.map1 < (int)state.tilemaps.maps.size())
			return &state.tilemaps.maps.at(state.map1);
		return NULL;
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible || !currentmap())  return;
		// UIComponent::paint(xoff, yoff);
		// get tile data and setup
		auto& tmap = *currentmap();
		int tilew = state.tileset.tilew;
		int tile = 0;
		Vector2   origin = { 0, 0 };
		Rectangle src = { 0, 0, float(tilew), float(tilew) };
		Rectangle dst = { 0, 0, float(tilew*zoom), float(tilew*zoom) };
		// paint the map with zoom factor
		for (int yy = 0; yy < tmap.height; yy++)
		for (int xx = 0; xx < tmap.width;  xx++) {
			tile = tmap.data.at(yy * tmap.width + xx) - 1;
			src.x = (tile % 8) * tilew;
			src.y = (tile / 8) * tilew;
			dst.x = xoff + x + xx*tilew*zoom;
			dst.y = yoff + y + yy*tilew*zoom;
			if (tile >= 0)
				DrawTexturePro(texture, src, dst, origin, 0, WHITE);
			if (showgrid)
				DrawRectangleLines(dst.x, dst.y, dst.width, dst.height, COL_GRID);
		}
	}

	int click(int xoff, int yoff, int btn) {
		if (!visible || !collide(xoff, yoff) || !currentmap())
			return false;
		int tilew = state.tileset.tilew;
		auto& tmap = *currentmap();
		int tx = (xoff - x) / (tilew * zoom);
		int ty = (yoff - y) / (tilew * zoom);
		int tpos = ty * tmap.width + tx;
		// printf("clicked: %d %d - %d\n", tx, ty, tpos);
		tmap.data.at(tpos) = btn == 2 ? 0 : state.tile1 + 1;
		return true;
	}
};


// === Map Panel ===
struct MapPanel : UIComponent {
	const int ZOOM_MAX = 6;
	shared_ptr<MapGrid> mapgrid = make_shared<MapGrid>();
	Texture2D texture;
	int drawing = 0;
	Vector2 panstartgrid, panstartmouse;

	MapPanel() {
		visible = false;
		bg->color = COL_BGGRAY;
		append(mapgrid);
	}

	virtual void refresh() {
		printf("Rebuilding tileset...\n");
		UnloadTexture(texture);
		// create new image for drawing
		int tw = state.tileset.tilew * 8;
		int th = state.tileset.tilew * ceil(state.tileset.tiles.size() / 8.0);
		Image img = GenImageColor(tw, th, BLACK);
		// draw tiles to image
		int tilew = state.tileset.tilew;
		for (size_t tt = 0; tt < state.tileset.tiles.size(); tt++) {
			auto& tile = state.tileset.tiles.at(tt);
			int ypos = (tt / 8) * tilew;
			int xpos = (tt % 8) * tilew;
			for (int yy = 0; yy < tilew; yy++)
			for (int xx = 0; xx < tilew; xx++) {
				int palindex = tile.data.at(yy * tilew + xx);
				auto col = state.palette.getcolor(palindex);
				ImageDrawPixel(&img, xpos + xx, ypos + yy, col);
			}
		}
		// create texture
		texture = LoadTextureFromImage(img);
		mapgrid->texture = texture;
		UnloadImage(img);
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		mapgrid->reflow();
		mapgrid->x = min(float(width  / 2), mapgrid->x);
		mapgrid->y = min(float(height / 2), mapgrid->y);
		mapgrid->x = max(float(width  / 2 - mapgrid->width ), mapgrid->x);
		mapgrid->y = max(float(height / 2 - mapgrid->height), mapgrid->y);
		BeginScissorMode(xoff + x, yoff + y, width, height);
		UIComponent::paint(xoff, yoff);
		EndScissorMode();
		// DrawTextureEx(texture, { xoff+x+5, yoff+y+5 }, 0, 2, WHITE);
	}

	int mousedown(int xoff, int yoff, int btn) {
		if (!visible || !collide(xoff, yoff) || drawing)
			return false;
		drawing = btn;
		if (drawing == 3)
			panstartgrid  = { mapgrid->x, mapgrid->y },
			panstartmouse = { xoff - x, yoff - y };
		return true;
	}

	int mouseup(int xoff, int yoff) {
		drawing = 0;
		return false;
	}

	int mousemove(int xoff, int yoff) {
		if (!visible || !drawing)
			return false;
		else if (drawing == 3) {
			mapgrid->x = panstartgrid.x + ((xoff - x) - panstartmouse.x);
			mapgrid->y = panstartgrid.y + ((yoff - y) - panstartmouse.y);
			return true;
		}
		else
			return mapgrid->click(xoff - x, yoff - y, drawing);
	}

	int mousescroll(int xoff, int yoff, int dir) {
		if (!visible || !dir || !collide(xoff, yoff))
			return false;
		if (dir >= 1)
			mapgrid->zoom = min(ZOOM_MAX, mapgrid->zoom+1);
		else if (dir <= -1)
			mapgrid->zoom = max(1, mapgrid->zoom-1);
		return true;
	}
};
