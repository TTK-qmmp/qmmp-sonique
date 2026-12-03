#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "core.h"

void world_create( WORLD *world, char *name ) {
  strcpy( world->name, name );
  DEBUG( "Creating world '%s'...\n", world->name );
  world->camera = NULL;
  for( int i=0;i<512;i++ ) world->objects[i] = NULL;
  for( int j=0;j<64;j++ ) world->lights[j] = NULL;
  for( int k=0;k<64;k++ ) world->materials[k] = NULL;
  world->num_objects = 0;
  world->num_lights = 0;
  world->num_materials = 0;
  world->flags = CLEARZBUFFER;
  world->lightlist = (LIGHT**)malloc( sizeof(LIGHT*)*64 );
};

void world_addmaterial( WORLD *world, MATERIAL *m ) {
  DEBUG( "Adding material '%s' to world '%s'...\n", m->name, world->name );
  int n = world->num_materials;
  world->materials[n] = m;
  world->num_materials = n + 1;
};

void world_addobject( WORLD *world, OBJECT *o ) {

  DEBUG( "Adding object '%s' to world '%s'...\n", o->name, world->name );
  int n = world->num_objects;

  world->objects[n] = o;
  world->num_objects = n + 1;
};

void world_addlight( WORLD *world, LIGHT *l ) {
  DEBUG( "Adding light '%s' to world '%s'...\n", l->name, world->name );
  int n = world->num_lights;
  world->lights[n] = l;
  world->num_lights = n + 1;
};

void world_setcamera( WORLD *world, CAMERA *c ) {
  DEBUG( "Setting camera '%s' in world '%s'...\n", c->name, world->name );
  world->camera = c;
};

void world_load( WORLD *world, char *filename ) {
  IFILE *f = iopen( filename, "rb" );
  world_load_fp( world, f );
  iclose( f );
};

void world_load_mem( WORLD *world, void *memptr ) {
  IFILE *f = iopen_mem( memptr );
  world_load_fp( world, f );
  iclose( f );
};

void world_load_fp( WORLD *world, IFILE *fp ) {
  long dummy;
  char str[40];
  char c;
  int i;

  iread( &str, 1, 16, fp );
  // "psicorp:sceneNN*"
  //  0123456789012345
  int names = 0;

  if( str[13]=='2' && str[14]=='0' ) names = 1;

  long num;
  iread( &num, 1, 4, fp ); // numfiles

  MATERIAL *material;
  CAMERA *camera;
  OBJECT *object;
  LIGHT *light;

  DEBUG( "%ld objects in scene...\n", num );
  for( i=0; i<num; i++ ) {

    iread( &c, 1, 1, fp ); // l„s typ
    sprintf( str, "entry%d", i );
    if( names ) iread( str, 1, 32, fp );

    DEBUG( "char:%c.%d \"%s\"...\n", c, names, str );

    if( c=='T' ) {
      // texture (material)
      DEBUG("Creating NEW material object...\n");
      material = new MATERIAL;
      if( material == NULL ) CRASH( "world_load: Error creating material!\n" );
      material_create( material, str );
      material_load_fp( material, fp );
      world_addmaterial( world, material );
    };

    if( c=='O' ) {
      // object
      DEBUG("Creating NEW object object...\n");
      object = new OBJECT;
      if( object == NULL ) CRASH( "world_load: Error creating object!\n" );
      object_create( object, str );
      object_load_fp( object, fp );
      object->material = world->materials[object->material_ref];
      world_addobject( world, object );
    };

    if( c=='C' ) {
      // camera
      DEBUG("Creating NEW camera object...\n");
      camera = new CAMERA;
      if( camera == NULL ) CRASH( "world_load: Error creating camera!\n" );
      camera_create( camera, str );
      camera_load_fp( camera, fp );
      world_setcamera( world, camera );
    };

    if( c=='L' ) {
      // light
      DEBUG("Creating NEW light object...\n");
      light = new LIGHT;
      if( light == NULL ) CRASH( "world_load: Error creating light!\n" );
      light_create( light, str );
      light_load_fp( light, fp );
      world_addlight( world, light );
    };

  };
};

void world_destroy( WORLD *world ) {
  DEBUG( "Destroying world '%s'...\n", world->name );
  int i = 0;

  DEBUG("Objects...\n");
  for( i=0; i<world->num_objects; i++ ) {
    if( world->objects[i] != NULL ) {
      
      //printf("destroying object '%s' (material %d)...\n", world->objects[i]->name, world->objects[i]->material_ref );
      object_destroy( world->objects[i] );
      free( world->objects[i] );
    };
  };

  DEBUG("Lights...\n");
  for( i=0; i<world->num_lights; i++ ) {
    if( world->lights[i] != NULL ) {
      //printf("destroying light '%s'...\n", world->lights[i]->name );
      light_destroy( world->lights[i] );
      free( world->lights[i] );
    };
  };

  DEBUG("Camera...\n");
  if( world->camera != NULL ) {
    //printf("destroying camera '%s'...\n", world->camera->name );
    camera_destroy( world->camera );
    free( world->camera );
  };

  DEBUG("Materials...\n");
  for( i=0; i<world->num_materials; i++ ) {
    if( world->materials[i] != NULL ) {
     // printf("destroying material '%s'...\n", world->materials[i]->name );
      material_destroy( world->materials[i] );
      free( world->materials[i] );
    };
  };
};

int world_matches( char *objname, char *wildcard ) {
  return (strcmpi(objname,wildcard)==0);
};

void *world_getbyname( WORLD *world, char *name ) {

  void *p;
  int i;

  // kolla kameran...
  if( world->camera ) if( world_matches(world->camera->name,name) ) return (void *)world->camera;

  // g† igenom lamporna ...
  if( world->num_lights ) for( i=0;i<world->num_lights;i++ ) {
    if( world->lights[i]!=NULL && world_matches(world->lights[i]->name,name) ) return (void *)world->lights[i];
  };

  // objekten ...
  if( world->num_objects ) for( i=0;i<world->num_objects;i++ ) {
    if( world->objects[i]!=NULL && world_matches(world->objects[i]->name,name) ) return (void *)world->objects[i];
  };

  // och sist materialen ...
  if( world->num_materials ) for( i=0;i<world->num_materials;i++ ) {
    if( world->materials[i]!=NULL && world_matches(world->materials[i]->name,name) ) return (void *)world->materials[i];
  };

  return NULL; // nej, vi hittade inte objektet :/

};

void world_renderframefromcamera( WORLD *world, RENDER *render, CAMERA *camera, long frame ) {
  int i;

  if( world==NULL || render==NULL || camera==NULL ) return;

  // d”da zbuffern om man vill det...
  if( world->flags & CLEARZBUFFER ) render->clear_zbuffer( render );
  camera_calcframe( camera, frame );

  if( world->flags & CAMGRID ) camera_render( camera, render ); // debug purpose only ...

  // precalca lamporna (snabbt gjort)...

  // rendrera objekten, ett efter ett ...
  for( i=0; i<world->num_lights; i++ ) {
    light_setcamera( world->lights[i], camera );
    light_calcframe( world->lights[i], frame );
    world->lightlist[i] = world->lights[i];
  };
  for( i=0; i<world->num_objects; i++ ) {
    object_setcamera( world->objects[i], camera );
    object_calcframe( world->objects[i], frame, world->lightlist, world->num_lights );
    object_render( world->objects[i], render, frame );
  };
  for( i=0; i<world->num_lights; i++ ) {
    light_render( world->lights[i], render );
  };

};


void world_renderframe( WORLD *world, RENDER *render, long frame ) {
  int i;

  if( world==NULL || render==NULL ) return;

  //if( world->flags & CLEARZBUFFER ) render->clear_zbuffer();

  if( world->camera != NULL ) {
    camera_calcframe( world->camera, frame );
    //world_renderframefromcamera( world, render, world->camera, frame );
  };
};

