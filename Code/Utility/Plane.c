#include "Plane.h"
#ifndef EMULATOR_H
#include "..\Include\math.h"
#endif

segment("pm_sdram") void Plane_Clear(Plane *p){
	p->a=0;
	p->b=0;
	p->c=0;
	p->d=0;
}

segment("pm_sdram") void Plane_Create(Plane *p,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3){
	p->a = (y2-y1)*(z3-z1)-(y3-y1)*(z2-z1);
	p->b = (x3-x1)*(z2-z1)-(x2-x1)*(z3-z1);
	p->c = (x2-x1)*(y3-y1)-(x3-x1)*(y2-y1);
	p->d = -x1*p->a-y1*p->b-z1*p->c;	
}

segment("pm_sdram") void Plane_Create2(Plane *p,V3 *normal,V3 *origin){
	p->a = normal->x;
	p->b = normal->y;
	p->c = normal->z;
	p->d = -p->a*origin->x-p->b*origin->y-p->c*origin->z;
}
	
segment("pm_sdram") void Plane_GetNorm(Plane *p,V3 *out_normal){
	out_normal->x = p->a;
	out_normal->y = p->b;
	out_normal->z = p->c;
	
	V3_Normalize(out_normal);
}

segment("pm_sdram") void Plane_GetSpaceBasis(Plane *p,V3 *origin,SpaceBasis *out_basis){
	//Costruisce una base di vettori per XYZ sul piano applicata alla proiezione verticale di origin sul piano stesso
	origin->z = Plane_GetZ(p,origin);
	
	//vz
	Plane_GetNorm(p,&out_basis->vz);
	//vx
	V3 v;
	V3_CrossProduct(&out_basis->vz,V3_Create2(&v,0,1,0),&out_basis->vx);
	V3_GetInverse(&out_basis->vx);
	V3_Normalize(&out_basis->vx);
	//vy
	V3_CrossProduct(&out_basis->vz,&out_basis->vx,&out_basis->vy);
	V3_Normalize(&out_basis->vy);
	
	out_basis->origin = *origin;
}


segment("pm_sdram") float Plane_GetZ(Plane *p,V3 *point){
	return -(p->a * point->x + p->b * point->y + p->d)/p->c;
}

/****************************************************************************************************************************/

segment("pm_sdram") void SpaceBasis_Project(SpaceBasis *b,V3 *pt,V3 *out_point){
	float x=pt->x - b->origin.x;
	float y=pt->y - b->origin.y;
	float z=pt->z;// - b->origin.z;
	
	out_point->x = b->origin.x + b->vx.x * x + b->vy.x * y + b->vz.x * z;
	out_point->y = b->origin.y + b->vx.y * x + b->vy.y * y + b->vz.y * z;
	out_point->z = b->origin.z + b->vx.z * x + b->vy.z * y + b->vz.z * z;
}

