#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "core.h"
#include "debug.h"

void material_create( MATERIAL *mat, char *name ) {
  strcpy( mat->name, name );
  mat->width = 0;
  mat->height = 0;
  mat->type = 0;
  mat->bitmap = NULL;
};

void material_load_fp( MATERIAL *mat, IFILE *fp ) {
  char c,r,g,b;
  long dummy, w, h, i, j;

  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );
  iread( &dummy, 1, 4, fp );

  mat->type = MATERIAL_WIREFRAME; // standard if no other defined.
  iread( &c, 1, 1, fp );
  if( c == 1 ) mat->type = MATERIAL_NORMAL;
  if( c == 2 ) mat->type = MATERIAL_ENVIRONMENT;
  DEBUG( "Material type: %d\n", mat->type );

  if( (mat->type & MATERIAL_NORMAL) || (mat->type & MATERIAL_ENVIRONMENT) ) {
    iread( &w, 1, 4, fp ); mat->width = w;
    iread( &h, 1, 4, fp ); mat->height = h;
    iread( &c, 1, 1, fp ); // bitmap compression - always 0
    mat->bitmap = (long *) malloc(w*h*4);
    if( mat->bitmap == NULL ) CRASH("material_load_fp: Couldn't create bitmap!\n");
    dummy = 0;
    for( j=0; j<h; j++ ) {
      for( i=0; i<w; i++ ) {
        iread( &r, 1, 1, fp );
        iread( &g, 1, 1, fp );
        iread( &b, 1, 1, fp );
        mat->bitmap[dummy++] = (r<<16) + (g<<8) + b;
      };
    };
  };
//  mat->type = MATERIAL_WIREFRAME;
};

void material_destroy( MATERIAL *mat ) {
  free( mat->bitmap );
};
