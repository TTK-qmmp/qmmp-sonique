// test
#define WIN32_LEAN_AND_MEAN
#ifdef _WIN32
#include <windows.h>
#endif
#include <stdlib.h>
#include <math.h>

#include "images.h"

#include "vis.h"
#include "quickvideo.h"

#define C_STAR 1
#define C_R 2
#define C_G 3
#define C_B 4
#define C_BITMAP 5

void init();
bool render( unsigned int *video, int width, int height, int pitch, VisData *pVD );
bool savesettings( char *fn );
bool opensettings( char *fn );
bool deinit();
bool clicked( int x, int y, int buttons );
bool receivequeryinterface( QueryInterface *interface );

VisInfo vi = {
	1,
	"miffo v1.0",
	VI_SPECTRUM | VI_WAVEFORM | SONIQUEVISPROC,
	&init,
	&render,
	&savesettings,
	&opensettings,
	&deinit,
	&clicked,
	&receivequeryinterface,
};

DLLEXPORT VisInfo* QueryModule(void) {
	return &vi;
};

bool savesettings( char *fn ) {
	return true;
};

bool opensettings( char *fn ) {
	return true;
};

bool deinit() {
	return true;
};

bool clicked( int x, int y, int buttons ) {
	return true;
};

bool receivequeryinterface( QueryInterface *interface ) {
	return true;
};

//
//
//  EFFECT CODE BELOW
//
//

#include "new3d/core.h"

typedef struct {
	float x;
	float y;
	float z;
	int brightness;
	int color; 
	long *bitmap;
} STAR;

#define RX 550
#define RY 300
#define RZ 430

#define MAXDIST 2000
#define NUMSTARS 2000
STAR g_Star[NUMSTARS];
CAMERA cam;
float g_Time;
float g_Position;
float g_LastBass;
float g_RotX, g_RotY, g_RotZ;

long g_Divisor[16];

void init() {
	for( int d=0; d<16; d++ ) {
		g_Divisor[d] = 800 + rand()%1000;
	};
	for( int i=0; i<NUMSTARS; i++ ) {
		g_Star[i].x = -500 + rand()%1000;
		g_Star[i].y = -500 + rand()%1000;
//		g_Star[i].z = rand()%MAXDIST;
		g_Star[i].z = -500 + rand()%1000;
		g_Star[i].brightness = 100 + rand()%155;
		g_Star[i].color = C_STAR;
	};
	camera_create( &cam, "miffo" );
	g_Time = 0;
	g_Position = 0;
	g_LastBass = 0;
};

//	if( ((_n)%32)==31 ) { g_Star[_n].color = C_BITMAP; g_Star[_n].bitmap = (long*)g_SmallFlare; } 

#define MEK(_n,_col,_x,_y,_z)	\
	if( (_n&63)==50 ) {	\
		g_Star[_n].brightness = bri/4;	\
		g_Star[_n].color = C_BITMAP;	\
		g_Star[_n].bitmap = (long*)pg_Flare;	\
	} else {	\
		g_Star[_n].brightness = bri;	\
		g_Star[_n].color = _col;	\
	};	\
	v.x = _x*(1+g_LastBass/40);	\
	v.y = _y*(1+g_LastBass/40);	\
	v.z = _z*(1+g_LastBass/40);	\
	vector_mul( &rotmat, &v, &v2 );\
	g_Star[_n].x = v2.x;	\
	g_Star[_n].y = v2.y;	\
	g_Star[_n].z = v2.z;		

bool render( unsigned int *Video, int width, int height, int pitch, VisData *pVD ) {
	// miffo do here

	if( Video == NULL ) return false;
	if( pVD == NULL ) return false;
	QV_Setup( Video, width, height, pitch );

	long l;
	double ho;

	float bass = 0;
	for( l=0; l<8; l++ ) bass += abs(pVD->Spectrum[l&1][l>>1])*pVD->Waveform[l&1][l>>1];
	bass = fabs( bass / 400 );
	g_LastBass += (bass-g_LastBass) / 16;
//	g_LastBass = 0;

	for( int t=0; t<128; t++ ) {
		MATRIX rotmat;
		VECTOR v, v2;
		float pos = t*4;
		float wf = pVD->Waveform[0][t<<1];
		float wf1 = 0;//(wf*t)/100;
		float wf2 = 0;//(wf*t)/100;
		float bri = 4*(128-t)-wf;
		build_rotation_matrix( g_RotX-(t*RX), g_RotY-(t*RY), g_RotZ-(t*RZ), &rotmat );
		MEK( t+   0, C_R, pos, 0, -wf1 );
		MEK( t+ 128, C_R, -pos, wf1, 0 );
		MEK( t+ 256, C_G, 0, -wf1, pos );
		MEK( t+ 384, C_G, wf1, 0, -pos );
		MEK( t+ 512, C_B, -wf1, pos, 0 );
		MEK( t+ 640, C_B, 0, -pos, wf1 );
	};
	g_Star[0].color = C_BITMAP;
	g_Star[0].bitmap = (long*)pg_Flare;
	g_Star[0].brightness = 300;
	g_Star[0].x = 0;
	g_Star[0].y = 0;
	g_Star[0].z = 0;

//	QV_Cls(0x00000000);

	cam.frame_location->x = 400 * sin( g_Time*3.142 / g_Divisor[0] );
	cam.frame_location->y = 400 *-cos( g_Time*3.142 / g_Divisor[1] );
	cam.frame_location->z = 400 * cos( g_Time*3.142/ g_Divisor[2] );
	cam.frame_look_at->x = 170 *-cos( g_Time*3.142 / g_Divisor[3] );
	cam.frame_look_at->y = 170 * cos( g_Time*3.142 / g_Divisor[4] );
	cam.frame_look_at->z = 170 * sin( g_Time*3.142/ g_Divisor[5] );
	cam.distance = 0;
	//cam.perspective = 80;
	cam.up.x = sin( g_Time*3.142/g_Divisor[6] );
	cam.up.y = cos( g_Time*3.142/g_Divisor[7] );
	cam.up.z = -cos( g_Time*3.142/g_Divisor[8] );
	cam.xcenter = g_CenterX;
	cam.ycenter = g_CenterY;
	cam.xaspect = (float)g_Width / 320.0f;
	cam.yaspect = (float)g_Height / 240.0f;
	camera_calcframe( &cam, 0 );
//	g_Time = knott;
	for( int i=0; i<NUMSTARS; i++ ) {
		VECTOR v, v2;
		v.x = g_Star[i].x;
		v.y = g_Star[i].y;
//		v.z = MAXDIST - fmod( g_Star[i].z+g_Position, MAXDIST );
		v.z = g_Star[i].z;
		vector_sub( &v, &cam.world_translate ); // v
		vector_mul( &cam.world_transform, &v, &v2 ); // v->v2
		camera_projectpoint( &cam, &v, &v2 ); // v2->v
		if( v.z>0 ) {
			float bri = g_Star[i].brightness; 
			bri -= v.z / 4;
//	if( bri>255 ) bri=255;
			if( bri<0 ) bri=0;
//			if( bri>0 ) {
				switch( g_Star[i].color ) {
					case C_STAR:
						QV_PutAAPixel( v.x, v.y, bri,bri,bri );
						QV_PutAAPixel( v.x+0.1, v.y+0.1, bri,bri,bri );
						break;
					case C_R:
						QV_PutAAPixel( v.x, v.y, bri,0,0 );
						QV_PutAAPixel( v.x+1, v.y, bri,0,0 );
						QV_PutAAPixel( v.x, v.y+1, bri,0,0 );
						QV_PutAAPixel( v.x+1, v.y+1, bri,0,0 );
						break;
					case C_G:
						QV_PutAAPixel( v.x, v.y, 0,bri,0 );
						QV_PutAAPixel( v.x+1, v.y, 0,bri,0 );
						QV_PutAAPixel( v.x, v.y+1, 0,bri,0 );
						QV_PutAAPixel( v.x+1, v.y+1, 0,bri,0 );
						break;
					case C_B:
						QV_PutAAPixel( v.x, v.y, 0,0,bri );
						QV_PutAAPixel( v.x+1, v.y, 0,0,bri );
						QV_PutAAPixel( v.x, v.y+1, 0,0,bri );
						QV_PutAAPixel( v.x+1, v.y+1, 0,0,bri );
						break;
					case C_BITMAP:
						{
						int s = ((150*g_Star[i].brightness) / v.z);
						if( s>300 ) s=300;
						QV_DrawSprite( v.x, v.y, s * cam.xaspect, g_Star[i].bitmap );
						}
						break;
//				} 
			};
		};
	};

	g_Time += 3;

	g_Position += 10 + 8*cos(g_Time*3.142/1000); // öka med basmängden

	g_RotX += RX;
	g_RotY += RY;
	g_RotZ += RZ;

	return true;
};
