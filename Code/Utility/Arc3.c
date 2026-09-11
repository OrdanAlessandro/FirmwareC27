#include "Arc3.h"
#include "Circle3.h"
#ifndef EMULATOR_H
#include "..\Include\math.h"
#endif

//La funzione ha senso solo per punti complanari!
bool Arc3_Create3Point2(Arc3 *arc,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3){
	Circle3 c;
	if(!Circle3_Create3Point2(&c,x1,y1,z1,x2,y2,z2,x3,y3,z3))
		return false;
	arc->centro = c.centro;	
	arc->raggio = c.raggio;
	
	arc->p1.x = x1;
	arc->p1.y = y1;
	arc->p1.z = z1;
	
	arc->p2.x = x2;
	arc->p2.y = y2;
	arc->p2.z = z2;
	
	arc->orario = c.normale.z < 0;
	return true;
}

bool Arc3_Create3Point(Arc3 *arc,V3* p1,V3* p2,V3* p3){
	return Arc3_Create3Point2(arc,p1->x,p1->y,p1->z,p2->x,p2->y,p2->z,p3->x,p3->y,p3->z);
}

