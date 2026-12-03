//
// render definitions (320x240x32)
//

#ifndef _RENDER_H_
#define _RENDER_H_


struct vertexuv {
    long x,y,z;
    long u,v,s;
};

struct vertexuvfloat {
    float x,y,z;
    float u,v,s;
    int visible;
};

struct RENDER {
  char name[32];
  long *output;
  long *zbuffer;
  void (*clear_zbuffer)( RENDER *render );
  void (*render_triangle)( RENDER *render, vertexuvfloat *a, vertexuvfloat *b, vertexuvfloat *c, long *texture, int param1 );
  void (*render_triangle_additive)( RENDER *render, vertexuvfloat *a, vertexuvfloat *b, vertexuvfloat *c, long *texture, int param1 );
  void (*render_wiretriangle)( RENDER *render, vertexuvfloat *a, vertexuvfloat *b, vertexuvfloat *c, long *texture, int param1 );
  int (*render_sprite)( RENDER *render, vertexuvfloat *v0, long *texture, unsigned char mode );
  void (*render_pixel)( RENDER *render, vertexuvfloat *v0 );
  void (*render_line)( RENDER *render, vertexuvfloat *v0, vertexuvfloat *v1, int param1 );
};

#endif
