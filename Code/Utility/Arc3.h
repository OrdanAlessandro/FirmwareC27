#ifndef ARC3_H
#define ARC3_H

#include "V3.h"

#ifndef M_PI
#define M_PI (3.1415926535897932384626433832795)
#endif


typedef struct{
	V3 centro;
	V3 p1;
	V3 p2;
	float raggio;
	bool orario;
}Arc3;


segment("pm_sdram") bool Arc3_Create3Point2(Arc3 *arc,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3);

segment("pm_sdram") bool Arc3_Create3Point(Arc3 *arc,V3* p1,V3* p2,V3* p3);

#endif
