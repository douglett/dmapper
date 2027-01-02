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

	virtual void refresh() {}

	virtual void reflow() {
		bg->x = bg->y = 0;
		bg->width = width, bg->height = height;
	}

	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		reflow();
		Container::paint(xoff, yoff);
	}

	virtual int collide(int xoff, int yoff) {
		return xoff >= x && yoff >= y && xoff < x + width && yoff < y + height;
	}
};


// === Button ===
struct Button : UIComponent {
	const int pad = SCREEN_PADDING;
	string text;

	Button() {
		bg->color = GRAY;
	}

	virtual void reflow() {
		int len = max(1, (int)text.size());
		auto& font = gfx.font.font();
		width  = pad*4 + len * font.charw;
		height = pad*2 + font.charh;
		UIComponent::reflow();
	}
	
	virtual void paint(int xoff, int yoff) {
		if (!visible)  return;
		UIComponent::paint(xoff, yoff);
		gfx.print(text, xoff+x+pad*2, yoff+y+pad, WHITE);
		DrawRectangleLines(xoff+x, yoff+y, width, height, WHITE);
	}
};


// === Button Drawer ===
struct ButtonDrawer : UIComponent {
	const int pad = SCREEN_PADDING;
	int optcount = 0;

	ButtonDrawer() {
		bg->color = RED;
	}

	void setbuttons(const vector<string>& options) {
		optcount = options.size();
		for (int i = 0; i < optcount; i++) {
			auto btn = make_shared<Button>();
			btn->text = options.at(i);
			append(btn);
		}
	}

	virtual void reflow() {
		int xx = pad;
		for (auto p : children)
			if (auto btn = dynamic_pointer_cast<Button>(p)) {
				btn->reflow();
				btn->y = pad;
				btn->x = xx;
				xx += btn->width + pad;
				height = btn->height + pad*2;
			}
		width = xx;
		UIComponent::reflow();
	}

	int click(int xoff, int yoff, int btn) {
		if (btn != 1)  return false;
		int index = 0;
		for (auto c : children)
			if (auto btn = dynamic_pointer_cast<Button>(c)) {
				index++;
				if (btn->collide(xoff - x, yoff - y))
					return index;
			}
		return false;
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
	shared_ptr<ButtonDrawer>   buttons   = make_shared<ButtonDrawer>();

	TileSelector() {
		width = height = 100;

		selectbox->id = "selectbox";
		selectbox->width = selectbox->height = 16 * scale;
		selectbox->color = COL_HIGHLIGHT;
		append(selectbox);

		buttons->setbuttons({ "new", "del" });
		buttons->x = buttons->y = 50;
		append(buttons);

		refresh();
	}

	virtual void refresh() {
		auto tilew = state.tileset.tilew;
		width = (1 + (tilew + 1) * 8) * scale;
		selectbox->width = selectbox->height = (tilew + 2) * scale;
		
		reflow();
		int yy = buttons->y + buttons->height + SCREEN_PADDING;
		selectbox->y = yy - SCREEN_PADDING;
		
		remove("tilepreview");
		for (int i = 0; i < (int)state.tileset.tiles.size(); i++) {
			auto box = make_shared<TilePreview>();
			box->x = (1 + i * (tilew+1)) * scale;
			box->y = yy;
			box->index = i;
			append(box);
		}
	}

	virtual void reflow() {
		int pad = SCREEN_PADDING;
		buttons->reflow();
		buttons->x = width - buttons->width - pad;
		buttons->y = pad;
		selectbox->x = state.tile1 * (state.tileset.tilew + 1) * 2;
		selectbox->color = state.tileset.tiles.size() == 0 ? BLANK : COL_HIGHLIGHT;
		UIComponent::reflow();
	}

	int click(int xoff, int yoff, int btn) {
		// click buttons
		if (int bindex = buttons->click(xoff - x, yoff - y, btn)) {
			// printf("tileselector btn %d\n", bindex);
			if (bindex == 1)
				state.tileset.add();
			else if (bindex == 2 && state.modctrl)
				state.tileset.remove(state.tile1);
			return true;
		}

		// change selected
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
	shared_ptr<ButtonDrawer> buttons = make_shared<ButtonDrawer>();

	MapSelector() {
		width  = 100;
		height = 200;
		buttons->setbuttons({ "new", "del" });
		append(buttons);
		refresh();
	}

	virtual void refresh() {
		reflow();
		int yy = buttons->y + buttons->height + pad;

		remove("mapline");
		for (int i = 0; i < (int)state.tilemaps.maps.size(); i++) {
			auto box = make_shared<MapSelectLine>();
			box->id = "mapline";
			box->x = pad;
			box->y = yy + i * (box->height + pad);
			box->index = i;
			box->name = state.tilemaps.maps.at(i).name;
			append(box);
		}
	}

	virtual void reflow() {
		buttons->reflow();
		buttons->x = width - buttons->width - pad;
		buttons->y = pad;

		for (auto p : children)
			if (auto mline = dynamic_pointer_cast<MapSelectLine>(p))
				mline->width = width - pad*2;
		UIComponent::reflow();
	}

	int click(int xoff, int yoff, int btn) {
		// button click
		if (int index = buttons->click(xoff - x, yoff - y, btn)) {
			if (index == 1)
				state.tilemaps.add();
			else if (index == 2 && state.modctrl)
				state.tilemaps.remove(state.map1);
			return true;
		}
		// map row click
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

	virtual void reflow() {
		const int pad = SCREEN_PADDING;
		transparentbox->x = state.palette.transparent * (tilew + pad) + tilew/2 + pad;
		transparentbox->color = state.palette.transparent == -1 ? BLANK : COL_HIGHLIGHT3;
		selectbox1->x = state.color1 * (tilew + pad);
		selectbox2->x = state.color2 * (tilew + pad);
		UIComponent::reflow();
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
