#pragma once
#include "dmapper.hpp"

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
