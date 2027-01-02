#pragma once
#include "dmapper.hpp"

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
