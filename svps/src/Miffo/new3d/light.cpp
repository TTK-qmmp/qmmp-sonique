#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "core.h"
#include "debug.h"

void light_create( LIGHT *l, char *name ) {
  DEBUG( "Creating a light called '%s'\n", name );
  strcpy( l->name, name );
  float f;
  l->type = OMNILIGHT;
  l->texture = NULL;
  l->frame_brightness = (float*)malloc( sizeof(f)*MAXFRAMES );
  l->frame_location = (VECTOR*)malloc( sizeof(VECTOR)*MAXFRAMES );
  l->frame_look_at = (VECTOR*)malloc( sizeof(VECTOR)*MAXFRAMES );
  l->numframes = 1;
  l->numtargetframes = 1;
  l->falloff = 0;
};

void light_calcframe( LIGHT *l, long frame ) {
  DEBUG( "Calculating frame %ld for light '%s'\n", frame, l->name );

  int frame2 = frame % l->numtargetframes;
  int frame3 = frame % l->numframes;
  l->location = l->frame_location + frame3;
  l->look_at = l->frame_look_at + frame2;
  l->brightness = l->frame_brightness[frame2];

  if( l->type == SPOTLIGHT ) {
    l->orientation.x = l->look_at->x - l->location->x;
    l->orientation.y = l->look_at->y - l->location->y;
    l->orientation.z = l->look_at->z - l->location->z;
    vector_normalize( &l->orientation );
  };
  VECTOR v;
  v = *l->location;
  vector_sub( &v, &l->camera->world_translate );
  vector_mul( &l->camera->world_transform, &v, &l->renderlocation );
  if( l->type == SPOTLIGHT ) {
    v = *l->look_at;
    vector_sub( &v, &l->camera->world_translate );
    vector_mul( &l->camera->world_transform, &v, &l->renderlocation2 );
  };
};

void light_setcamera( LIGHT *l, CAMERA *c ) {
  DEBUG( "Binding camera '%s' to light '%s'\n", c->name, l->name);
  l->camera = c;
};

void light_set( LIGHT *c, VECTOR *v1, VECTOR *v2 ) {
  c->frame_location->x = v1->x;
  c->frame_location->y = v1->y;
  c->frame_location->z = v1->z;
  c->frame_look_at->x = v2->x;
  c->frame_look_at->y = v2->y;
  c->frame_look_at->z = v2->z;
  c->numframes = 1;
};

//void light_setbrightness( LIGHT *c, float britghtness )

int light_calcbrightness( LIGHT *l, VECTOR *fn, VECTOR *fp ) {
  float k;

  if( l->type == SPOTLIGHT ) {

    float dp = vector_dotproduct( &l->orientation, fn );
    if( l->falloff != 0 ) {
      VECTOR p;
      p.x = fp->x - l->location->x;
      p.y = fp->y - l->location->y;
      p.z = fp->z - l->location->z;
      float vl = vector_length(&p)/l->falloff;
      k = (float)l->brightness * (float)(dp/vl);
    } else {
      k = (float)l->brightness * dp;
    };

  } else if( l->type == OMNILIGHT ) {

    VECTOR p, ori;
    p.x = l->location->x - fp->x;
    p.y = l->location->y - fp->y;
    p.z = l->location->z - fp->z;
    ori = p;
    vector_normalize( &ori );
    float dp = vector_dotproduct( &ori, fn );
    if( l->falloff != 0 ) {
      float vl = vector_length(&p)/l->falloff;
      k = (float)l->brightness * (float)(dp/vl);
    } else {
      k = (float)l->brightness * dp;
    };
  };

  if( k<0 ) k=0;
  if( k>255 ) k=255;
  return (int)k;
};


void light_render( LIGHT *l, RENDER *renderer ) {
  VECTOR p, p2, ptarget;
  int vis;

  camera_projectpoint( l->camera, &p, &l->renderlocation );
  vertexuvfloat vuf;

  if( l->texture == NULL ) return;

  vuf.x = p.x;
  vuf.y = p.y;
  vuf.z = p.z;
  vuf.s = l->brightness;
  vis = renderer->render_sprite( renderer, &vuf, l->texture, 0 );

  if( l->type == SPOTLIGHT ) {
    camera_projectpoint( l->camera, &ptarget, &l->renderlocation2 );
    vertexuvfloat vuf2;
    vuf2.x = ptarget.x;
    vuf2.y = ptarget.y;
    vuf2.z = ptarget.z;
    vuf2.s = l->brightness;
    renderer->render_line( renderer, &vuf, &vuf2, 0 );
  };

  if( vis ) {
    // render lens-flare stuff
    for( int tail=0;tail<10;tail++ ) {
      float pct = (tail-5.0f)*20.0f;
      vuf.x = ((p.x-160)*pct)/100.0f;
      vuf.y = ((p.y-120)*pct)/100.0f;
      vuf.x = (vuf.x+160);
      vuf.y = (vuf.y+120);
      vuf.s = ((tail * 24)*l->brightness)/256;
      renderer->render_pixel( renderer, &vuf );
    };
  };

};  

void light_settexture( LIGHT *l, long *texture ) {
  l->texture = texture;
};

void light_load( LIGHT *l, char *filename ) {
  IFILE *f = iopen( filename, "rb" );
  light_load_fp( l, f );
  iclose( f );
};

void light_load_fp( LIGHT *l, IFILE *fp ) {
  int i;
  char c;
  long dummy;
  float x, y, z, b;

  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );

  iread( &c, 1, 1, fp );
  l->type = c;

  iread( &dummy, 1, 4, fp );
  l->numframes = dummy;

  if( l->type == SPOTLIGHT ) {
    iread( &dummy, 1, 4, fp );
    l->numtargetframes = dummy;
  };

  DEBUG( "Loading %d-light with %ld and %ld frames\n", l->type, l->numframes, l->numtargetframes );

  for( i=0; i<l->numframes; i++ ) {
    iread( &x, 1, sizeof(x), fp );
    iread( &y, 1, sizeof(y), fp );
    iread( &z, 1, sizeof(z), fp );
    iread( &b, 1, sizeof(b), fp );
    VECTOR *v = l->frame_location + i; 
    v->x = x;
    v->y = y;
    v->z = z;
    l->frame_brightness[i] = 250;
  };

  if( l->type == SPOTLIGHT ) {
    for( i=0; i<l->numtargetframes; i++ ) {
      iread( &x, 1, sizeof(x), fp );
      iread( &y, 1, sizeof(y), fp );
      iread( &z, 1, sizeof(z), fp );
      VECTOR *v = l->frame_look_at + i; 
      v->x = x;
      v->y = y;
      v->z = z;
    };
  };

  if( l->type == SPOTLIGHT ) printf("Loaded spot-light.\n" );
  if( l->type == OMNILIGHT ) printf("Loaded omni-light.\n" );
};

void light_destroy( LIGHT *l ) {
  free( l->frame_brightness );
  free( l->frame_location );
  free( l->frame_look_at );
};

