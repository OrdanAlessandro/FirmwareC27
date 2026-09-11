#ifndef PLANE_H
#define PLANE

#include "V3.h"

typedef struct{
	float	a;
	float	b;
	float	c;
	float	d;
}Plane;


typedef struct{
	V3 vx;
	V3 vy;
	V3 vz;
	V3 origin;
}SpaceBasis;



void Plane_Clear(Plane *p);

void Plane_Create(Plane *p,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3);

void Plane_Create2(Plane *p,V3 *normal,V3 *origin);

void Plane_CreateX(Plane *p,float x,float y1,float z1,float y2,float z2);

void Plane_CreateY(Plane *p,float y,float x1,float z1,float x2,float z2);
	
void Plane_GetNorm(Plane *p,V3 *out_normal);

void Plane_GetSpaceBasis(Plane *p,V3 *origin,SpaceBasis *out_basis);

float Plane_GetZ(Plane *p,V3 *point);

/****************************************************************************************************************************/

void SpaceBasis_Project(SpaceBasis *b,V3 *pt,V3 *out_point);

#endif
