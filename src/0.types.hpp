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
	COL_HIGHLIGHT3  = DARKPURPLE,
	COL_GRID        = { GRAY.r, GRAY.g, GRAY.b, 80 };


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
	bool dirty = true;

	void add(uint32_t col = 0) {
		auto& tile = tiles.emplace_back(Tile{});
		tile.data.resize(tilew*tilew, col);
		dirty = true;
	}
	void remove(int index) {
		if (index < 0 || index >= (int)tiles.size())
			return;
		tiles.erase(tiles.begin() + index);
		dirty = true;
	}
};


// === Tilemap Type ===
struct Tilemap {
	string name;
	int width = 0, height = 0;
	vector<uint32_t> data;
};
struct TilemapList {
	vector<Tilemap> maps;
	bool dirty = true;

	void add() {
		auto& m = maps.emplace_back(Tilemap{ "map"+to_string(maps.size()+1), 10, 10 });
		m.data.resize(m.width * m.height, 0);
		dirty = true;
	}
	void remove(int index) {
		if (index < 0 || index >= (int)maps.size())
			return;
		maps.erase(maps.begin() + index);
		dirty = true;
	}
	void tileset_resize(uint32_t size) {
		for (auto& m : maps)
			for (auto& t : m.data)
				if (t >= size)  t = 0;
	}
};


// === Game State Type ===
struct State {
	inline static Palette      palette;
	inline static Tileset      tileset;
	inline static TilemapList  tilemaps;
	bool modctrl = false;
	int color1 = 0, color2 = 1;
	int tile1  = 0;
	int map1   = 0;
	void reset() {
		palette = ARQ16;
		tileset = {};
		tilemaps = {};
		tileset.add(0);
		tileset.add(3);
		tilemaps.add();
		tilemaps.add();
		tilemaps.add();
	}
};


// === Globals ===
extern GFX    gfx;
extern State  state;
