#pragma once
#include "dmapper.hpp"

// === Pixel Grid for Drawing ===
struct PixelGrid : UIComponent {
	int zoom = 10, imgwidth = 16, imgheight = 16;
	vector<uint32_t> imgdata;

	PixelGrid() {
		imgdata.resize(imgwidth * imgheight, 0);
		width  = zoom * imgwidth;
		height = zoom * imgheight;
	}

	virtual void paint(int xoff, int yoff) {
		for (int yy = 0; yy < imgheight; yy++)
		for (int xx = 0; xx < imgwidth;  xx++) {
			int palindex = imgdata.at(yy * imgwidth + xx);
			auto col = ARQ16.getcolor(palindex);
			DrawRectangle(xoff+x + xx*zoom, yoff+y + yy*zoom, zoom, zoom, col);
		}
	}

	virtual int click(int xoff, int yoff) {
		if (!UIComponent::click(xoff, yoff))
			return false;
		int px = (xoff - x) / zoom, py = (yoff - y) / zoom;
		int pxpos = py * imgwidth + px;
		imgdata.at(pxpos) = 1;
		return true;
	}
};


// === Drawing Panel ===
struct DrawPanel : UIComponent {
	shared_ptr<PixelGrid> pixelgrid = make_shared<PixelGrid>();

	DrawPanel() {
		bg->color = PANELBGGRAY;
		append(pixelgrid);
	}

	virtual void paint(int xoff, int yoff) {
		pixelgrid->x = (width  - pixelgrid->width ) / 2;
		pixelgrid->y = (height - pixelgrid->height) / 2;
		UIComponent::paint(xoff, yoff);
	}

	virtual int click(int xoff, int yoff) {
		return pixelgrid->click(xoff - x, yoff - y);
	}
};
