#include "gfxlib/gfx.hpp"
#include <iostream>
#include <format>
using namespace std;

const int SCREEN_PADDING = 2;
GFX gfx;

struct Palette { string name, info; vector<uint32_t> colors; };
Palette ARQ16 = { "ARQ16", "By ENDESGA", {
	0xffffff, 0xffd19d, 0xaeb5bd, 0x4d80c9, 0xe93841, 0x100820, 0x511e43, 0x054494,
	0xf1892d, 0x823e2c, 0xffa9a9, 0x5ae150, 0xffe947, 0x7d3ebf, 0xeb6c82, 0x1e8a4c } };

struct UIComponent : Container {
	int width = 10, height = 10;
	shared_ptr<ShapeRectangle> bg = make_shared<ShapeRectangle>();

	UIComponent() {
		bg->id = "background";
		bg->color = BLUE;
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

struct TitleBar : UIComponent {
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

struct TileSelector : UIComponent {
	struct Tile : UIComponent { int index = 0; };
	const int scale = 2, tilew = 16;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();
	int selected = 0;

	TileSelector() {
		width  = (1 + (tilew+1) * 8) * scale;
		height = 100;

		selectbox->width = selectbox->height = (tilew + 2) * scale;
		selectbox->color = RED;
		append(selectbox);

		for (int i = 0; i < 8; i++) {
			auto box = make_shared<Tile>();
			box->width = box->height = tilew * scale;
			box->x = (1 + i * (tilew+1)) * scale;
			box->y = 1 * scale;
			box->bg->color = GRAY;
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

struct PaletteSelector : UIComponent {
	struct ColorBox : UIComponent { int index = 0; };
	const int tilew = 16;
	int selected = 0, transparent = 0;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();
	shared_ptr<ShapeCircle> transparentbox = make_shared<ShapeCircle>();

	PaletteSelector() {
		height = 50;

		const int pad = SCREEN_PADDING;
		transparentbox->radius = tilew/2;
		transparentbox->y = tilew + pad;
		transparentbox->color = GREEN;
		append(transparentbox);

		selectbox->width = selectbox->height = tilew + pad*2;
		selectbox->color = RED;
		append(selectbox);

		auto& pal = ARQ16;
		for (size_t i = 0; i < pal.colors.size(); i++) {
			auto box = make_shared<ColorBox>();
			box->width = box->height = tilew;
			box->x = pad + i * (tilew + pad);
			box->y = pad;
			auto c = pal.colors[i];
			box->bg->color = Color{ uint8_t(c>>16), uint8_t((c>>8)&0xff), uint8_t(c&0xff), 255 };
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

TitleBar         titlebar;
TileSelector     tileselector;
PaletteSelector  paletteselector;

void layout() {
	const int
		screenw = GetScreenWidth(), 
		screenh = GetScreenHeight(),
		pad     = SCREEN_PADDING;
	// position title bar
	titlebar.x = titlebar.y = pad;
	titlebar.width = screenw - titlebar.x - pad;
	// position tileselector
	tileselector.x = pad;
	tileselector.y = titlebar.y + titlebar.height + pad;
	tileselector.height = screenh - tileselector.y - pad;
	// position palette selector
	paletteselector.x = tileselector.x + tileselector.width + pad;
	paletteselector.y = titlebar.y + titlebar.height + pad;
	paletteselector.width = screenw - paletteselector.x - pad;
}

void mainloop() {
	gfx.init(800, 600);
	gfx.resizable();
	SetWindowMinSize(400, 300);
	// gfx.usebuffer(screenw, screenh);

	Vector2 mpos = { 0, 0 };

	while (!gfx.shouldquit()) {
		ClearBackground(BLACK);

		// interface actions
		if (IsKeyDown(KEY_Q))
			break;
		
		// click actions
		mpos = GetMousePosition();
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			printf("click: %d, %d\n", int(mpos.x), int(mpos.y));
			tileselector.click(mpos.x, mpos.y);
			paletteselector.click(mpos.x, mpos.y);
		}
			
		// draw
		layout();
		titlebar.paint(0, 0);
		tileselector.paint(0, 0);
		paletteselector.paint(0, 0);
		DrawCircleV(mpos, 10, GREEN);
		gfx.flip();
	}

	gfx.destroy();
}

int main() {
	printf("starting dmap...\n");

	mainloop();
}
