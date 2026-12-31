#pragma once
#include "dmapper.hpp"

// === Consts ===
const int
	SCREEN_PADDING  = 2;
const Color
	COL_BG          = BLUE,
	COL_BGGRAY      = DARKGRAY,
	COL_HIGHLIGHT   = MAROON,
	COL_HIGHLIGHT2  = DARKGREEN,
	COL_HIGHLIGHT3  = DARKPURPLE;


// === Palette Type ===
struct Palette {
	string name, info;
	vector<uint32_t> colors;
	int transparent = -1;
	Color getcolor(int index) {
		if (index < 0 || index >= (int)colors.size() || index == transparent)
			return BLANK;
		uint32_t c = colors.at(index);
		return Color{ uint8_t(c>>16), uint8_t((c>>8)&0xff), uint8_t(c&0xff), 255 };
	}
};
Palette ARQ16 = { "ARQ16", "By ENDESGA", {
	0xffffff, 0xffd19d, 0xaeb5bd, 0x4d80c9, 0xe93841, 0x100820, 0x511e43, 0x054494,
	0xf1892d, 0x823e2c, 0xffa9a9, 0x5ae150, 0xffe947, 0x7d3ebf, 0xeb6c82, 0x1e8a4c } };


// === Tileset Type ===
struct Tileset {
	struct Tile { vector<uint8_t> data; };
	int tilew = 16;
	vector<Tile> tiles;
	void add() {
		auto& tile = tiles.emplace_back(Tile{});
		tile.data.resize(tilew*tilew, 0);
	}
};


// === Game State Type ===
struct State {
	bool modctrl = false;
	inline static Palette palette;
	inline static Tileset tileset;
	int color1 = 0, color2 = 1;
	int tile1 = 0;
	void reset() {
		palette = ARQ16;
		tileset = {};
		tileset.add();
		tileset.add();
	}
};


// === Globals ===
extern GFX    gfx;
extern State  state;
