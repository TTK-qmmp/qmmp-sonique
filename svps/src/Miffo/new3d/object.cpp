//
// object code
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "core.h"

long ZClipNear = 5;
long ZClipFar = 100000;

void object_create( OBJECT *o, char *name ) {
  strcpy( o->name, name );
  //DEBUG( "Creating object called '%s'\n", o->name );
  o->flags = 0; // snyggare :)
/*
  memset( &o->transform, 0, sizeof(MATRIX) );
  o->transform.el[0][0] = 1.0f; // x*x
  o->transform.el[1][1] = 1.0f; // y*y
  o->transform.el[2][2] = 1.0f; // z*z
*/
  o->num_frames = NOFRAMES;
  o->ambient_light = 64;
  o->max_light = 255;
  o->animflags = 0;
  o->environment_radius = 64;
  o->material = NULL;

  for( int i=0; i<MAXFRAMES; i++ ) {
    o->frame_num_vertices[i] = 0;
    o->frame_num_planes[i] = 0;
  };

};

void object_setcamera( OBJECT *o, CAMERA *cam ) {
  //DEBUG( "Binding camera '%s' to object '%s'\n", cam->name, o->name);
  o->camera = cam;
};

////////////////////////////////////////
//
// load object from an filepointer
//
////////////////////////////////////////

void object_load_fp( OBJECT *o, IFILE *fp ) {
//  DEBUG( "loading object '%s'... ", o->name, filename );
  int i, frame, maxverts;

  float x,y,z,nx,ny,nz;
  unsigned short u, v;
  unsigned short a,b,c;
  long dummy, t;

  iread( &dummy, 1,4, fp );
  iread( &dummy, 1,4, fp );
  iread( &dummy, 1,4, fp );
  iread( &dummy, 1,4, fp ); // skip 16 bytes

  char objecttype, temp;

  iread( &objecttype, 1, 1, fp );
  iread( &temp, 1, 1, fp ); o->material_ref = temp;

  if( objecttype == 1 ) {

    o->animflags = 0;

    iread( &dummy, 1,4, fp ); o->frame_num_vertices[0] = dummy;
    iread( &dummy, 1,4, fp ); o->frame_num_planes[0] = dummy;
    iread( &dummy, 1,4, fp ); o->num_frames = dummy;

    //DEBUG( "%ld vertices...\n", o->frame_num_vertices[0] );

    o->frame_vertices[0] = (VERTEX *)malloc(sizeof(VERTEX)*o->frame_num_vertices[0]);
    o->vertices2 = (vertexuvfloat *)malloc(sizeof(vertexuvfloat)*o->frame_num_vertices[0]);
    for( t=0; t<o->frame_num_vertices[0]; t++ ) {
      iread( &x, 1,sizeof(x), fp ); 
      iread( &y, 1,sizeof(y), fp ); 
      iread( &z, 1,sizeof(z), fp ); 
//      iread( &u, 1,sizeof(u), fp ); 
//      iread( &v, 1,sizeof(v), fp );
      iread( &nx, 1,sizeof(nx), fp ); 
      iread( &ny, 1,sizeof(ny), fp ); 
      iread( &nz, 1,sizeof(nz), fp ); 
      VERTEX *vert = o->frame_vertices[0]+t;
      vert->x = x;
      vert->y = y;
      vert->z = z;
//      vert->u = u;
//      vert->v = v;
      vert->nx = nx;
      vert->ny = ny;
      vert->nz = nz;
//      DEBUG( "%f, %f, %f, %f, %f\n", x, y, z, u, v );
    };


    //DEBUG( "%ld planes...\n", o->frame_num_planes[0] );

    // planes
    o->frame_planes[0] = (PLANE*)malloc(sizeof(PLANE)*o->frame_num_planes[0]);
    for( t=0; t<o->frame_num_planes[0]; t++ ) {
      iread( &a, 1,sizeof(a), fp );
      iread( &b, 1,sizeof(b), fp );
      iread( &c, 1,sizeof(c), fp );
      iread( &nx, 1,sizeof(nx), fp );
      iread( &ny, 1,sizeof(ny), fp );
      iread( &nz, 1,sizeof(nz), fp );
      PLANE *plane = o->frame_planes[0]+t;
      plane->a = a;
      plane->b = b;
      plane->c = c;
      plane->nx = nx;
      plane->ny = ny;
      plane->nz = nz;
                iread( &u, 1, sizeof(u), fp );
                iread( &v, 1, sizeof(v), fp );
		plane->u1 = u; plane->v1 = v;
                iread( &u, 1, sizeof(u), fp );
                iread( &v, 1, sizeof(v), fp );
		plane->u2 = u; plane->v2 = v;
                iread( &u, 1, sizeof(u), fp );
                iread( &v, 1, sizeof(v), fp );
		plane->u3 = u; plane->v3 = v;
//      DEBUG( "%d - %d - %d\n", a, b, c );
    };

    //DEBUG( "%ld frames...\n", o->num_frames );

    o->frame_transform = (MATRIX*)malloc(sizeof(MATRIX)*o->num_frames);
    for( t=0; t<o->num_frames; t++ ) {

      iread( o->frame_transform+t, 1, sizeof(MATRIX), fp );

      MATRIX *m = o->frame_transform+t;
//      DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][0], m->el[1][0], m->el[2][0] );
//      DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][1], m->el[1][1], m->el[2][1] );
//      DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][2], m->el[1][2], m->el[2][2] );
//      DEBUG( "\t[%.2f %.2f %.2f]\n\n", m->el[0][3], m->el[1][3], m->el[2][3] );

    };

  };

  if( objecttype == 2 ) {
    o->animflags = ANIMFLAGS_MESHANIM;

    iread( &dummy, 1,4, fp ); o->num_frames = dummy;

    //DEBUG( "Meshanim with %ld frames...\n", o->num_frames );
    o->frame_transform = (MATRIX*)malloc(sizeof(MATRIX)*o->num_frames);

    maxverts = 0;

    for( frame=0; frame<o->num_frames; frame++ ) {

      iread( &dummy, 1,4, fp ); o->frame_num_vertices[frame] = dummy;
      iread( &dummy, 1,4, fp ); o->frame_num_planes[frame] = dummy;

      //DEBUG( "frame %ld, %ld vertices...\n", frame, o->frame_num_vertices[frame] );

      o->frame_vertices[frame] = (VERTEX *)malloc(sizeof(VERTEX)*o->frame_num_vertices[frame]);
      if( o->frame_num_vertices[frame]>maxverts ) maxverts = o->frame_num_vertices[frame];
      for( t=0; t<o->frame_num_vertices[frame]; t++ ) {
        iread( &x, 1,sizeof(x), fp ); 
        iread( &y, 1,sizeof(y), fp ); 
        iread( &z, 1,sizeof(z), fp ); 
//        iread( &u, 1,sizeof(u), fp ); 
//        iread( &v, 1,sizeof(v), fp );
        iread( &nx, 1,sizeof(nx), fp ); 
        iread( &ny, 1,sizeof(ny), fp ); 
        iread( &nz, 1,sizeof(nz), fp ); 
        VERTEX *vert = o->frame_vertices[frame]+t;
        vert->x = x;
        vert->y = y;
        vert->z = z;
//        vert->u = u;
//        vert->v = v;
        vert->nx = nx;
        vert->ny = ny;
        vert->nz = nz;
      };

      //DEBUG( "%ld planes...\n", o->frame_num_planes[frame] );
      o->frame_planes[frame] = (PLANE *)malloc(sizeof(PLANE)*o->frame_num_planes[frame]);
      // planes
      for( t=0; t<o->frame_num_planes[frame]; t++ ) {
        iread( &a, 1,sizeof(a), fp );
        iread( &b, 1,sizeof(b), fp );
        iread( &c, 1,sizeof(c), fp );
      iread( &nx, 1,sizeof(nx), fp );
      iread( &ny, 1,sizeof(ny), fp );
      iread( &nz, 1,sizeof(nz), fp );
        PLANE *plane = o->frame_planes[frame]+t;
        plane->a = a;
        plane->b = b;
        plane->c = c;
      plane->nx = nx;
      plane->ny = ny;
      plane->nz = nz;
                iread( &u, 1, sizeof(u), fp );
                iread( &v, 1, sizeof(v), fp );
		plane->u1 = u; plane->v1 = v;
                iread( &u, 1, sizeof(u), fp );
                iread( &v, 1, sizeof(v), fp );
		plane->u2 = u; plane->v2 = v;
                iread( &u, 1, sizeof(u), fp );
                iread( &v, 1, sizeof(v), fp );
		plane->u3 = u; plane->v3 = v;
      };

      //DEBUG( "Matrix...\n" );
      iread( o->frame_transform+frame, 1, sizeof(MATRIX), fp );
    };

    //DEBUG( "Highest vertexcount: %ld\n", maxverts );

    o->vertices2 = (vertexuvfloat *)malloc(sizeof(vertexuvfloat)*maxverts);
  };

  object_calculate_id( o );
};

void object_load( OBJECT *o, char *filename ) {
  IFILE *fp = iopen( filename, "rb" );
  object_load_fp( o, fp );
  iclose( fp );
};



inline int facevisible(vertexuvfloat *v0, vertexuvfloat *v1, vertexuvfloat *v2, int inverted) {
    if( inverted ) {
      return (v0->x - v1->x) * (v2->y - v1->y) -
             (v2->x - v1->x) * (v0->y - v1->y) < 0.0;
    } else {
      return (v0->x - v1->x) * (v2->y - v1->y) -
             (v2->x - v1->x) * (v0->y - v1->y) > 0.0;
    };
};

void object_render( OBJECT *o, RENDER *r, int frame ) {
  //DEBUG( "rendering object '%s' at '%s'\n", o->name, r->name );
  vertexuvfloat a, b, c;
  long *bitmap;
  unsigned char type;
  int additive;
  if( o->material == NULL ) {
    bitmap = NULL;
    type = MATERIAL_WIREFRAME;
    additive = 0;
  } else {
    bitmap = o->material->bitmap;
    type = o->material->type;
    additive = o->material->type & MATERIAL_ADDITIVE;
  };
  additive = 0;
  if( type & MATERIAL_WIREFRAME ) {
    // wire
    for( int i=0; i<o->num_planes; i++ ) {
      PLANE *pl = o->planes + i;
      if( pl->visible ) {
        vertexuvfloat *v0 = o->vertices2 + pl->a;
        vertexuvfloat *v1 = o->vertices2 + pl->b;
        vertexuvfloat *v2 = o->vertices2 + pl->c;
        a.x = v0->x;
        a.y = v0->y;
        a.z = v0->z;
        a.s = v0->s;
        b.x = v1->x;
        b.y = v1->y;
        b.s = v1->s;
        b.z = v1->z;
        c.x = v2->x;
        c.y = v2->y;
        c.z = v2->z;
        c.s = v2->s;
        r->render_wiretriangle( r, &a, &b, &c, NULL, 0 );
//        r->render_line( &a, &b, 0 );
//        r->render_line( &b, &c, 0 );
//        r->render_line( &c, &a, 0 );
      };
    };
  } else {
    // normal
    for( int i=0; i<o->num_planes; i++ ) {
      PLANE *pl = o->planes + i;
      if( pl->visible ) {
        vertexuvfloat *v0 = o->vertices2 + pl->a;
        vertexuvfloat *v1 = o->vertices2 + pl->b;
        vertexuvfloat *v2 = o->vertices2 + pl->c;
        a.x = v0->x;
        a.y = v0->y;
        a.z = v0->z;
        a.s = v0->s;
        b.x = v1->x;
        b.y = v1->y;
        b.s = v1->s;
        b.z = v1->z;
        c.x = v2->x;
        c.y = v2->y;
        c.z = v2->z;
        c.s = v2->s;
        if( type & MATERIAL_ENVIRONMENT ) {
          a.u = v0->u;
          a.v = v0->v;
          b.u = v1->u;
          b.v = v1->v;
          c.u = v2->u;
          c.v = v2->v;
        } else {
          a.u = pl->u1;
          a.v = pl->v1;
          b.u = pl->u2;
          b.v = pl->v2;
          c.u = pl->u3;
          c.v = pl->v3;
        };
/*        if( additive ) {
          r->render_triangle_additive( &a, &b, &c, bitmap, pl->ID );
        } else {*/

          r->render_triangle( r,&a, &b, &c, bitmap, pl->ID );

//        };
      };
    };
  };
};

void object_scale( OBJECT *o, float x, float y, float z ) {
  for( int i=0;i<o->num_vertices;i++ ) {
    VERTEX *v = o->vertices + i;
    v->x *= x;
    v->y *= y;
    v->z *= z;
  };
};

void object_translate( OBJECT *o, float x, float y, float z ) {
  for( int i=0;i<o->num_vertices;i++ ) {
    VERTEX *v = o->vertices + i;
    v->x += x;
    v->y += y;
    v->z += z;
  };
};

float fnx[4000], fny[4000], fnz[4000];

void object_calcnormals( OBJECT *o ) {
  long i,j,nf,count;
  float relx1,rely1,relz1,relx2,rely2,relz2,vl;
  float rx1,ry1,rz1,rx2,ry2,rz2;
  VERTEX *a,*b,*c;
  PLANE *p;
  for( count=0;count<o->frame_num_planes[0];count++ ) {
    p = o->frame_planes[0]+count;
    a = o->frame_vertices[0] + p->a;
    b = o->frame_vertices[0] + p->b;
    c = o->frame_vertices[0] + p->c;
    rx1 = (b->x - a->x);
    ry1 = (b->y - a->y);
    rz1 = (b->z - a->z);
    rx2 = (c->x - a->x);
    ry2 = (c->y - a->y);
    rz2 = (c->z - a->z);
    fnx[count] = (ry1*rz2)-(ry2*rz1);
    fny[count] = (rz1*rx2)-(rz2*rx1);
    fnz[count] = (rx1*ry2)-(rx2*ry1);
  };
  for( i=0;i<o->frame_num_planes[0];i++ ) {
    relx1 = 0;
    rely1 = 0;
    relz1 = 0;
    nf = 0;
    for( j=1;j<o->frame_num_planes[0];j++ ) {
      p = o->frame_planes[0]+j;
      if( (p->a==i) || (p->b==i) || (p->c==i) ) {
        relx1 += fnx[j];
        rely1 += fny[j];
        relz1 += fnz[j];
        nf++;
      };
    };
    if( (nf!=0) ) {
      vl = sqrt( (relx1*relx1) + (rely1*rely1) + (relz1*relz1) );
      if( vl<0.0000001f ) vl=0.0000001f;
      a = o->frame_vertices[0] + i;
      a->nx = relx1/vl;
      a->ny = rely1/vl;
      a->nz = relz1/vl;
    };
  };
};
/*
void object_calcanimatednormals( OBJECT *o ) {
  long i,j,nf,count,frame;
  float relx1,rely1,relz1,relx2,rely2,relz2,vl;
  float rx1,ry1,rz1,rx2,ry2,rz2;
  VERTEX *a,*b,*c;
  PLANE *p;

  for( frame=0;frame<o->num_frames;frame++ ) {

    VERTEX *vert = o->frame_vertices[frame];
    PLANE *planes = o->frame_planes[frame];
    long num_planes = o->frame_num_planes[frame];

    for( count=0;count<num_planes;count++ ) {
      p = planes+count;
      a = vert + p->a;
      b = vert + p->b;
      c = vert + p->c;
      rx1 = (b->x - a->x);
      ry1 = (b->y - a->y);
      rz1 = (b->z - a->z);
      rx2 = (c->x - a->x);
      ry2 = (c->y - a->y);
      rz2 = (c->z - a->z);
      fnx[count] = (ry1*rz2)-(ry2*rz1);
      fny[count] = (rz1*rx2)-(rz2*rx1);
      fnz[count] = (rx1*ry2)-(rx2*ry1);
    };
  
    for( i=0;i<num_planes;i++ ) {
      relx1 = 0;
      rely1 = 0;
      relz1 = 0;
      nf = 0;
      for( j=1;j<num_planes;j++ ) {
        p = planes+j;
        if( (p->a==i) || (p->b==i) || (p->c==i) ) {
          relx1 += fnx[j];
          rely1 += fny[j];
          relz1 += fnz[j];
          nf++;
        };
      };
      if( (nf!=0) ) {
        vl = sqrt( (relx1*relx1) + (rely1*rely1) + (relz1*relz1) );
        if( vl<0.0000001f ) vl=0.0000001f;
        a = vert + i;
        a->nx = relx1/vl;
        a->ny = rely1/vl;
        a->nz = relz1/vl;
      };
    };
  };
};
*/

int CLAMP( int x ) {
	return 65536+x;
};

void object_mapvertex( OBJECT *o, int frame, int plane, int maptype, float param1, float param2, float param3 ) {
  int u, v;
  VERTEX *v0, *v1, *v2;
  PLANE *pl;

  pl = o->frame_planes[frame]+plane;
  v0 = o->frame_vertices[frame]+pl->a;
  v1 = o->frame_vertices[frame]+pl->b;
  v2 = o->frame_vertices[frame]+pl->c;

  u = 128 + (v0->x - v0->z)*param1; pl->u1 = CLAMP(u);
  v = 128 + (v0->y + v0->z)*param2; pl->v1 = CLAMP(v);
  u = 128 + (v1->x - v1->z)*param1; pl->u2 = CLAMP(u);
  v = 128 + (v1->y + v1->z)*param2; pl->v2 = CLAMP(v);
  u = 128 + (v2->x - v2->z)*param1; pl->u3 = CLAMP(u);
  v = 128 + (v2->y + v2->z)*param2; pl->v3 = CLAMP(v);

/*  u = 128;
  v = 128;
  u += rand()%t;
  v += rand()%t;
  u -= (t/2);
  v -= (t/2);*/
};

void object_map( OBJECT *o, int maptype, float param1, float param2, float param3 ) {
  VERTEX *vtx;
  if( o->num_frames == NOFRAMES ) {
    for( long i=0;i<o->frame_num_planes[0];i++ ) {
      object_mapvertex( o, 0, i, maptype, param1, param2, param3 );
    };
  } else {
    for( long f=0;f<o->num_frames;f++ ) {
      for( long i=0;i<o->frame_num_planes[f];i++ ) {
        object_mapvertex( o, f, i, maptype, param1, param2, param3 );
      };
    };
  };
};

void object_calcframe( OBJECT *o, long frame, LIGHT *lights[], int numlights ) {


  //DEBUG( "calculating object '%s' frame %ld (of %ld)\n", o->name, frame, o->num_frames );

//  if( o->flags & OBJECT_HIDDEN ) return;

  VECTOR v, v2, n, n2, vot;
  VERTEX *vtx;
  vertexuvfloat *vtx2;

  int frame2 = frame % o->num_frames;
  if( o->animflags & ANIMFLAGS_MESHANIM ) {
    o->vertices = o->frame_vertices[frame2];
    o->planes = o->frame_planes[frame2];
    o->num_vertices = o->frame_num_vertices[frame2];
    o->num_planes = o->frame_num_planes[frame2];
  } else {
    o->vertices = o->frame_vertices[0];
    o->planes = o->frame_planes[0];
    o->num_vertices = o->frame_num_vertices[0];
    o->num_planes = o->frame_num_planes[0];
  };

  MATRIX *m = o->frame_transform+frame2;
  //DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][0], m->el[1][0], m->el[2][0] );
  //DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][1], m->el[1][1], m->el[2][1] );
  //DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][2], m->el[1][2], m->el[2][2] );
  //DEBUG( "\t[%.2f %.2f %.2f]\n", m->el[0][3], m->el[1][3], m->el[2][3] );

  // rotera varje vertex
  for( int i=0;i<o->num_vertices;i++ ) {
    vtx = o->vertices+i;
    vtx2 = o->vertices2+i;
    v2.x = vtx->x;
    v2.y = vtx->y;
    v2.z = vtx->z;
    // object transform. 
    vector_mul( m, &v2, &vot ); // v2 -> vot

    // object translate
    vot.x += m->el[0][3];
    vot.y += m->el[1][3];
    vot.z += m->el[2][3];

    if( (o->material!=NULL) && (o->material->type & MATERIAL_ENVIRONMENT) ) {
      n2.x = vtx->nx;
      n2.y = vtx->ny;
      n2.z = vtx->nz;  
      vector_mul( m, &n2, &n ); // n2 -> n
      vector_mul( &o->camera->world_transform, &n, &n2 ); // n -> n2
    };

    // transform according to camera
    v = vot; // vot -> v;
    vector_sub( &v, &o->camera->world_translate ); // v
    vector_mul( &o->camera->world_transform, &v, &v2 ); // v->v2

    // project point
    camera_projectpoint( o->camera, &v, &v2 ); // v2->v

    vtx2->x = v.x;
    vtx2->y = v.y;
    vtx2->z = v.z;
    if( o->material != NULL && o->material->type & MATERIAL_ENVIRONMENT ) {
      float _u, _v;
      _u = 128.0f + (n2.x * o->environment_radius);
      _v = 128.0f - (n2.y * o->environment_radius);
      if( _u<0 ) _u = 0;
      if( _v<0 ) _v = 0;
      if( _u>255 ) _u = 255;
      if( _v>255 ) _v = 255;
      vtx2->u = _u;
      vtx2->v = _v;
    };

    // r„kna ut shade - beroende p† varje light...
    VECTOR normal;
    normal.x = vtx->nx;
    normal.y = vtx->ny;
    normal.z = vtx->nz;

	if( numlights ) {
//                if( o->flags & OBJECT_SMOOTH ) {
                        int k = o->ambient_light; 
                        for( int q=0;q<numlights;q++ ) k += light_calcbrightness( lights[q], &normal, &vot );
			if( k<0 ) k=0;
			if( k>o->max_light ) k=o->max_light;
                        vtx2->s = k;
//                };
	} else {
                vtx2->s = o->ambient_light;
	};

  };
  
  /*  if( !(o->flags & OBJECT_SMOOTH) && numlights ) {
	for( int l=0; l<o->num_planes; l++ ) {
		int k = o->ambient_light; // ambient light
		for( int q=0;q<numlights;q++ ) k += light_calcbrightness( lights[q], &normal, &vot );
		if( k<0 ) k=0;
		if( k>o->max_light ) k=o->max_light;
		o->vertices2[a]->s = k;
		o->vertices2[b]->s = k;
		o->vertices2[c]->s = k;
	};
  };      */

  for( int j=0; j<o->num_planes; j++ ) {
    PLANE *pl = o->planes + j;
    vertexuvfloat *v0 = o->vertices2 + pl->a;
    vertexuvfloat *v1 = o->vertices2 + pl->b;
    vertexuvfloat *v2 = o->vertices2 + pl->c;
    float z = (v0->z + v1->z + v2->z)/3.0f;
    if( z>ZClipNear && z<ZClipFar && !(o->flags & OBJECT_HIDDEN) ) {
      if( o->material && (o->material->type & MATERIAL_TWOSIDED) ) {
        pl->visible = 1;
      } else if( facevisible( v0, v1, v2, o->flags & OBJECT_FLIPNORMAL ) ) {
        pl->visible = 1;
      } else {
        pl->visible = 0;
      };
    } else {
      pl->visible = 0;
    };
  };
};


void object_destroy( OBJECT *o ) {
//  printf("objref:%d, type:%d, %d frames\n",o->material_ref, o->material->type, o->num_frames);
};

long Dummy = 10;

void object_calculate_id( OBJECT *o ) {
  // borde kunna g† efter nx+ny+nz eller n†tt f”r b„ttre resultat...
  PLANE *p;
  VERTEX *a, *b, *c;

  int nf = 1;
  if( o->animflags & ANIMFLAGS_MESHANIM ) nf = o->num_frames;
  for( int i=0; i<nf; i++ ) {
    for( int n=0; n<o->frame_num_planes[i]; n++ ) {
      p = o->frame_planes[i]+n;
//      p->ID = 1 + (3*p->ny + 5*p->nx + 7*p->nz);
      p->ID = Dummy;
      Dummy ++;
    };
  };

//  plane->ID = o->frame_points[frame]+a;
//  plane->ID = o->frame_points[frame]+a;
//  plane->ID = o->frame_points[frame]+a;
};
