#pragma once
#include "dmapper.hpp"

// === UI Component Base Class ===
struct UIComponent : Container {
	int width = 10, height = 10;
	shared_ptr<ShapeRectangle> bg = make_shared<ShapeRectangle>();

	UIComponent() {
		bg->id = "background";
		bg->color = COL_BG;
		append(bg);
	}

	virtual void paint(int xoff, int yoff) {
		bg->x = bg->y = 0;
		bg->width = width, bg->height = height;
		Container::paint(xoff, yoff);
	}

	virtual int click(int xoff, int yoff) {
		return xoff >= x && yoff >= y && xoff < x + width && yoff < y + height;
	}
};


// === Title Bar Panel ===
struct TitleBar : UIComponent {
	GFX gfx;
	string statustext = "hello world!";

	TitleBar() {
		height = 16;
	}

	virtual void paint(int xoff, int yoff) {
		UIComponent::paint(xoff, yoff);
		gfx.font.selected = 13;
		gfx.print(statustext, xoff + x + 2, yoff + y + 2);
	}
};


// === Tile Selector Panel ===
struct TileSelector : UIComponent {
	struct Tile : UIComponent { int index = 0; };
	const int scale = 2, tilew = 16;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();
	int selected = 0;

	TileSelector() {
		width  = (1 + (tilew+1) * 8) * scale;
		height = 100;

		selectbox->width = selectbox->height = (tilew + 2) * scale;
		selectbox->color = COL_HIGHLIGHT;
		append(selectbox);

		for (int i = 0; i < 8; i++) {
			auto box = make_shared<Tile>();
			box->width = box->height = tilew * scale;
			box->x = (1 + i * (tilew+1)) * scale;
			box->y = 1 * scale;
			box->bg->color = COL_BGGRAY;
			box->index = i;
			append(box);
		}
	}

	virtual void paint(int xoff, int yoff) {
		selectbox->x = selected * (tilew+1) * 2;
		UIComponent::paint(xoff, yoff);
	}

	virtual int click(int xoff, int yoff) {
		for (auto c : children) {
			if (auto tile = dynamic_pointer_cast<Tile>(c))
				if (tile->click(xoff - x, yoff - y))
					return selected = tile->index, true;
		}
		return false;
	}
};


// === Palette Selector Panel ===
struct PaletteSelector : UIComponent {
	struct ColorBox : UIComponent { int index = 0; };
	const int tilew = 16;
	int selected = 0, transparent = 0;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();
	shared_ptr<ShapeCircle> transparentbox = make_shared<ShapeCircle>();

	PaletteSelector() {
		const int pad = SCREEN_PADDING;
		height = pad*2 + tilew + tilew/2;

		transparentbox->radius = tilew/2;
		transparentbox->y = tilew + pad;
		transparentbox->color = COL_HIGHLIGHT3;
		append(transparentbox);

		selectbox->width = selectbox->height = tilew + pad*2;
		selectbox->color = COL_HIGHLIGHT;
		append(selectbox);

		for (size_t i = 0; i < ARQ16.colors.size(); i++) {
			auto box = make_shared<ColorBox>();
			box->width = box->height = tilew;
			box->x = pad + i * (tilew + pad);
			box->y = pad;
			box->bg->color = ARQ16.getcolor(i);
			box->index = i;
			append(box);
		}
	}

	virtual void paint(int xoff, int yoff) {
		const int pad = SCREEN_PADDING;
		transparentbox->x = transparent * (tilew + pad) + tilew/2 + pad;
		selectbox->x = selected * (tilew + pad);
		UIComponent::paint(xoff, yoff);
	}

	virtual int click(int xoff, int yoff) {
		for (auto c : children)
			if (auto box = dynamic_pointer_cast<ColorBox>(c))
				if (box->click(xoff - x, yoff - y)) {
					if (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))
						transparent = box->index;
					else
						selected = box->index;
					return true;
				}
		return false;
	}
};


// === Pixel Grid for Drawing ===
struct PixelGrid : UIComponent {
	int zoom = 10, imgwidth = 16, imgheight = 16;
	vector<uint32_t> imgdata;

	PixelGrid() {
		imgdata.resize(imgwidth * imgheight, 0);
		width  = zoom * imgwidth;
		height = zoom * imgheight;
	}

	virtual void paint(int xoff, int yoff) {
		for (int yy = 0; yy < imgheight; yy++)
		for (int xx = 0; xx < imgwidth;  xx++) {
			int palindex = imgdata.at(yy * imgwidth + xx);
			auto col = ARQ16.getcolor(palindex);
			DrawRectangle(xoff+x + xx*zoom, yoff+y + yy*zoom, zoom, zoom, col);
		}
	}

	virtual int click(int xoff, int yoff) {
		if (!UIComponent::click(xoff, yoff))
			return false;
		int px = (xoff - x) / zoom, py = (yoff - y) / zoom;
		int pxpos = py * imgwidth + px;
		imgdata.at(pxpos) = 1;
		return true;
	}
};


// === Drawing Panel ===
struct DrawPanel : UIComponent {
	shared_ptr<PixelGrid> pixelgrid = make_shared<PixelGrid>();

	DrawPanel() {
		bg->color = COL_BGGRAY;
		append(pixelgrid);
	}

	virtual void paint(int xoff, int yoff) {
		pixelgrid->x = (width  - pixelgrid->width ) / 2;
		pixelgrid->y = (height - pixelgrid->height) / 2;
		UIComponent::paint(xoff, yoff);
	}

	virtual int click(int xoff, int yoff) {
		return pixelgrid->click(xoff - x, yoff - y);
	}
};
