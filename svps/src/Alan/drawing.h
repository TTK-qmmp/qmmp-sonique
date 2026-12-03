// Drawing.h: interface for the Drawing class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DRAWING_H__793CB83F_E661_472B_B954_4227C713F3EF__INCLUDED_)
#define AFX_DRAWING_H__793CB83F_E661_472B_B954_4227C713F3EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "vis.h"

extern unsigned int *g_Video;
extern int g_width;
extern int g_height;
extern int g_pitch;
extern VisData *g_pVD;

#define RedPtr(x) ((unsigned char *)(x) + 2)
#define GreenPtr(x) ((unsigned char *)(x) + 1)
#define BluePtr(x) ((unsigned char *)(x))


void Dot(unsigned int *buffer, int x, int y, unsigned int pixel);
void Line(unsigned int *buffer, int x, int y, int x2, int y2, unsigned int pixel);
void Line(unsigned int *buffer, int x, int y, int x2, int y2, unsigned int start, unsigned int end);

#endif // !defined(AFX_DRAWING_H__793CB83F_E661_472B_B954_4227C713F3EF__INCLUDED_)
