// rendertype
#define MATERIAL_WIREFRAME       1
#define MATERIAL_NORMAL          2
#define MATERIAL_ENVIRONMENT     4
#define MATERIAL_TWOSIDED        8
#define MATERIAL_ADDITIVE        16

typedef struct {
  char name[32];
  int width;
  int height;
  int type;
  long *bitmap;
} MATERIAL;

void material_create( MATERIAL *mat, char *name );
void material_destroy( MATERIAL *mat );
void material_load_fp( MATERIAL *mat, IFILE *fp );
