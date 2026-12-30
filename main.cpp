#include "gfxlib/gfx.hpp"
#include <iostream>
#include <format>
using namespace std;

const int screenw = 240, screenh = 200;
GFX gfx;
Container scene;

void mainloop() {
	gfx.init(screenw*4, screenh*4);
	gfx.resizable();
	gfx.usebuffer(screenw, screenh);

	while (!gfx.shouldquit()) {
		ClearBackground(BLACK);

		// interface actions
		if (IsKeyDown(KEY_Q))
			break;

			
		// draw
		scene.paint(0, 0);
		gfx.font.selected = 0;
		gfx.print("hello world!", 10, 10);
		gfx.flip();
	}

	gfx.destroy();
}

int main() {
	printf("starting dmap...\n");

	mainloop();
}
