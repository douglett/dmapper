#include "gfxlib/gfx.hpp"
#include <iostream>
#include <format>
using namespace std;

const int screenw = 800, screenh = 600;
GFX gfx;

struct UIComponent : Container {
	int width = 10, height = 10;
	shared_ptr<ShapeRectangle> bg = make_shared<ShapeRectangle>();

	UIComponent() {
		bg->id = "background";
		bg->color = BLUE;
		append(bg);
	}

	virtual void paint(int xpos, int ypos) {
		bg->x = bg->y = 0;
		bg->width = width, bg->height = height;
		Container::paint(xpos, ypos);
	}

	virtual int click(int xpos, int ypos) {
		return xpos >= x && ypos >= y && xpos < x + width && ypos < y + height;
	}
};

struct TitleBar : UIComponent {
	TitleBar() : UIComponent() {
		height = 16;
	}

	virtual void paint(int xpos, int ypos) {
		width = GetScreenWidth();
		UIComponent::paint(xpos, ypos);
	}
};

struct TileSelector : UIComponent {
	struct Tile : UIComponent { int index = 0; };
	const int scale = 2, tilew = 16;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();
	int selected = 3;

	TileSelector() {
		y      = 18;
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

	virtual void paint(int xpos, int ypos) {
		height = GetScreenHeight() - y - 2;
		selectbox->x = selected * (tilew+1) * 2;
		UIComponent::paint(xpos, ypos);
	}

	virtual int click(int xpos, int ypos) {
		for (auto c : children) {
			if (auto tile = dynamic_pointer_cast<Tile>(c))
				if (tile->click(xpos - x, ypos - y))
					return selected = tile->index, true;
		}
		return false;
	}
};

TileSelector  tileselector;
TitleBar      titlebar;

void mainloop() {
	gfx.init(screenw, screenh);
	gfx.resizable();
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
		titlebar.paint(0, 0);
		tileselector.paint(0, 0);
		gfx.font.selected = 0;
		gfx.print("hello world!", 2, 2);
		DrawCircleV(mpos, 10, GREEN);
		gfx.flip();
	}

	gfx.destroy();
}

int main() {
	printf("starting dmap...\n");

	mainloop();
}
