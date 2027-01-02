#include "src/dmapper.hpp"

// === UI Objects ===
GFX              gfx;
State            state;
TitleBar         titlebar;
TileSelector     tileselector;
MapSelector      mapselector;
PaletteSelector  paletteselector;
DrawPanel        drawpanel;
MapPanel         mappanel;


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
	// position mapselector
	mapselector.x = pad;
	mapselector.y = screenh - mapselector.height - pad;
	mapselector.width = tileselector.width;
	tileselector.height -= mapselector.height + pad;
	// position palette selector
	paletteselector.x = tileselector.x + tileselector.width + pad;
	paletteselector.y = titlebar.y + titlebar.height + pad;
	paletteselector.width = screenw - paletteselector.x - pad;
	// position pixel panel
	drawpanel.x = tileselector.x + tileselector.width + pad;
	drawpanel.y = paletteselector.y + paletteselector.height + pad;
	drawpanel.width = screenw - drawpanel.x - pad;
	drawpanel.height = screenh - drawpanel.y - pad;
	// position map panel
	mappanel.x = tileselector.x + tileselector.width + pad;
	mappanel.y = titlebar.y + titlebar.height + pad;
	mappanel.width = screenw - mappanel.x - pad;
	mappanel.height = screenh - mappanel.y - pad;
}


void mainloop() {
	gfx.init(800, 600);
	gfx.resizable();
	SetWindowMinSize(400, 300);
	// gfx.usebuffer(screenw, screenh);
	
	state.reset();
	tileselector.refresh();
	mapselector.refresh();
	paletteselector.refresh();
	mappanel.refresh();

	Vector2 mpos, mwheel;

	while (!gfx.shouldquit()) {
		ClearBackground(BLACK);

		// state check
		if (state.tileset.dirty) {
			state.tilemaps.tileset_resize(state.tileset.tiles.size());
			state.tile1 = min(state.tile1, max(0, (int)state.tileset.tiles.size()-1));
			tileselector.refresh();
			mappanel.refresh();
			state.tileset.dirty = false;
		}
		if (state.tilemaps.dirty) {
			state.map1 = min(state.map1, max(0, (int)state.tilemaps.maps.size()-1));
			mapselector.refresh();
			state.tilemaps.dirty = false;
		}

		// interface keys
		if (IsKeyPressed(KEY_Q))
			break;
		if (IsKeyPressed(KEY_TAB)) {
			paletteselector.visible = !paletteselector.visible;
			drawpanel.visible       = !drawpanel.visible;
			mappanel.visible        = !mappanel.visible;
			paletteselector.refresh();
			drawpanel.refresh();
			mappanel.refresh();
		}
		if (IsKeyPressed(KEY_G)) {
			if (drawpanel.visible)
				drawpanel.pixelgrid->showgrid = !drawpanel.pixelgrid->showgrid;
			else if (mappanel.visible)
				mappanel.mapgrid->showgrid = !mappanel.mapgrid->showgrid;
		}
		state.modctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
		
		mpos = GetMousePosition();
		mwheel = GetMouseWheelMoveV();
		// mouse hold actions
		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			drawpanel.mousedown(mpos.x, mpos.y, 1);
			mappanel.mousedown(mpos.x, mpos.y, 1);
		} else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
			drawpanel.mousedown(mpos.x, mpos.y, 2);
			mappanel.mousedown(mpos.x, mpos.y, 2);
		} else if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
			mappanel.mousedown(mpos.x, mpos.y, 3);
		} else {
			drawpanel.mouseup(mpos.x, mpos.y);
			mappanel.mouseup(mpos.x, mpos.y);
		}
		// mouse click actions
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
			// printf("click: %d, %d\n", int(mpos.x), int(mpos.y));
			tileselector.click(mpos.x, mpos.y, 1);
			mapselector.click(mpos.x, mpos.y, 1);
			paletteselector.click(mpos.x, mpos.y, 1);
		}
		else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
			paletteselector.click(mpos.x, mpos.y, 2);
		}
		// mouse wheel actions
		if (mwheel.y) {
			drawpanel.mousescroll(mpos.x, mpos.y, mwheel.y);
			mappanel.mousescroll(mpos.x, mpos.y, mwheel.y);
		}
		// mouse move actions
		drawpanel.mousemove(mpos.x, mpos.y);
		mappanel.mousemove(mpos.x, mpos.y);
			
		// draw
		layout();
		titlebar.paint(0, 0);
		tileselector.paint(0, 0);
		mapselector.paint(0, 0);
		paletteselector.paint(0, 0);
		drawpanel.paint(0, 0);
		mappanel.paint(0, 0);
		// DrawCircleV(mpos, 10, GREEN);
		gfx.flip();
	}

	gfx.destroy();
}

int main() {
	printf("starting dmap...\n");

	mainloop();
}
