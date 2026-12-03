///////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _WIN32
#include <windows.h>
#endif
#include <stdlib.h>
#include <string.h>
#include "vis.h"
///////////////////////////////////////////////////////////////////////////////////////////////
void initialize(void);
bool render(unsigned int* Video,int width,int height,int pitch,VisData* pVD);
bool savesettings(char* FileName);
bool opensettings(char* FileName);
bool deinit(void);
bool clicked(int x,int y,int buttons);
bool receivequeryinterface(QueryInterface* Interface);
///////////////////////////////////////////////////////////////////////////////////////////////
void xpoint(void);
void ledmeter(void);
void bargraph(void);
void pixel(int x,int y,unsigned long color);
void line(int x1,int y1,int x2,int y2,unsigned long color);
void box(int x1,int y1,int x2,int y2,int style,unsigned long color);
void strentry(char *entry,char *strvar,char *filename);
void intentry(char *entry,int *intvar,char *filename);
void swap(int *x,int *y);
unsigned long stoh(char *string);
///////////////////////////////////////////////////////////////////////////////////////////////
static unsigned int *BUFFER=(unsigned int *)0; 
static VisData *MUSIC;
static int *X,*Y,*Z;
static struct 
{
	char *backcolor;
	char *bordercolor1;
	char *bordercolor2;
	char *bordercolor3;
	char *bordercolor4;
	char *ledoncolor1;
	char *ledoncolor2;
	char *ledoncolor3;
	char *ledoffcolor1;
	char *ledoffcolor2;
	char *ledoffcolor3;
	char *pointcolor1;
	char *pointcolor2;
	int point;
	int pointdelay;
	int led;
	int ledmonitor;
	int ledsense[5];
	int ledstyle[2];
	int leddelay;
	int bar;
	int barmonitor[8];
	int barstyle;
	int barsense;
	int barfall;
	int barsize;
	int peak;
	int peakfall;
}
CONFIG;
VisInfo plugin=
{
	1,
	"Ken's MetreX 2.0",
	VI_SPECTRUM,
	&initialize,
	&render,
	&savesettings,
	&opensettings,
	&deinit,
	&clicked,
	&receivequeryinterface
};
///////////////////////////////////////////////////////////////////////////////////////////////
DLLEXPORT VisInfo* QueryModule(void)
{
	return &plugin;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void initialize(void)
{
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool opensettings(char* FileName)
{
	CONFIG.backcolor      = "FF0000A0";
	CONFIG.bordercolor1   = "FF0000E0";
	CONFIG.bordercolor2   = "FF0000C0";
	CONFIG.bordercolor3   = "FF000080";
	CONFIG.bordercolor4   = "FF000060";
	CONFIG.ledoncolor1    = "FF00FF00";
	CONFIG.ledoncolor2    = "FFA0F000";
	CONFIG.ledoncolor3    = "FFF00000";
	CONFIG.ledoffcolor1   = "FF009000";
	CONFIG.ledoffcolor2   = "FF608000";
	CONFIG.ledoffcolor3   = "FF800000";
	CONFIG.pointcolor1    = "FFFF6666";
	CONFIG.pointcolor2    = "FFFFFF00";
	CONFIG.point          = 1;
	CONFIG.pointdelay     = 2;
	CONFIG.ledsense[0]    = 1;
	CONFIG.ledsense[1]    = 5;
	CONFIG.ledsense[2]    = 10;
	CONFIG.ledsense[3]    = 15;
	CONFIG.ledsense[4]    = 20;
	CONFIG.led            = 1;
	CONFIG.ledmonitor     = 6;
	CONFIG.ledstyle[0]    = 1;
	CONFIG.ledstyle[1]    = 2;
	CONFIG.leddelay       = 1;
	CONFIG.barmonitor[0]  = 6;
	CONFIG.barmonitor[1]  = 8;
	CONFIG.barmonitor[2]  = 10;
	CONFIG.barmonitor[3]  = 12;
	CONFIG.barmonitor[4]  = 14;
	CONFIG.barmonitor[5]  = 16;
	CONFIG.barmonitor[6]  = 18;
	CONFIG.barmonitor[7]  = 20;
	CONFIG.bar            = 1;
	CONFIG.barstyle       = 3;
	CONFIG.barsense       = 30;
	CONFIG.barfall        = 1;
	CONFIG.barsize        = 4;
	CONFIG.peak           = 1;
	CONFIG.peakfall       = 1;

	strentry("BackColor",CONFIG.backcolor,FileName);
	strentry("BorderColor1",CONFIG.bordercolor1,FileName);
	strentry("BorderColor2",CONFIG.bordercolor2,FileName);
	strentry("BorderColor3",CONFIG.bordercolor3,FileName);
	strentry("BorderColor4",CONFIG.bordercolor4,FileName);
	strentry("LedOnColor1",CONFIG.ledoncolor1,FileName);
	strentry("LedOnColor2",CONFIG.ledoncolor2,FileName);
	strentry("LedOnColor3",CONFIG.ledoncolor3,FileName);
	strentry("LedOffColor1",CONFIG.ledoffcolor1,FileName);
	strentry("LedOffColor2",CONFIG.ledoffcolor2,FileName);
	strentry("LedOffColor3",CONFIG.ledoffcolor3,FileName);
	strentry("PointColor1",CONFIG.pointcolor1,FileName);
	strentry("PointColor2",CONFIG.pointcolor2,FileName);

	intentry("PointEnable",&CONFIG.point,FileName);
	intentry("PointDelay",&CONFIG.pointdelay,FileName);
	intentry("LedEnable",&CONFIG.led,FileName);
	intentry("LedMonitor",&CONFIG.ledmonitor,FileName);
	intentry("LedStyle1",&CONFIG.ledstyle[0],FileName);
	intentry("LedStyle2",&CONFIG.ledstyle[1],FileName);
	intentry("LedDelay",&CONFIG.leddelay,FileName);
	intentry("BarEnable",&CONFIG.bar,FileName);
	intentry("BarStyle",&CONFIG.barstyle,FileName);
	intentry("BarSense",&CONFIG.barsense,FileName);
	intentry("BarFall",&CONFIG.barfall,FileName);
	intentry("BarSize",&CONFIG.barsize,FileName);
	intentry("PeakEnable",&CONFIG.peak,FileName);
	intentry("PeakFall",&CONFIG.peakfall,FileName);
	intentry("LedSense1",&CONFIG.ledsense[0],FileName);
	intentry("LedSense2",&CONFIG.ledsense[1],FileName);
	intentry("LedSense3",&CONFIG.ledsense[2],FileName);
	intentry("LedSense4",&CONFIG.ledsense[3],FileName);
	intentry("LedSense5",&CONFIG.ledsense[4],FileName);
	intentry("BarMonitor1",&CONFIG.barmonitor[0],FileName);
	intentry("BarMonitor2",&CONFIG.barmonitor[1],FileName);
	intentry("BarMonitor3",&CONFIG.barmonitor[2],FileName);
	intentry("BarMonitor4",&CONFIG.barmonitor[3],FileName);
	intentry("BarMonitor5",&CONFIG.barmonitor[4],FileName);
	intentry("BarMonitor6",&CONFIG.barmonitor[5],FileName);
	intentry("BarMonitor7",&CONFIG.barmonitor[6],FileName);
	intentry("BarMonitor8",&CONFIG.barmonitor[7],FileName);
	
	return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool render(unsigned int* Video,int width,int height,int pitch,VisData* pVD)
{
	BUFFER=Video;
	MUSIC=pVD;
	X=&height;
	Y=&width;
	Z=&pitch;
	
	height=height-1;
	width=width-1;

	box(0,0,*X,*Y,1,stoh(CONFIG.backcolor));
	if (CONFIG.led) ledmeter();
	if (CONFIG.point) xpoint();
	if (CONFIG.bar) bargraph();

	return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////
bool savesettings(char* FileName)
{
	return true;
}
bool deinit(void)
{
	return true;
}
bool clicked(int x,int y,int buttons)
{
	return true;
}
bool receivequeryinterface(QueryInterface* Interface)
{
	return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void pixel(int x,int y,unsigned long color)
{
	if (x>*X) x=*X;
	if (y>*Y) y=*Y;

	BUFFER[*Z*x+y]=color;

	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void line(int x1,int y1,int x2,int y2,unsigned long color)
{
	register int ctr;
	
	if (x1==x2)
	{
		if (y1>y2) swap(&y1,&y2);
	
		for (ctr=y1; ctr<=y2; ctr++) pixel(x1,ctr,color);
		
		return;
	}

	if (y1==y2)
	{
		if (x1>x2) swap(&x1,&x2);
		
		for (ctr=x1; ctr<=x2; ctr++) pixel(ctr,y1,color);
		
		return;
	}

	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void swap(int *x,int *y)
{
	int temp;

	temp=*x;
	*x=*y;
	*y=temp;
	
	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void box(int x1,int y1,int x2,int y2,int style,unsigned long color)
{
	register int ctr;

	if (x1>*X||x2>*X) return;
	if (y1>*Y||y2>*Y) return;
	
	if (x1>x2) swap(&x1,&x2);
	if (y1>y2) swap(&y1,&y2);

	if (style==1)
	{
		line(x2,y2,x2,y1,stoh(CONFIG.bordercolor4));
		line(x2,y2,x1,y2,stoh(CONFIG.bordercolor4));
		line(x2-1,y2-1,x2-1,y1+1,stoh(CONFIG.bordercolor3));
		line(x2-1,y2-1,x1+1,y2-1,stoh(CONFIG.bordercolor3));

		line(x1,y1,x1,y2,stoh(CONFIG.bordercolor1));
		line(x1,y1,x2,y1,stoh(CONFIG.bordercolor1));
		line(x1+1,y1+1,x1+1,y2-1,stoh(CONFIG.bordercolor2));
		line(x1+1,y1+1,x2-1,y1+1,stoh(CONFIG.bordercolor2));

		box(x1+2,y1+2,x2-2,y2-2,0,color);
		
		return;
	}

	if (style==2)
	{
		line(x2,y2,x2,y1,stoh(CONFIG.bordercolor1));
		line(x2,y2,x1,y2,stoh(CONFIG.bordercolor1));
		line(x2-1,y2-1,x2-1,y1+1,stoh(CONFIG.bordercolor2));
		line(x2-1,y2-1,x1+1,y2-1,stoh(CONFIG.bordercolor2));

		line(x1,y1,x1,y2,stoh(CONFIG.bordercolor4));
		line(x1,y1,x2,y1,stoh(CONFIG.bordercolor4));
		line(x1+1,y1+1,x1+1,y2-1,stoh(CONFIG.bordercolor3));
		line(x1+1,y1+1,x2-1,y1+1,stoh(CONFIG.bordercolor3));
		
		box(x1+2,y1+2,x2-2,y2-2,0,color);
		
		return;
	}

	if (style==3)
	{
		line(x2,y2,x2,y1,stoh(CONFIG.bordercolor4));
		line(x2,y2,x1,y2,stoh(CONFIG.bordercolor4));
	
		line(x1,y1,x1,y2,stoh(CONFIG.bordercolor1));
		line(x1,y1,x2,y1,stoh(CONFIG.bordercolor1));
	
		return;
	}

	if (style==4)
	{
		line(x2,y2,x2,y1,stoh(CONFIG.bordercolor1));
		line(x2,y2,x1,y2,stoh(CONFIG.bordercolor1));
	
		line(x1,y1,x1,y2,stoh(CONFIG.bordercolor4));
		line(x1,y1,x2,y1,stoh(CONFIG.bordercolor4));
		
		return;
	}


	for (ctr=x1; ctr<=x2; ctr++)
	{
		line(ctr,y1,ctr,y2,color);
	}

	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void xpoint(void)
{
	int point[5][2];
	static int cpoint,fpoint,flag;

	point[0][0]=*X-*X/8;
	point[0][1]=*Y/2;
	point[3][0]=*X-*X/10;
	point[3][1]=point[0][1];
	point[1][0]=point[0][0]-(point[3][0]-point[0][0]);
	point[1][1]=point[0][1];
	point[4][0]=point[0][0];
	point[4][1]=point[0][1]-(point[3][0]-point[0][0]);
	point[2][0]=point[0][0];
	point[2][1]=point[0][1]+(point[3][0]-point[0][0]);

	switch(cpoint)
	{
	case 0:
		pixel(point[1][0],point[1][1],stoh(CONFIG.pointcolor1));
		pixel(point[1][0]-2,point[1][1],stoh(CONFIG.pointcolor1));
		pixel(point[1][0]+2,point[1][1],stoh(CONFIG.pointcolor1));
		pixel(point[1][0],point[1][1]-2,stoh(CONFIG.pointcolor1));
		pixel(point[1][0],point[1][1]+2,stoh(CONFIG.pointcolor1));

		pixel(point[2][0],point[2][1],stoh(CONFIG.backcolor));
		pixel(point[2][0]-2,point[2][1],stoh(CONFIG.backcolor));
		pixel(point[2][0]+2,point[2][1],stoh(CONFIG.backcolor));
		pixel(point[2][0],point[2][1]-2,stoh(CONFIG.backcolor));
		pixel(point[2][0],point[2][1]+2,stoh(CONFIG.backcolor));

		pixel(point[3][0],point[3][1],stoh(CONFIG.backcolor));
		pixel(point[3][0]-2,point[3][1],stoh(CONFIG.backcolor));
		pixel(point[3][0]+2,point[3][1],stoh(CONFIG.backcolor));
		pixel(point[3][0],point[3][1]-2,stoh(CONFIG.backcolor));
		pixel(point[3][0],point[3][1]+2,stoh(CONFIG.backcolor));

		pixel(point[4][0],point[4][1],stoh(CONFIG.backcolor));
		pixel(point[4][0]-2,point[4][1],stoh(CONFIG.backcolor));
		pixel(point[4][0]+2,point[4][1],stoh(CONFIG.backcolor));
		pixel(point[4][0],point[4][1]-2,stoh(CONFIG.backcolor));
		pixel(point[4][0],point[4][1]+2,stoh(CONFIG.backcolor));

		pixel(point[2][0],point[2][1],stoh(CONFIG.bordercolor3));
		pixel(point[3][0],point[3][1],stoh(CONFIG.bordercolor3));
		pixel(point[4][0],point[4][1],stoh(CONFIG.bordercolor3));

		if (flag==CONFIG.pointdelay) 
		{
			cpoint=1;
			fpoint=0;
			flag=0;
		}
		else flag=flag+1;

		break;
		
	case 1:
		pixel(point[4][0],point[4][1],stoh(CONFIG.pointcolor2));
		pixel(point[4][0]-2,point[4][1],stoh(CONFIG.pointcolor2));
		pixel(point[4][0]+2,point[4][1],stoh(CONFIG.pointcolor2));
		pixel(point[4][0],point[4][1]-2,stoh(CONFIG.pointcolor2));
		pixel(point[4][0],point[4][1]+2,stoh(CONFIG.pointcolor2));

		pixel(point[2][0],point[2][1],stoh(CONFIG.pointcolor2));
		pixel(point[2][0]-2,point[2][1],stoh(CONFIG.pointcolor2));
		pixel(point[2][0]+2,point[2][1],stoh(CONFIG.pointcolor2));
		pixel(point[2][0],point[2][1]-2,stoh(CONFIG.pointcolor2));
		pixel(point[2][0],point[2][1]+2,stoh(CONFIG.pointcolor2));
		
		pixel(point[1][0],point[1][1],stoh(CONFIG.backcolor));
		pixel(point[1][0]-2,point[1][1],stoh(CONFIG.backcolor));
		pixel(point[1][0]+2,point[1][1],stoh(CONFIG.backcolor));
		pixel(point[1][0],point[1][1]-2,stoh(CONFIG.backcolor));
		pixel(point[1][0],point[1][1]+2,stoh(CONFIG.backcolor));

		pixel(point[3][0],point[3][1],stoh(CONFIG.backcolor));
		pixel(point[3][0]-2,point[3][1],stoh(CONFIG.backcolor));
		pixel(point[3][0]+2,point[3][1],stoh(CONFIG.backcolor));
		pixel(point[3][0],point[3][1]-2,stoh(CONFIG.backcolor));
		pixel(point[3][0],point[3][1]+2,stoh(CONFIG.backcolor));

		pixel(point[1][0],point[1][1],stoh(CONFIG.bordercolor3));
		pixel(point[3][0],point[3][1],stoh(CONFIG.bordercolor3));

		if (flag==CONFIG.pointdelay) 
		{
			if (fpoint==1) cpoint = 0;
			else cpoint=2;
			
			flag=0;
		}
		else flag=flag+1;
		break;
		
	case 2:
		pixel(point[3][0],point[3][1],stoh(CONFIG.pointcolor1));
		pixel(point[3][0]-2,point[3][1],stoh(CONFIG.pointcolor1));
		pixel(point[3][0]+2,point[3][1],stoh(CONFIG.pointcolor1));
		pixel(point[3][0],point[3][1]-2,stoh(CONFIG.pointcolor1));
		pixel(point[3][0],point[3][1]+2,stoh(CONFIG.pointcolor1));

		pixel(point[2][0],point[2][1],stoh(CONFIG.backcolor));
		pixel(point[2][0]-2,point[2][1],stoh(CONFIG.backcolor));
		pixel(point[2][0]+2,point[2][1],stoh(CONFIG.backcolor));
		pixel(point[2][0],point[2][1]-2,stoh(CONFIG.backcolor));
		pixel(point[2][0],point[2][1]+2,stoh(CONFIG.backcolor));

		pixel(point[1][0],point[1][1],stoh(CONFIG.backcolor));
		pixel(point[1][0]-2,point[1][1],stoh(CONFIG.backcolor));
		pixel(point[1][0]+2,point[1][1],stoh(CONFIG.backcolor));
		pixel(point[1][0],point[1][1]-2,stoh(CONFIG.backcolor));
		pixel(point[1][0],point[1][1]+2,stoh(CONFIG.backcolor));

		pixel(point[4][0],point[4][1],stoh(CONFIG.backcolor));
		pixel(point[4][0]-2,point[4][1],stoh(CONFIG.backcolor));
		pixel(point[4][0]+2,point[4][1],stoh(CONFIG.backcolor));
		pixel(point[4][0],point[4][1]-2,stoh(CONFIG.backcolor));
		pixel(point[4][0],point[4][1]+2,stoh(CONFIG.backcolor));

		pixel(point[2][0],point[2][1],stoh(CONFIG.bordercolor3));
		pixel(point[1][0],point[1][1],stoh(CONFIG.bordercolor3));
		pixel(point[4][0],point[4][1],stoh(CONFIG.bordercolor3));

		if (flag==CONFIG.pointdelay) 
		{
			cpoint=1;
			fpoint=1;
			flag=0;
		}
		else flag=flag+1;
		break;
	}

	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void ledmeter(void)
{
	int led[2][5][4],point[2],size[2];
	register int ctr;
	static int ledflag;
	static unsigned char left,right;
	
	if (ledflag>=CONFIG.leddelay)
	{
	left=MUSIC->Spectrum[0][CONFIG.ledmonitor];
	right=MUSIC->Spectrum[1][CONFIG.ledmonitor];
	ledflag=0;
	}
	else ledflag=ledflag+1;

	point[0]=(*Y/2)-((*X-*X/10)-(*X-*X/8));
	size[0]=(point[0]/5)-2;

	led[0][0][0]=((*X-(*X-*X/4))/6)+(*X-*X/4);
	led[0][0][1]=point[0]-(size[0]*5);
	led[0][0][2]=*X-((*X-(*X-*X/4))/6);
	led[0][0][3]=(point[0]-(size[0]*4))-5;
	
	led[0][1][0]=((led[0][0][2]-led[0][0][0])/8)+led[0][0][0];
	led[0][1][1]=point[0]-(size[0]*4);
	led[0][1][2]=led[0][0][2]-((led[0][0][2]-led[0][0][0])/8);
	led[0][1][3]=(point[0]-(size[0]*3))-5;

	led[0][2][0]=((led[0][1][2]-led[0][1][0])/8)+led[0][1][0];
	led[0][2][1]=point[0]-(size[0]*3);
	led[0][2][2]=led[0][1][2]-((led[0][1][2]-led[0][1][0])/8);
	led[0][2][3]=(point[0]-(size[0]*2))-5;

	led[0][3][0]=((led[0][2][2]-led[0][2][0])/8)+led[0][2][0];
	led[0][3][1]=point[0]-(size[0]*2);
	led[0][3][2]=led[0][2][2]-((led[0][2][2]-led[0][2][0])/8);
	led[0][3][3]=(point[0]-size[0])-5;

	led[0][4][0]=((led[0][3][2]-led[0][3][0])/8)+led[0][3][0];
	led[0][4][1]=point[0]-size[0];
	led[0][4][2]=led[0][3][2]-((led[0][3][2]-led[0][3][0])/8);
	led[0][4][3]=point[0]-5;

	for (ctr=0;ctr<=4;ctr++) box(led[0][ctr][0],led[0][ctr][1],led[0][ctr][2],led[0][ctr][3],CONFIG.ledstyle[0],stoh(CONFIG.backcolor));
	
	if (left>=CONFIG.ledsense[4]) box(led[0][0][0],led[0][0][1],led[0][0][2],led[0][0][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor3));
	if (left>=CONFIG.ledsense[3]) box(led[0][1][0],led[0][1][1],led[0][1][2],led[0][1][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor2));
	if (left>=CONFIG.ledsense[2]) box(led[0][2][0],led[0][2][1],led[0][2][2],led[0][2][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor2));
	if (left>=CONFIG.ledsense[1]) box(led[0][3][0],led[0][3][1],led[0][3][2],led[0][3][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor1));
	if (left>=CONFIG.ledsense[0]) box(led[0][4][0],led[0][4][1],led[0][4][2],led[0][4][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor1));
	
	point[1]=(*Y/2)+((*X-*X/10)-(*X-*X/8));
	size[1]=((*Y-point[1])/5)-2;

	led[1][0][0]=((*X-(*X-*X/4))/6)+(*X-*X/4);
	led[1][0][1]=point[1]+(size[1]*5);
	led[1][0][2]=*X-((*X-(*X-*X/4))/6);
	led[1][0][3]=(point[1]+(size[1]*4))+5;

	led[1][1][0]=((led[1][0][2]-led[1][0][0])/8)+led[1][0][0];
	led[1][1][1]=point[1]+(size[1]*4);
	led[1][1][2]=led[1][0][2]-((led[1][0][2]-led[1][0][0])/8);
	led[1][1][3]=(point[1]+(size[1]*3))+5;

	led[1][2][0]=((led[1][1][2]-led[1][1][0])/8)+led[1][1][0];
	led[1][2][1]=point[1]+(size[1]*3);
	led[1][2][2]=led[1][1][2]-((led[1][1][2]-led[1][1][0])/8);
	led[1][2][3]=(point[1]+(size[1]*2))+5;

	led[1][3][0]=((led[1][2][2]-led[1][2][0])/8)+led[1][2][0];
	led[1][3][1]=point[1]+(size[1]*2);
	led[1][3][2]=led[1][2][2]-((led[1][2][2]-led[1][2][0])/8);
	led[1][3][3]=(point[1]+size[1])+5;

	led[1][4][0]=((led[1][3][2]-led[1][3][0])/8)+led[1][3][0];
	led[1][4][1]=point[1]+size[1];
	led[1][4][2]=led[1][3][2]-((led[1][3][2]-led[1][3][0])/8);
	led[1][4][3]=point[1]+5;

	for (ctr=0;ctr<=4;ctr++) box(led[1][ctr][0],led[1][ctr][1],led[1][ctr][2],led[1][ctr][3],CONFIG.ledstyle[0],stoh(CONFIG.backcolor));
		
	if (right>=CONFIG.ledsense[4]) box(led[1][0][0],led[1][0][1],led[1][0][2],led[1][0][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor3));
	if (right>=CONFIG.ledsense[3]) box(led[1][1][0],led[1][1][1],led[1][1][2],led[1][1][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor2));
	if (right>=CONFIG.ledsense[2]) box(led[1][2][0],led[1][2][1],led[1][2][2],led[1][2][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor2));
	if (right>=CONFIG.ledsense[1]) box(led[1][3][0],led[1][3][1],led[1][3][2],led[1][3][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor1));
	if (right>=CONFIG.ledsense[0]) box(led[1][4][0],led[1][4][1],led[1][4][2],led[1][4][3],CONFIG.ledstyle[1],stoh(CONFIG.ledoncolor1));
	
	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void bargraph(void)
{
	int s,size,falloff,org,red,peakfall;
	int level[16],bar[17];
	static int xlevel[16],peak[16];
	register int ctr,ctx;

	s=*X-(*X/4);
	size=(s-2)-(12);
	org=((size/3)/CONFIG.barsize)*CONFIG.barsize;
	red=(((size/3)*2)/CONFIG.barsize)*CONFIG.barsize;
	peakfall=CONFIG.peakfall;
	if (CONFIG.peak) falloff=(peakfall*2)+CONFIG.barfall+(*X/100);
	else falloff=(*X/100)+CONFIG.barfall;
	
		
	bar[8]=*Y/2;
	bar[0]=*Y/16;
	bar[4]=bar[0]+((bar[8]-bar[0])/2);
	bar[2]=bar[0]+((bar[4]-bar[0])/2);
	bar[6]=bar[8]-((bar[8]-bar[4])/2);
	bar[1]=bar[0]+((bar[2]-bar[0])/2);
	bar[3]=bar[2]+((bar[4]-bar[2])/2);
	bar[5]=bar[4]+((bar[6]-bar[4])/2);
	bar[7]=bar[6]+((bar[8]-bar[6])/2);

	bar[16]=*Y-bar[0];
	bar[12]=bar[16]-((bar[16]-bar[8])/2);
	bar[14]=bar[16]-((bar[16]-bar[12])/2);
	bar[10]=bar[8]+((bar[12]-bar[8])/2);
	bar[15]=bar[16]-((bar[16]-bar[14])/2);
	bar[13]=bar[14]-((bar[14]-bar[12])/2);
	bar[11]=bar[12]-((bar[12]-bar[10])/2);
	bar[9]=bar[10]-((bar[10]-bar[8])/2);

	for (ctr=0;ctr<=7;ctr++) level[ctr]=MUSIC->Spectrum[0][CONFIG.barmonitor[ctr]];
	for (ctr=0,ctx=15;ctr<=7;ctr++,ctx--) level[ctx]=MUSIC->Spectrum[1][CONFIG.barmonitor[ctr]];
	
	for (ctr=0;ctr<=15;ctr++)
	{
		if (level[ctr]>CONFIG.barsense) level[ctr]=CONFIG.barsense;
		level[ctr]=level[ctr]*(size/CONFIG.barsense);
		
		if (xlevel[ctr]<=level[ctr]) xlevel[ctr]=level[ctr];
		else xlevel[ctr]-=falloff;

		if (xlevel[ctr]>=size) xlevel[ctr]=size-CONFIG.barsize;
		if (xlevel[ctr]<=0) xlevel[ctr]=1;

		xlevel[ctr]=(xlevel[ctr]/CONFIG.barsize)*CONFIG.barsize;

		if (CONFIG.peak)
		{
			if (peak[ctr]<=xlevel[ctr]) peak[ctr]=xlevel[ctr];
			else peak[ctr]-=peakfall;
						
			if (peak[ctr]+CONFIG.barsize>=size) peak[ctr]=size-CONFIG.barsize;
	
			peak[ctr]=(peak[ctr]/CONFIG.barsize)*CONFIG.barsize;
		}
	}
	
	box((s-2)-org,bar[0],s-2,bar[1]-1,0,stoh(CONFIG.ledoffcolor1));
	box((s-2)-org,bar[15]+1,s-2,bar[16],0,stoh(CONFIG.ledoffcolor1));
	
	box((s-2)-red,bar[0],(s-2)-org,bar[1]-1,0,stoh(CONFIG.ledoffcolor2));
	box((s-2)-red,bar[15]+1,(s-2)-org,bar[16],0,stoh(CONFIG.ledoffcolor2));

	box(12,bar[0],(s-2)-red,bar[1]-1,0,stoh(CONFIG.ledoffcolor3));
	box(12,bar[15]+1,(s-2)-red,bar[16],0,stoh(CONFIG.ledoffcolor3));

	box((s-2)-xlevel[0],bar[0],s-2,bar[1]-1,0,stoh(CONFIG.ledoncolor1));
	box((s-2)-xlevel[15],bar[15]+1,s-2,bar[16],0,stoh(CONFIG.ledoncolor1));

	if (xlevel[0]>=org) box((s-2)-xlevel[0],bar[0],(s-2)-org,bar[1]-1,0,stoh(CONFIG.ledoncolor2));
	if (xlevel[15]>=org) box((s-2)-xlevel[15],bar[15]+1,(s-2)-(org),bar[16],0,stoh(CONFIG.ledoncolor2));

	if (xlevel[0]>=red) box((s-2)-xlevel[0],bar[0],(s-2)-red,bar[1]-1,0,stoh(CONFIG.ledoncolor3));
	if (xlevel[15]>=red) box((s-2)-xlevel[15],bar[15]+1,(s-2)-red,bar[16],0,stoh(CONFIG.ledoncolor3));
	
	if (CONFIG.peak)
	{
		if (peak[0]>=red) box((s-2)-(peak[0]+CONFIG.barsize),bar[0],(s-2)-peak[0],bar[1]-1,0,stoh(CONFIG.ledoncolor3));
		if (peak[0]>=org && peak[0]<red) box((s-2)-(peak[0]+CONFIG.barsize),bar[0],(s-2)-peak[0],bar[1]-1,0,stoh(CONFIG.ledoncolor2));
		if (peak[0]<org) box((s-2)-(peak[0]+CONFIG.barsize),bar[0],(s-2)-peak[0],bar[1]-1,0,stoh(CONFIG.ledoncolor1));

		if (peak[15]>=red) box((s-2)-(peak[15]+CONFIG.barsize),bar[15]+1,(s-2)-peak[15],bar[16],0,stoh(CONFIG.ledoncolor3));
		if (peak[15]>=org && peak[15]<red) box((s-2)-(peak[15]+CONFIG.barsize),bar[15]+1,(s-2)-peak[15],bar[16],0,stoh(CONFIG.ledoncolor2));
		if (peak[15]<org) box((s-2)-(peak[15]+CONFIG.barsize),bar[15]+1,(s-2)-peak[15],bar[16],0,stoh(CONFIG.ledoncolor1));
	}

	for (ctx=1;ctx<=size/CONFIG.barsize;ctx++) line((s-2)-(CONFIG.barsize*ctx),bar[0],(s-2)-(CONFIG.barsize*ctx),bar[1]-1,stoh(CONFIG.backcolor));
	for (ctx=1;ctx<=size/CONFIG.barsize;ctx++) line((s-2)-(CONFIG.barsize*ctx),bar[15]+1,(s-2)-(CONFIG.barsize*ctx),bar[16],stoh(CONFIG.backcolor));

	for (ctr=1;ctr<=14;ctr++)
	{
		box((s-2)-org,bar[ctr]+1,s-2,bar[ctr+1]-1,0,stoh(CONFIG.ledoffcolor1));
		box((s-2)-red,bar[ctr]+1,(s-2)-org,bar[ctr+1]-1,0,stoh(CONFIG.ledoffcolor2));
		box(12,bar[ctr]+1,(s-2)-red,bar[ctr+1]-1,0,stoh(CONFIG.ledoffcolor3));
		box((s-2)-xlevel[ctr],bar[ctr]+1,s-2,bar[ctr+1]-1,0,stoh(CONFIG.ledoncolor1));
		if (xlevel[ctr]>=org) box((s-2)-xlevel[ctr],bar[ctr]+1,(s-2)-org,bar[ctr+1]-1,0,stoh(CONFIG.ledoncolor2));
		if (xlevel[ctr]>=red) box((s-2)-xlevel[ctr],bar[ctr]+1,(s-2)-red,bar[ctr+1]-1,0,stoh(CONFIG.ledoncolor3));
		
		if (CONFIG.peak)
		{
			if (peak[ctr]>=red) box((s-2)-(peak[ctr]+CONFIG.barsize),bar[ctr]+1,(s-2)-peak[ctr],bar[ctr+1]-1,0,stoh(CONFIG.ledoncolor3));
			if (peak[ctr]>=org && peak[ctr]<red) box((s-2)-(peak[ctr]+CONFIG.barsize),bar[ctr]+1,(s-2)-peak[ctr],bar[ctr+1]-1,0,stoh(CONFIG.ledoncolor2));
			if (peak[ctr]<org) box((s-2)-(peak[ctr]+CONFIG.barsize),bar[ctr]+1,(s-2)-peak[ctr],bar[ctr+1]-1,0,stoh(CONFIG.ledoncolor1));
		}

		for (ctx=1;ctx<=size/CONFIG.barsize;ctx++) line((s-2)-(CONFIG.barsize*ctx),bar[ctr]+1,(s-2)-(CONFIG.barsize*ctx),bar[ctr+1]-1,stoh(CONFIG.backcolor));
		if (CONFIG.barstyle==3) box(11,bar[ctr]+1,s-2,bar[ctr+1]-1,4,0);
	}

	if (CONFIG.barstyle==3) box(11,bar[0],s-2,bar[1]-1,4,0);
	if (CONFIG.barstyle==3) box(11,bar[15]+1,s-2,bar[16],4,0);

	if (CONFIG.barstyle==2) box(11,bar[0],s-2,bar[16],4,0);
	if (CONFIG.barstyle==1) box(11,bar[0],s-2,bar[16],3,0);

	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
unsigned long stoh(char *string)
{
	register int ctr1,ctr3;
	unsigned long ctr2,sum[8];
	
	if (strlen(string) > 8) return 0;
	for (ctr1=0,ctr2=1,ctr3=strlen(string)-1;ctr3>=0;ctr1++,ctr2*=16,ctr3--)
	{
		switch(string[ctr3])
		{
		case 'F':
			sum[ctr1]=ctr2*15;
			break;
		case 'E':
			sum[ctr1]=ctr2*14;
			break;
		case 'D':
			sum[ctr1]=ctr2*13;
			break;
		case 'C':
			sum[ctr1]=ctr2*12;
			break;
		case 'B':
			sum[ctr1]=ctr2*11;
			break;
		case 'A':
			sum[ctr1]=ctr2*10;
			break;
		case '9':
			sum[ctr1]=ctr2*9;
			break;
		case '8':
			sum[ctr1]=ctr2*8;
			break;
		case '7':
			sum[ctr1]=ctr2*7;
			break;
		case '6':
			sum[ctr1]=ctr2*6;
			break;
		case '5':
			sum[ctr1]=ctr2*5;
			break;
		case '4':
			sum[ctr1]=ctr2*4;
			break;
		case '3':
			sum[ctr1]=ctr2*3;
			break;
		case '2':
			sum[ctr1]=ctr2*2;
			break;
		case '1':
			sum[ctr1]=ctr2*1;
			break;
		case '0':
			sum[ctr1]=0;
			break;
		default:
			return 0;
		}
	}
	
	for (ctr1=1;ctr1<=7;ctr1++) sum[0]+=sum[ctr1];
	
	return sum[0];
	
	return 0;
}
///////////////////////////////////////////////////////////////////////////////////////////////
void strentry(char *entry,char *strvar,char *filename)
{
	(void)entry;
	(void)strvar;
	(void)filename;
	return;

}
/////////////////////////////////////////////////////////////////////////////////////////////// 
void intentry(char *entry,int *intvar,char *filename)
{
	(void)entry;
	(void)intvar;
	(void)filename;
	return;
}
///////////////////////////////////////////////////////////////////////////////////////////////
