#ifndef _OBJECT_H_
#define _OBJECT_H_

#include "ifile.h"

#define MAXFRAMES       1030
#define NOFRAMES       -1

// flags
#define OBJECT_HIDDEN          1
#define OBJECT_FLIPNORMAL      2
#define OBJECT_FLIPNORMALS     2
#define OBJECT_SHADOWMAPPING   4
#define OBJECT_SMOOTH			8

// animflags
#define ANIMFLAGS_MESHANIM        1

extern long ZClipNear;
extern long ZClipFar;

typedef struct {

// always present
  char name[32];
  int flags;
  int num_frames;
  CAMERA *camera;
  vertexuvfloat *vertices2;
  float environment_radius;
  int ambient_light;
  int max_light;
  int animflags;

// static stuff (different every frame when animating)
  long num_vertices;
  long num_planes;
//  MATRIX transform;
  VERTEX *vertices;
  PLANE *planes;

// animation stuff
  MATRIX *frame_transform;
  VERTEX *frame_vertices[MAXFRAMES];
  PLANE *frame_planes[MAXFRAMES];
  long frame_num_vertices[MAXFRAMES];
  long frame_num_planes[MAXFRAMES];

  unsigned char material_ref;
  MATERIAL *material;

// used when shadowmappin'
  unsigned short *shadowmap;

} OBJECT;

extern void object_setcamera( OBJECT *o, CAMERA *cam );
extern void object_create( OBJECT *o, char *name );
extern void object_destroy( OBJECT *o );
extern void object_calcframe( OBJECT *o, long frame, LIGHT *lights[], int numlights );
extern void object_render( OBJECT *o, RENDER *r, int frame );
extern void object_rendertoshadowmap( OBJECT *o, RENDER *r, unsigned short *shadowmap, int frame );
extern void object_load_fp( OBJECT *o, IFILE *fp );
extern void object_load( OBJECT *o, char *filename );
extern void object_scale( OBJECT *o, float x, float y, float z );
extern void object_translate( OBJECT *o, float x, float y, float z );
extern void object_map( OBJECT *o, int maptype, float param1, float param2, float param3 );
extern void object_calculate_id( OBJECT *o );
extern void object_calcnormals( OBJECT *o );

#endif
