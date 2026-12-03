extern int *g_Video;
extern long g_Pitch;
extern long g_Width;
extern long g_Height;
extern long g_CenterX;
extern long g_CenterY;

void QV_Setup( void *video, long width, long height, long pitch );
void QV_Cls( long color );
void QV_PutPixel( int x, int y, long color );
void QV_AddPixel( int x, int y, int red, int green, int blue );
void QV_PutAAPixel( float x, float y, float red, float green, float blue );

void QV_LoadTGA( long *data, char *filename );
void QV_DrawSprite( int x, int y, float diameter, long *data );
