// intelligent file ops

#ifndef _IFILE_H_
#define _IFILE_H_

#define I_MEM 0
#define I_DISK 1
//#define I_MEM_DB 2
#define I_DISK_DB 3

#include <stdio.h>

typedef struct {
  char filename[24];
  long start;
  long size;
} IDBENTRY;

typedef struct {
  int type;
  char filename[64];
  unsigned char *data;
  int files;
  IDBENTRY *entry;
} IDB;

typedef struct {
  IDB *idb;
  int type;
  FILE *fp;
  unsigned char *data;
  long position;
} IFILE;


// compability stuff (for easy portin')
#define iopen(x,y) iopen_disk(x)

extern IFILE *iopen_disk(  char *filename );
extern IFILE *iopen_disk_noidb(  char *filename );
extern IFILE *iopen_mem( void *datapointer );

extern void iclose( IFILE *iff );

extern long iread( void *data, long length, long repeat, IFILE *iff );
extern long iread( void *data, long length, IFILE *iff );

extern unsigned char igetc( IFILE *iff );

// IDB stuff
extern IDB *idb_disk(  char *filename );
extern IDB *idb_mem( void *data );

extern void idb_activate( IDB *idb );
extern void idb_deactivate();

extern void iclose( IDB *idb );

extern IFILE *idb_open(  char *filename );
extern long idb_lookup( IDB *idb, char *fn );

extern void ifile_setroot( char *rootdir );

#endif
