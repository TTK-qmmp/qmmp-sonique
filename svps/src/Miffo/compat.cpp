#include "new3d/ifile.h"

void DEBUG(char *, ...)
{
}

void CRASH(char *, ...)
{
}

IFILE *iopen_disk(char *)
{
    return nullptr;
}

IFILE *iopen_disk_noidb(char *)
{
    return nullptr;
}

IFILE *iopen_mem(void *)
{
    return nullptr;
}

void iclose(IFILE *)
{
}

void iclose(IDB *)
{
}

long iread(void *, long, long, IFILE *)
{
    return 0;
}

long iread(void *, long, IFILE *)
{
    return 0;
}

unsigned char igetc(IFILE *)
{
    return 0;
}

IDB *idb_disk(char *)
{
    return nullptr;
}

IDB *idb_mem(void *)
{
    return nullptr;
}

void idb_activate(IDB *)
{
}

void idb_deactivate()
{
}

IFILE *idb_open(char *)
{
    return nullptr;
}

long idb_lookup(IDB *, char *)
{
    return 0;
}

void ifile_setroot(char *)
{
}
