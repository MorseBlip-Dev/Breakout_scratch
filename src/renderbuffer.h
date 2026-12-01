#ifndef RENDERBUFFER_H
#define RENDERBUFFER_H

#include <Windows.h>

#include "app_typedefs.h"

typedef struct {
	int width, height;
	u32* pixels;

	BITMAPINFO bitmapInfo;
} RenderBuffer;

#endif
