#include "V3.h"
#include "Define.h"
#include "Quaternion.h"

#ifndef EMULATOR_H
#include "..\Include\math.h"
#endif

#ifndef M_PI
#define M_PI (3.1415926535897932384626433832795)
#endif

segment("pm_sdram") V3 V3_Create(float x,float y,float z){
	V3 v;
	v.x=x;
	v.y=y;
	v.z=z;
	return v;
}

segment("pm_sdram") V3 * V3_Create2(V3 *v,float x,float y,float z){
	v->x=x;
	v->y=y;
	v->z=z;
	return v;
}

segment("pm_sdram") V3 V3_CreateDifference(V3 *v2,V3 *v1){
	return V3_Create(v2->x - v1->x,v2->y - v1->y,v2->z - v1->z);
}


segment("pm_sdram") V3* V3_Set(V3* v,float x,float y,float z){
	v->x=x;
	v->y=y;
	v->z=z;
	return v;
}
	
segment("pm_sdram") float V3_GetNorm(const V3 *vector){
	return sqrtf(vector->x*vector->x+vector->y*vector->y+vector->z*vector->z);
}

segment("pm_sdram") float V3_GetNormXY(const V3 *vector){
	return sqrtf(vector->x*vector->x+vector->y*vector->y);
}

segment("pm_sdram") float V3_GetNormXZ(const V3 *vector){
	return sqrtf(vector->x*vector->x+vector->z*vector->z);
}


segment("pm_sdram") float V3_GetNormYZ(const V3 *vector){
	return sqrtf(vector->y*vector->y+vector->z*vector->z);
}


segment("pm_sdram") float V3_GetNorm2(V3 *vector){
	return vector->x*vector->x+vector->y*vector->y+vector->z*vector->z;
}

segment("pm_sdram") float V3_GetDistance(V3 *v1,V3 *v2){
	return sqrtf((v1->x-v2->x)*(v1->x-v2->x)+(v1->y-v2->y)*(v1->y-v2->y)+(v1->z-v2->z)*(v1->z-v2->z));
}

segment("pm_sdram") float V3_GetDistance2(V3 *v1,V3 *v2){
	return (v1->x-v2->x)*(v1->x-v2->x)+(v1->y-v2->y)*(v1->y-v2->y)+(v1->z-v2->z)*(v1->z-v2->z);
}

segment("pm_sdram") V3* V3_GetOrthoXY(V3 *v){
	float val = v->x;
	v->x = -v->y;
	v->y = val;
	return v;
}

segment("pm_sdram") V3* V3_GetOrthoXZ(V3 *v){
	float val = v->x;
	v->x = -v->z;
	v->z = val;
	return v;
}

segment("pm_sdram") V3* V3_GetOrthoYZ(V3 *v){
	float val = v->y;
	v->y = -v->z;
	v->z = val;
	return v;
}

segment("pm_sdram") V3* V3_GetInverse(V3 *v){
	v->x = -v->x;
	v->y = -v->y;
	v->z = -v->z;
	return v;
}


segment("pm_sdram") float V3_DotProduct(V3 *v1,V3 *v2){
	return (v1->x*v2->x + v1->y*v2->y + v1->z*v2->z);
}

segment("pm_sdram") V3* V3_Difference(V3* v2,V3* v1,V3* result){
	result->x = v2->x - v1->x;
	result->y = v2->y - v1->y;
	result->z = v2->z - v1->z;
	return result;
}

segment("pm_sdram") V3* V3_Sum(V3* v2,V3* v1,V3* result){
	result->x = v2->x + v1->x;
	result->y = v2->y + v1->y;
	result->z = v2->z + v1->z;
	return result;
}

segment("pm_sdram") V3* V3_Mean(V3* v1,V3* v2,V3* result){
	result->x = (v2->x + v1->x)/2;
	result->y = (v2->y + v1->y)/2;
	result->z = (v2->z + v1->z)/2;
	return result;
}

segment("pm_sdram") V3* V3_SumProd(const V3* v1,const V3* v2,float v2_fact,V3* result){
	result->x = v1->x + v2->x*v2_fact;
	result->y = v1->y + v2->y*v2_fact;
	result->z = v1->z + v2->z*v2_fact;
	return result;
}

segment("pm_sdram") V3* V3_Product(const V3* v,float factor,V3* result){
	result->x = v->x * factor;
	result->y = v->y * factor;
	result->z = v->z * factor;
	return result;
}

segment("pm_sdram") V3* V3_Divide(V3* v,float factor,V3* result){
	result->x = v->x / factor;
	result->y = v->y / factor;
	result->z = v->z / factor;
	return result;
}

segment("pm_sdram") V3* V3_Normalize(V3* v){
	float norm = V3_GetNorm(v);
	if(norm==0)
		return v;
		
	v->x/=norm;	
	v->y/=norm;
	v->z/=norm;
	return v;
}

segment("pm_sdram") V3* V3_CrossProduct(V3* v1,V3* v2,V3* result){
	result->x = v1->y * v2->z - v1->z * v2->y;
	result->y = v1->z * v2->x - v1->x * v2->z;
	result->z = v1->x * v2->y - v1->y * v2->x;
	
	return result;
}


segment("pm_sdram") V3* V3_ElementWiseProduct(V3 *v1,V3 *v2,V3* result){
	result->x = v1->x * v2->x;
	result->y = v1->y * v2->y;
	result->z = v1->z * v2->z;
	
	return result;
}



segment("pm_sdram") bool V3_IsNullVector(V3* v){
	return v->x==0 && v->y==0 && v->z==0;
}

segment("pm_sdram") float V3_GetAngle(V3 *v){
	return atan2(v->y,v->x);
}

segment("pm_sdram") float V3_GetAngleBetween(V3 *v1,V3 *v2){
	float den = V3_GetNorm(v1)*V3_GetNorm(v2);
	float cos_a = V3_DotProduct(v1,v2)/den;
	
	V3 res;
	V3_CrossProduct(v1,v2,&res);
	float sin_a = V3_GetNorm(&res)/den;

	float angle = fabs(atan2(sin_a,cos_a));
	if(angle>M_PI) angle-=M_PI;
	return angle;
}


/**********************************************************************************************//**
* 	Calcola il valore dell'angolo in radianti (orario o antiorario) tra il vettore
* 	corrente e il vettore passato come parametro.
*
*	v			Vettore in analisi
*
* 	reference  	Vettore di riferimento. L'angolo considerato è quello compreso tra il
* 				vettore di riferimento e il rappresentante del vettore corrente consecutivo
* 				a quello di riferimento
* 							
* 	right_angle	Se true considera l'angolo a destra tra i due vettori, rispetto il
* 				vettore corrente, altrimenti quello a sinistra.
*
* @return	Angolo tra i due vettori (sempre positivo)
**************************************************************************************************/

segment("pm_sdram") float V3_GetAngleFrom(V3 *v,V3 *reference,bool right_angle){

	float a1 = atan2(reference->y,reference->x);
	float a2 = atan2(v->y,v->x);

	//Riporta il vettore di riferimento con l'estremo finale nell'origine ==> adegua l'angolo sommando 180°
	// a1 in [0:2PI]
	a1=M_PI+a1;

	//Casi particolari da gestire
	if(a1<M_PI && a2>a1)
		a2-=2*M_PI;
	else if(a1>M_PI && a2<0 && (a2+2*M_PI)<a1)
		a2+=2*M_PI;

	//La differenza tra a1 e a2 determina l'angolo a sinistra rispetto il vettore di riferimento
	float angle_sweep=a1-a2;

	if(right_angle)
		angle_sweep=2*M_PI-fabs(angle_sweep);

	angle_sweep=fabs(angle_sweep);

	//Poò capitare che si superi 360
	if(angle_sweep>2*M_PI)
		angle_sweep-=2*M_PI;

	return angle_sweep;
}

segment("pm_sdram") V3* V3_Rotate(V3 *v,V3 *axis_norm,float angle_rad){
	float cos_a = cos(angle_rad);
	float sin_a = sin(angle_rad);
	float x=v->x*(cos_a+axis_norm->x*axis_norm->x*(1-cos_a)) + v->y*(axis_norm->x*axis_norm->y*(1-cos_a)-axis_norm->z*sin_a) + v->z*(axis_norm->y*sin_a+axis_norm->x*axis_norm->z*(1-cos_a));
	float y=v->x*(axis_norm->z*sin_a+axis_norm->x*axis_norm->y*(1-cos_a)) + v->y*(cos_a+axis_norm->y*axis_norm->y*(1-cos_a)) + v->z*(-axis_norm->x*sin_a+axis_norm->y*axis_norm->z*(1-cos_a));
	float z=v->x*(-axis_norm->y*sin_a+axis_norm->x*axis_norm->z*(1-cos_a)) + v->y*(axis_norm->x*sin_a+axis_norm->y*axis_norm->z*(1-cos_a)) + v->z*(cos_a+axis_norm->z*axis_norm->z*(1-cos_a));
	v->x=x;
	v->y=y;
	v->z=z;
	return v;
}




segment("pm_sdram") V3* V3_RotateQuat(V3 *v,const Quat* quat){
    Quat p  = {0.0, v->x, v->y, v->z};
    Quat qr = Quat_Multiply(Quat_Multiply(*quat, p), Quat_Conjugate(*quat));
    *v = (V3){qr.x, qr.y, qr.z};
    return v;
}
