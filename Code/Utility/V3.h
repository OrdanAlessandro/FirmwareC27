#ifndef V3_H
#define V3_H

struct Quat;

typedef struct V3{
	float	x;
	float	y;
	float	z;
}V3;

V3 * V3_Create2(V3 *v,float x,float y,float z);

V3 V3_Create(float x,float y,float z);

V3 V3_CreateDifference(V3 *v2,V3 *v1);

V3* V3_Set(V3* v,float x,float y,float z);
	
float V3_GetNorm(const V3 *vector);

float V3_GetNorm2(V3 *vector);

V3* V3_GetOrthoXY(V3 *v);

V3* V3_GetOrthoXZ(V3 *v);

V3* V3_GetOrthoYZ(V3 *v);

V3* V3_GetInverse(V3 *v);

float V3_GetDistance(V3 *v1,V3 *v2);

float V3_GetDistance2(V3 *v1,V3 *v2);

V3* V3_Difference(V3* v2,V3* v1,V3* result);

V3* V3_Sum(V3* v2,V3* v1,V3* result);

V3* V3_Mean(V3* v1,V3* v2,V3* result);

V3* V3_SumProd(const V3* v1,const V3* v2,float v2_fact,V3* result);

V3* V3_Product(const V3* v,float factor,V3* result);

V3* V3_Divide(V3* v,float factor,V3* result);

V3* V3_CrossProduct(V3* v1,V3* v2,V3* result);

float V3_DotProduct(V3 *v1,V3 *v2);

V3* V3_ElementWiseProduct(V3 *v1,V3 *v2,V3* result);

V3* V3_Normalize(V3* v);

bool V3_IsNullVector(V3* v);

float V3_GetAngleFrom(V3 *v,V3 *reference,bool right_angle);

float V3_GetAngleBetween(V3 *v1,V3 *v2);

float V3_GetNormXY(const V3 *vector);

float V3_GetNormXZ(const V3 *vector);

float V3_GetNormYZ(const V3 *vector);

float V3_GetAngle(V3 *v);

V3* V3_Rotate(V3 *v,V3 *axis,float anlge_rad);

V3* V3_RotateQuat(V3 *p,const struct Quat* q);

#endif
