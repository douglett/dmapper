#pragma once
#include "dmapper.hpp"

// === UI Component Base Class ===
struct UIComponent : Container {
	int width = 10, height = 10;
	shared_ptr<ShapeRectangle> bg = make_shared<ShapeRectangle>();

	UIComponent() {
		bg->id = "background";
		bg->color = PANELBG;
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


// === Title Bar Panel ===
struct TitleBar : UIComponent {
	GFX gfx;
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
