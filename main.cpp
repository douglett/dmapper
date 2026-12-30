#include "gfxlib/gfx.hpp"
#include <iostream>
#include <format>
using namespace std;

const int SCREEN_PADDING = 2;
GFX gfx;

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
	PaletteSelector() {
		height = 50;
	}

	virtual void paint(int xoff, int yoff) {
		UIComponent::paint(xoff, yoff);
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
