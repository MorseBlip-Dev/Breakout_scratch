#include "software_rendering.h"

void graphics_clearScreen(RenderBuffer* renderbuffer, u32 color)
{
	if (renderbuffer == NULL)
		return;

	int cell = 0;
	for (int y = 0; y < renderbuffer->height; ++y)
	{
		for (int x = 0; x < renderbuffer->width; ++x, ++cell)
			renderbuffer->pixels[cell] = color;
	}
}
