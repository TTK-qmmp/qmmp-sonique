#ifndef _WORLD_H_
#define _WORLD_H_

#include "ifile.h"

#define CAMGRID 1
#define CLEARZBUFFER 2
#define SHADOWMAPPED 4

typedef struct {
  char name[32];
  CAMERA *camera;
  OBJECT *objects[512];
  MATERIAL *materials[64];
  LIGHT *lights[64];
  LIGHT **lightlist;

  int num_objects;
  int num_lights;
  int num_materials;
  int flags;
} WORLD;

extern void world_create( WORLD *world, char *name );
extern void world_destroy( WORLD *world );
extern void world_addmaterial( WORLD *world, MATERIAL *m );
extern void world_addlight( WORLD *world, LIGHT *l );
extern void world_addobject( WORLD *world, OBJECT *o );
extern void world_setcamera( WORLD *world, CAMERA *c );

extern void world_renderframe( WORLD *world, RENDER *render, long frame );
extern void world_renderframefromcamera( WORLD *world, RENDER *render, CAMERA *camera, long frame );

extern void world_load_fp( WORLD *world, IFILE *fp );
extern void world_load( WORLD *world, char *filename );
extern void world_load_mem( WORLD *world, void *memptr );

extern void *world_getbyname( WORLD *world, char *name ); 

#endif
