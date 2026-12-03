#include <stdio.h>

int *g_Video;
long g_Pitch;
long g_Width;
long g_Height;
long g_CenterX;
long g_CenterY;

static unsigned char saturated_add(unsigned char a, unsigned char b)
{
    const int sum = static_cast<int>(a) + static_cast<int>(b);
    return sum > 255 ? 255 : static_cast<unsigned char>(sum);
}

static long add_color(long output, long color)
{
    return saturated_add(static_cast<unsigned char>(output),
                         static_cast<unsigned char>(color)) |
           (saturated_add(static_cast<unsigned char>(output >> 8),
                          static_cast<unsigned char>(color >> 8)) << 8) |
           (saturated_add(static_cast<unsigned char>(output >> 16),
                          static_cast<unsigned char>(color >> 16)) << 16);
}

void QV_Setup(void *video, long width, long height, long pitch)
{
    g_Video = static_cast<int *>(video);
    g_Width = width;
    g_Height = height;
    g_Pitch = pitch;
    g_CenterX = width >> 1;
    g_CenterY = height >> 1;
}

void QV_Cls(long color)
{
    for (long y = 0; y < g_Height; ++y)
        for (long x = 0; x < g_Width; ++x)
            g_Video[y * g_Pitch + x] = color;
}

void QV_PutPixel(int x, int y, long color)
{
    if (x >= 0 && x < g_Width && y >= 0 && y < g_Height)
        g_Video[y * g_Pitch + x] = color;
}

void QV_AddPixel(int x, int y, long color)
{
    if (x >= 0 && x < g_Width && y >= 0 && y < g_Height)
    {
        const long offset = y * g_Pitch + x;
        g_Video[offset] = add_color(g_Video[offset], color);
    }
}

void QV_AddPixel(int x, int y, int red, int green, int blue)
{
    const long color = (static_cast<long>(red) << 16) |
                       (static_cast<long>(green) << 8) |
                       static_cast<long>(blue);
    QV_AddPixel(x, y, color);
}

void QV_PutAAPixel(float x, float y, float red, float green, float blue)
{
    if (x < 2 || y < 2 || x > g_Width - 2 || y > g_Height - 2)
        return;

    const int ix = static_cast<int>(x);
    const int iy = static_cast<int>(y);
    const float fx = x - ix;
    const float fy = y - iy;
    const float btl = (1 - fx) * (1 - fy);
    const float btr = fx * (1 - fy);
    const float bbl = (1 - fx) * fy;
    const float bbr = fx * fy;

    QV_AddPixel(ix, iy, static_cast<int>(red * btl),
                static_cast<int>(green * btl),
                static_cast<int>(blue * btl));
    QV_AddPixel(ix + 1, iy, static_cast<int>(red * btr),
                static_cast<int>(green * btr),
                static_cast<int>(blue * btr));
    QV_AddPixel(ix, iy + 1, static_cast<int>(red * bbl),
                static_cast<int>(green * bbl),
                static_cast<int>(blue * bbl));
    QV_AddPixel(ix + 1, iy + 1, static_cast<int>(red * bbr),
                static_cast<int>(green * bbr),
                static_cast<int>(blue * bbr));
}

void QV_LoadTGA(long *data, char *filename)
{
    (void)data;
    (void)filename;
}

void QV_DrawSprite(int x, int y, float diameter, long *data)
{
    const int x1 = x - static_cast<int>(diameter / 2);
    const int y1 = y - static_cast<int>(diameter / 2);
    const long step = static_cast<long>(4096.0f / diameter);

    long yp = 0;
    for (int ys = y1; ys < y1 + static_cast<int>(diameter); ++ys)
    {
        long xp = 0;
        for (int xs = x1; xs < x1 + static_cast<int>(diameter); ++xs)
        {
            if (xs >= 0 && xs < g_Width && ys >= 0 && ys < g_Height)
                QV_AddPixel(xs, ys, data[((yp >> 6) << 6) + (xp >> 6)]);
            xp += step;
        }
        yp += step;
    }
}
