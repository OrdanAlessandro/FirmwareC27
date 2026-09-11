#include "V9.h"
#include "..\Include\math.h"
#include "..\Include\define.h"
#include "..\Include\Extern.h"

segment("pm_sdram") V9 V9_Create(float x,float y,float z,float a,float b,float c,float v,float w){
	V9 vec;
	vec.x=x;
	vec.y=y;
	vec.z=z;
	
	vec.a=a;
	vec.b=b;
	vec.c=c;
	
	vec.v=v;
	vec.w=w;
	
	return vec;
}

segment("pm_sdram") void V9_Create2(V9 *vec,float x,float y,float z,float a,float b,float c,float v,float w){
	vec->x=x;
	vec->y=y;
	vec->z=z;
	
	vec->a=a;
	vec->b=b;
	vec->c=c;
	
	vec->v=v;
	vec->w=w;
}

segment("pm_sdram") void V9_Clear2(V9 *vec,int function){
	if(function & X_funct) vec->x=0;
	if(function & Y_funct) vec->y=0;
	if(function & Z_funct) vec->z=0;
	if(function & A_funct) vec->a=0;
	if(function & B_funct) vec->b=0;
	if(function & C_funct) vec->c=0;
	if(function & V_funct) vec->v=0;
	if(function & W_funct) vec->w=0;
	vec->flag &= function;
}

segment("pm_sdram") void V9_Clear(V9 *vec){
	vec->x=0;
	vec->y=0;
	vec->z=0;
	vec->a=0;
	vec->b=0;
	vec->c=0;
	vec->v=0;
	vec->w=0;
	vec->flag = 0;
}

segment("pm_sdram") void V9i_Clear(V9i *vec){
	vec->x=0;
	vec->y=0;
	vec->z=0;
	vec->a=0;
	vec->b=0;
	vec->c=0;
	vec->v=0;
	vec->w=0;
}

segment("pm_sdram") V9 V9_CreateDifference(const V9 *v2,const V9 *v1){
	return V9_Create(v2->x - v1->x,
		v2->y - v1->y,
		v2->z - v1->z,
		v2->a - v1->a,
		v2->b - v1->b,
		v2->c - v1->c,
		v2->v - v1->v,
		v2->w - v1->w);
}


segment("pm_sdram") V9* V9_Set(V9* vec,float x,float y,float z,float a,float b,float c,float v,float w){
	vec->x=x;
	vec->y=y;
	vec->z=z;
	
	vec->a=a;
	vec->b=b;
	vec->c=c;
	
	vec->v=v;
	vec->w=w;
	return vec;
}
	
segment("pm_sdram") float V9_GetNorm(V9 *vector){
	return sqrtf(
		vector->x*vector->x+
		vector->y*vector->y+
		vector->z*vector->z+
		vector->a*vector->a+
		vector->b*vector->b+
		vector->c*vector->c+
		vector->v*vector->v+
		vector->w*vector->w);
}

segment("pm_sdram") float V9_GetNorm2(V9 *vector){
	return vector->x*vector->x+
		vector->y*vector->y+
		vector->z*vector->z+
		vector->a*vector->a+
		vector->b*vector->b+
		vector->c*vector->c+
		vector->v*vector->v+
		vector->w*vector->w;
}

segment("pm_sdram") float V9_GetDistance(V9 *v1,V9 *v2){
	return sqrtf(
		(v1->x-v2->x)*(v1->x-v2->x)+
		(v1->y-v2->y)*(v1->y-v2->y)+
		(v1->z-v2->z)*(v1->z-v2->z)+
		(v1->a-v2->a)*(v1->a-v2->a)+
		(v1->b-v2->b)*(v1->b-v2->b)+
		(v1->c-v2->c)*(v1->c-v2->c)+
		(v1->v-v2->v)*(v1->v-v2->v)+
		(v1->w-v2->w)*(v1->w-v2->w));
}

segment("pm_sdram") float V9_GetDistance2(V9 *v1,V9 *v2){
	return (v1->x-v2->x)*(v1->x-v2->x)+
		(v1->y-v2->y)*(v1->y-v2->y)+
		(v1->z-v2->z)*(v1->z-v2->z)+
		(v1->a-v2->a)*(v1->a-v2->a)+
		(v1->b-v2->b)*(v1->b-v2->b)+
		(v1->c-v2->c)*(v1->c-v2->c)+
		(v1->v-v2->v)*(v1->v-v2->v)+
		(v1->w-v2->w)*(v1->w-v2->w);
}

segment("pm_sdram") V9* V9_GetInverse(V9 *v){
	v->x = -v->x;
	v->y = -v->y;
	v->z = -v->z;
	v->a = -v->a;
	v->b = -v->b;
	v->c = -v->c;
	v->v = -v->v;
	v->w = -v->w;
	return v;
}


segment("pm_sdram") float V9_DotProduct(V9 *v1,V9 *v2){
	return (v1->x*v2->x+ 
		v1->y*v2->y+ 
		v1->z*v2->z+
		v1->a*v2->a+
		v1->b*v2->b+
		v1->c*v2->c+
		v1->v*v2->v+
		v1->w*v2->w);
}

segment("pm_sdram") V9* V9_Difference(V9* v2,V9* v1,V9* result){
	result->x = v2->x - v1->x;
	result->y = v2->y - v1->y;
	result->z = v2->z - v1->z;
	
	result->a = v2->a - v1->a;
	result->b = v2->b - v1->b;
	result->c = v2->c - v1->c;
	
	result->v = v2->v - v1->v;
	result->w = v2->w - v1->w;
	
	return result;
}

segment("pm_sdram") V9* V9_Sum(V9* v2,V9* v1,V9* result){
	result->x = v2->x + v1->x;
	result->y = v2->y + v1->y;
	result->z = v2->z + v1->z;
	
	result->a = v2->a + v1->a;
	result->b = v2->b + v1->b;
	result->c = v2->c + v1->c;
	
	result->v = v2->v + v1->v;
	result->w = v2->w + v1->w;
	
	return result;
}

segment("pm_sdram") V9* V9_Division(V9* v,float divisor,V9* result){
	result->x = v->x / divisor;
	result->y = v->y / divisor;
	result->z = v->z / divisor;
	
	result->a = v->a / divisor;
	result->b = v->b / divisor;
	result->c = v->c / divisor;
	
	result->v = v->v / divisor;
	result->w = v->w / divisor;
	return result;
}

segment("pm_sdram") V9* V9_Product(V9* v,float factor,V9* result){
	result->x = v->x * factor;
	result->y = v->y * factor;
	result->z = v->z * factor;
	
	result->a = v->a * factor;
	result->b = v->b * factor;
	result->c = v->c * factor;
	
	result->v = v->v * factor;
	result->w = v->w * factor;
	return result;
}

segment("pm_sdram") V9* V9_Normalize(V9* v){
	float norm = V9_GetNorm(v);
	if(norm==0)
		return v;
		
	v->x/=norm;	
	v->y/=norm;
	v->z/=norm;
	
	v->a/=norm;	
	v->b/=norm;
	v->c/=norm;
	
	v->v/=norm;	
	v->w/=norm;
	return v;
}


segment("pm_sdram") bool V9_IsNullVector(V9* v){
	return v->x==0 &&
		v->y==0 &&
		v->z==0 &&
		v->a==0 &&
		v->b==0 &&
		v->a==0 &&
		v->v==0 &&
		v->w==0;
}


segment("pm_sdram") V9* V9_SumProd(const V9* v1,const V9* v2,float v2_fact,V9* result){
	result->x = v1->x + v2->x*v2_fact;
	result->y = v1->y + v2->y*v2_fact;
	result->z = v1->z + v2->z*v2_fact;
	
	result->a = v1->a + v2->a*v2_fact;
	result->b = v1->b + v2->b*v2_fact;
	result->c = v1->c + v2->c*v2_fact;
	
	result->v = v1->v + v2->v*v2_fact;
	result->w = v1->w + v2->w*v2_fact;
	return result;
}


segment("pm_sdram") void V9_GetPosAssi(V9* v,int function){
	int a;
	if(function==0) function=X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct|V_funct|W_funct;

	//Assi XYZ
	for(a=Ax;a<=Az;a++){
		if(function & (X_funct<<a))
			(&v->x)[a] = (float)Vx[a].Cpos * Vx[a].Fix;	
	}
	//Assi ABCVW
	for(a=Aa;a<HMA;a++){
		if(function & (X_funct<<a))
			(&v->x)[a] = ((float)Vx[a].Cpos * Vx[a].Fix + ((float)Vx[a].Ngiri * Vx[a].Pv));
	}
}

