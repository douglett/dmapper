#pragma once
#include "dmapper.hpp"

// === Palette Selector Panel ===
struct PaletteSelector : UIComponent {
	struct ColorBox : UIComponent { int index = 0; };
	const int tilew = 16;
	int selected = 0, transparent = 0;
	shared_ptr<ShapeRectangle> selectbox = make_shared<ShapeRectangle>();
	shared_ptr<ShapeCircle> transparentbox = make_shared<ShapeCircle>();

	PaletteSelector() {
		const int pad = SCREEN_PADDING;
		height = pad*2 + tilew + tilew/2;

		transparentbox->radius = tilew/2;
		transparentbox->y = tilew + pad;
		transparentbox->color = COL_HIGHLIGHT3;
		append(transparentbox);

		selectbox->width = selectbox->height = tilew + pad*2;
		selectbox->color = COL_HIGHLIGHT;
		append(selectbox);

		for (size_t i = 0; i < ARQ16.colors.size(); i++) {
			auto box = make_shared<ColorBox>();
			box->width = box->height = tilew;
			box->x = pad + i * (tilew + pad);
			box->y = pad;
			box->bg->color = ARQ16.getcolor(i);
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
