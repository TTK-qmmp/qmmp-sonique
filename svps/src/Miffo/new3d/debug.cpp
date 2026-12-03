#include <stdio.h>
#include <stdarg.h>

#ifndef __WINDOWS__
#include <conio.h>
#endif

#include "debug.h"

void DEBUG( char *szError,... ) {
#ifdef __DEBUG__
#ifndef __WINDOWS__
  char szBuff[256];
  va_list vl;
  va_start(vl, szError);
  vsprintf(szBuff, szError, vl);
  printf("%s",szBuff);
  va_end(vl);
#endif
#endif
};

void CRASH( char *szError,... ) {
#ifndef __WINDOWS__
  char szBuff[256];
  va_list vl;
  va_start(vl, szError);
  vsprintf(szBuff, szError, vl);
  printf("%s",szBuff);
  va_end(vl);
//  exit(1);
#endif
};

