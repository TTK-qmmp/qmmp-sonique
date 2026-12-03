#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "core.h"

void camera_create( CAMERA *c, char *name ) {
  DEBUG( "Creating a camera called '%s'\n", name );
  strcpy( c->name, name );
  c->numframes = 1;
  c->numtargetframes = 1;
  c->perspective = 140.0f;
  c->distance = 0.0f;
  c->frame_location = (VECTOR*)malloc( sizeof(VECTOR)*MAXFRAMES );
  c->frame_look_at = (VECTOR*)malloc( sizeof(VECTOR)*MAXFRAMES );
  c->up.x = 0;
  c->up.y = 0;
  c->up.z = 1;
  c->xaspect = 1.0f;
  c->yaspect = 1.0f;
  c->xcenter = 160.0f;
  c->ycenter = 120.0f;
};

void camera_destroy( CAMERA *c ) {
  free( c->frame_location );
  free( c->frame_look_at );
};

void camera_set( CAMERA *c, VECTOR *v1, VECTOR *v2 ) {
  c->frame_location->x = v1->x;
  c->frame_location->y = v1->y;
  c->frame_location->z = v1->z;
  c->frame_look_at->x = v2->x;
  c->frame_look_at->y = v2->y;
  c->frame_look_at->z = v2->z;
  c->numframes = 1;
  c->numtargetframes = 1;
};

void camera_load_fp( CAMERA *c, IFILE *fp ) {
  long dummy;
  float x, y, z;
  int i;

  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );

  iread( &dummy, 1, 4, fp ); c->numframes = dummy;
  iread( &dummy, 1, 4, fp ); c->numtargetframes = dummy;

  for( i=0;i<c->numframes;i++ ) {
    iread( &x, 1, sizeof(x), fp );
    iread( &y, 1, sizeof(y), fp );
    iread( &z, 1, sizeof(z), fp );
    VECTOR *v = c->frame_location + i;
    v->x = x;
    v->y = y;
    v->z = z;
  };
  
  for( i=0;i<c->numtargetframes;i++ ) {
    iread( &x, 1, sizeof(x), fp );
    iread( &y, 1, sizeof(y), fp );
    iread( &z, 1, sizeof(z), fp );
    VECTOR *v = c->frame_look_at + i;
    v->x = x;
    v->y = y;
    v->z = z;
  };

};

void camera_load( CAMERA *c, char *filename ) {
  IFILE *f = iopen( filename, "rb" );
  camera_load_fp( c, f );
  iclose( f );
};

void camera_calcframe( CAMERA *c, long frame ) {
  DEBUG( "Calculating frame %ld for camera '%s'\n", frame, c->name );
  VECTOR dir;

  int frame2 = frame % c->numframes;
  int frame3 = frame % c->numtargetframes;
  c->look_at = c->frame_look_at + frame3;
  c->location = c->frame_location + frame2;

  dir.x = c->look_at->x - c->location->x;
  dir.y = c->look_at->y - c->location->y;
  dir.z = c->look_at->z - c->location->z;

  vector_normalize( &dir );
  matrix_from_vectors( &dir, &c->up, &c->world_transform );
  c->world_translate.x = c->location->x;
  c->world_translate.y = c->location->y;
  c->world_translate.z = c->location->z;

  invert_matrix( c->world_transform, &c->world_transform_inverted );

  DEBUG("[%.2f, %.2f, %.2f] + ", c->location->x,c->location->y,c->location->z );
  DEBUG("[%.2f, %.2f, %.2f] * t = ", dir.x,dir.y,dir.z );
  DEBUG("[%.2f, %.2f, %.2f]\n", c->look_at->x,c->look_at->y,c->look_at->z );
};

/*
void camera_roll( CAMERA *c, ROT angle ) {
  DEBUG( "Rolling camera '%s' %d units.\n", c->name, angle );
  c->up.x = Sin( angle );
  c->up.y = Cos( angle );
  c->up.z = 0;
};
*/

int camera_projectpoint( CAMERA *c, VECTOR *dest, VECTOR *source ) {
  float y2 = (-source->z / c->perspective) + c->distance;
  if( y2 < -0.001f ) {
    dest->x = c->xcenter - ((source->x*c->xaspect) / y2);
    dest->y = c->ycenter + ((source->y*c->yaspect) / y2);
    dest->z = source->z;
    return 1;
  } else {
    y2 = -0.001f;
    dest->x = c->xcenter - ((source->x*c->xaspect) / y2);
    dest->y = c->ycenter + ((source->y*c->yaspect) / y2);
    dest->z = source->z;
    return 0;
  };
};

// render xyz-grid
void camera_render( CAMERA *c, RENDER *r ) {
  int i, j, k;
  VECTOR v, v2, vs;
  vertexuvfloat vuf;
  for( k=5;k<15;k++ ) {
    for( j=5;j<15;j++ ) {
      for( i=5;i<15;i++ ) {
        v.x = (i-10)*100;
        v.y = (j-10)*100;
        v.z = (k-10)*100;
        vector_sub( &v, &c->world_translate );
        vector_mul( &c->world_transform, &v, &v2 );
        if( camera_projectpoint( c, &vs, &v2 ) ) {
          vuf.x = vs.x;
          vuf.y = vs.y;
          vuf.s = 128 - (vs.z/2.0f);
          if( vuf.s>0 ) r->render_pixel( r, &vuf );
        };
      };
    };
  };
};

