#ifndef CIRCLE3_H
#define CIRCLE3_H

#include "V3.h"

#ifndef M_PI
#define M_PI (3.1415926535897932384626433832795)
#endif


typedef struct{
	V3 normale;
	V3 centro;
	float raggio;
}Circle3;


segment("pm_sdram") Circle3 Circle3_Create3Point(float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3);

segment("pm_sdram") bool Circle3_Create3Point2(Circle3 *circle,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3);

segment("pm_sdram") float Circle3_GetDistance(Circle3 *circle,float x,float y,float z);

segment("pm_sdram") float Circle3_GetDistance2(Circle3 *circle,float x,float y,float z);

#endif
