#ifndef _LIGHT_H_
#define _LIGHT_H_

#define OMNILIGHT 0
#define SPOTLIGHT 1

#include "core.h"

typedef struct {

  char name[32];
  int type;
  long *texture;

  float falloff;

  float brightness;
  VECTOR *location;
  VECTOR *look_at;

  VECTOR orientation; // lightvector

  int numframes;
  int numtargetframes;
  float *frame_brightness;
  VECTOR *frame_location;
  VECTOR *frame_look_at;

  VECTOR renderlocation;
  VECTOR renderlocation2;

  CAMERA *camera;

} LIGHT;

extern void light_create( LIGHT *l, char *name );
extern void light_destroy( LIGHT *l );
extern void light_calcframe( LIGHT *l, long frame );
extern void light_setcamera( LIGHT *l, CAMERA *c );
extern void light_settexture( LIGHT *l, long *texture );
extern void light_render( LIGHT *l, RENDER *render );
extern int light_calcbrightness( LIGHT *l, VECTOR *fn, VECTOR *fp );

extern void light_load( LIGHT *l, char *filename );
extern void light_load_fp( LIGHT *l, IFILE *fp );

extern void light_set( LIGHT *c, VECTOR *v1, VECTOR *v2 );

#endif
