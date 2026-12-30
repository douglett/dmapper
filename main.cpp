#include "gfxlib/gfx.hpp"
#include <iostream>
#include <format>
using namespace std;

// void mainloop() {
// 	gfx.init(screenw*4, screenh*4);
// 	gfx.resizable();
// 	gfx.usebuffer(screenw, screenh);
	
// 	gfx.loadtexture("sprites", "assets/sprites.png");
// 	shipptr = make_shared<Sprite>();
// 	auto& ship = *shipptr;
// 		ship.tsource("sprites", 16, 0);
// 		ship.id = "ship", ship.z = Z_PLAYER;
// 	float speed = 1.5;

// 	while (!gfx.shouldquit()) {
// 		ClearBackground(PAL_BLACK);
// 		score.dist++;

// 		// interface actions
// 		if (IsKeyDown(KEY_R))
// 			reset();
// 		// move player
// 		if (ship.id != "dead") {
// 			if (IsKeyDown(KEY_LEFT))
// 				ship.x = max(ship.x-speed, 0.0f);
// 			if (IsKeyDown(KEY_RIGHT))
// 				ship.x = min(ship.x+speed, float(screenw-ship.width));
// 			if (IsKeyDown(KEY_SPACE))
// 				bullets.shoot(ship.x+4, ship.y-9);
// 		}

// 		// move actors
// 		bullets.update();
// 		enemys.update();
// 		// update scene
// 		scene.update();
// 		// bring out ya dead!
// 		scene.remove("dead");

// 		// draw
// 		scene.paint(0, 0);
// 		gfx.font.selected = 1;
// 		gfx.printm({
// 			format("{}pt", score.score),
// 			format("{:.2f}km", score.dist/1000.0f),
// 			format("actors: {}",scene.children.size())
// 		}, 0, 0);
// 		gfx.flip();
// 	}

// 	gfx.destroy();
// }

int main() {
	printf("starting dmap...\n");

	// mainloop();
}
