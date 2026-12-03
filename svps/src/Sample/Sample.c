/*====================================================================================
 
	Sonique Visual Plugin API

        (c) 1999 Sonique Team, edited by Rajesh Singh (shock@ihug.com.au)

====================================================================================*/

#ifdef _WIN32
#include <windows.h>
#endif
#include "vis.h"

/*====================================================================================
	Definitions of the functions for Plug-In (don't change)
====================================================================================*/
void initialize(void);
bool render(unsigned int* Video, int width, int height, int pitch, VisData* pVD);
bool savesettings(char* FileName);
bool opensettings(char* FileName);
bool deinit(void);
bool clicked(int x, int y, int buttons);
bool receivequeryinterface(QueryInterface* Interface);

/*====================================================================================
	The actual details for your plugin

	1. Reserved (leave as NULL)
	2. Plug-In Name (char*, the name you want displayed when your plug-in is playing)
	3. Options (VI_WAVEFORM - if you need the waveform PCM data
	            VI_SPECTRUM - if you need the spectrum FFT data
				SONIQUEVISPROC - if you want user defined blurs to effect your plugin)
	4. Name of the Initialize function (leave as is)
	5. Name of the Render function (leave as is)
	6. Name of the SaveSettings function (leave as is)
	7. Name of the OpenSettings function (leave as is)
====================================================================================*/
VisInfo plugin = 
{
	1,
	"Sample Visual",
	VI_SPECTRUM|SONIQUEVISPROC,
	&initialize,
	&render,
	&savesettings,
	&opensettings,
	&deinit,
	&clicked,
	&receivequeryinterface
};

/*====================================================================================
	Definition of the DLL export (don't change)
====================================================================================*/
DLLEXPORT VisInfo* QueryModule(void)
{
	return &plugin;
}

/*====================================================================================
	Definition of the Initialize function

		fill in with whatever you need to initialize, this gets called before the 
		plug-in starts.

		you can leave it empty (as is).
====================================================================================*/
void initialize(void)
{
}

/*====================================================================================
	Definition of the Render function

		this is where you place your visual code, 
		
			Render should draw a whole frame into the 32 bit ABGR buffer (for blur, smoke 
			and zoom to work it should, rather than replacing the video data, add to it 
			using bitwise or, saturated add, or	alpha blend). Make sure not to exceed the 
			boundaries given. 'Pitch' specifies	the distance, in pixels, between the start 
			of each line. If you have a pointer	at the start of a line, Pointer+Pitch is 
			the start of the next line and Pointer-Pitch is the start of the previous.

		this is the only function that you have to have something in.

			Called for each frame. Pitch is in pixels and can be negative.
			Render like this:
			for (y = 0; y < height; y++)
			{
			   for (x = 0; x < width; x++)
			      Video[x] = <pixel value>;
			  Video += pitch;
			}
						OR
			void PutPixel(int x, int y, unsigned long Pixel)
			{
			   _ASSERT( x >= 0 && x < width && y >= 0 && y < height );
			  Video[y*pitch+x] = Pixel;
			}

		return TRUE when you've finished draw to the buffer.

====================================================================================*/
bool render(unsigned int* Video, int width, int height, int pitch, VisData* pVD)
{
	int x, y;

	// travel the width of the buffer

	for(x = 0; x < width; x ++)
	{
		// draw the left channel spectrum data, making sure that if the data is greater then half the height
		// of the buffer, then cut it down, so no buffer overuns...  and then do the same with the right 
		// channel data. (really simple no-expense paid example)

		y = ((height/2) - pVD->Spectrum[0][x&255]);
		if(y < 0) y = height/2;
		Video[y*pitch + x] = 0xffffffff;

		y = ((height/2) + pVD->Spectrum[1][x&255]);
		if(y > (height-1)) y = height/2;
		Video[y*pitch + x] = 0xffffffff;
	}

	return true;
}

/*====================================================================================
	Definition of the SaveSettings function

		to save the settings of anything you want regarding your plugin.

		use WritePrivateProfileString to save the settings.
			ie. WritePrivateProfileString("my plugin", "brightness", "3", FileName);

		return TRUE if the saving worked or FALSE if it failed.

		you can leave it empty (as is).
====================================================================================*/
bool savesettings(char* FileName)
{
	return true;
}

/*====================================================================================
	Definition of the OpenSettings function

		to open the settings of anything you want regarding your plugin.

		use GetPrivateProfileString to save the settings.
			ie. char BrightnessBuffer[256];
				GetPrivateProfileString("my plugin", "brightness", "3", BrightnessBuffer, sizeof(BrightnessBuffer), FileName);

		return TRUE if the opening worked or FALSE if it failed.

		you can leave it empty (as is).
====================================================================================*/
bool opensettings(char* FileName)
{
	return true;
}

bool deinit(void)
{
	return true;
}

bool clicked(int x, int y, int buttons)
{
	return true;
}

bool receivequeryinterface(QueryInterface* Interface)
{
	return true;
}
