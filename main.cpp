#include "gfxlib/gfx.hpp"
#include <iostream>
#include <format>
using namespace std;

const int screenw = 800, screenh = 600;
GFX gfx;

struct TitleBar : Container {
	shared_ptr<ShapeRectangle> bg = make_shared<ShapeRectangle>();

	TitleBar() {
		bg->width = screenw;
		bg->height = 16;
		bg->color = BLUE;
		append(bg);
	}

	virtual void paint(int xpos, int ypos) {
		bg->width = GetScreenWidth();
		Container::paint(xpos, ypos);
	}
};

struct TileSelector : Container {
	const int scale = 2, tilew = 16;
	shared_ptr<ShapeRectangle> 
		bg        = make_shared<ShapeRectangle>(),
		selectbox = make_shared<ShapeRectangle>();
	int selected = 3;

	TileSelector() {
		y = 18;

		bg->width = (1 + (tilew+1) * 8) * scale;
		bg->height = 100;
		bg->color = BLUE;
		append(bg);

		selectbox->width = selectbox->height = (tilew + 2) * scale;
		selectbox->color = RED;
		append(selectbox);

		for (int i = 0; i < 8; i++) {
			auto box = make_shared<ShapeRectangle>();
			box->width = box->height = tilew * scale;
			box->x = (1 + i * (tilew+1)) * scale;
			box->y = 1 * scale;
			box->color = GRAY;
			append(box);
		}
	}

	virtual void paint(int xpos, int ypos) {
		bg->height = GetScreenHeight() - y - 2;
		selectbox->x = selected * (tilew+1) * 2;
		Container::paint(xpos, ypos);
	}
};

TileSelector  tileselector;
TitleBar      titlebar;

void mainloop() {
	gfx.init(screenw, screenh);
	gfx.resizable();
	// gfx.usebuffer(screenw, screenh);

	while (!gfx.shouldquit()) {
		ClearBackground(BLACK);

		// interface actions
		if (IsKeyDown(KEY_Q))
			break;

			
		// draw
		titlebar.paint(0, 0);
		tileselector.paint(0, 0);
		gfx.font.selected = 0;
		gfx.print("hello world!", 2, 2);
		gfx.flip();
	}

	gfx.destroy();
}

int main() {
	printf("starting dmap...\n");

	mainloop();
}
