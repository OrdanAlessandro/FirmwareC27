#ifndef V9_H
#define V9_H

typedef struct{
	float	x;	//Ax	0	
	float	y;	//Ay	1
	float	z;	//Az	2
	float	a;	//Aa	3
	float	b;	//Ab	4
	float	c;	//Ac	5
	float 	v;	//Av	6
	float	w;	//Aw	7
	
	//RImosso l'asse U, non presente su SCNC
	//float	u;	//Au	8
	
	int flag;	//Flag dati validi
}V9;

typedef struct{
	int	x;	//Ax	0	
	int	y;	//Ay	1
	int	z;	//Az	2
	int	a;	//Aa	3
	int	b;	//Ab	4
	int	c;	//Ac	5
	int v;	//Av	6
	int	w;	//Aw	7
	//int	u;	//Au	8
}V9i;

void V9_Clear2(V9 *vec,int function);
void V9_Clear(V9 *vec);
void V9i_Clear(V9i *vec);

void V9_Create2(V9 *vec,float x,float y,float z,float a,float b,float c,float v,float w);

V9 V9_Create(float x,float y,float z,float a,float b,float c,float v,float w);

V9 V9_CreateDifference(const V9 *v2,const V9 *v1);

V9* V9_Set(V9* vec,float x,float y,float z,float a,float b,float c,float v,float w);
	
float V9_GetNorm(V9 *vector);

float V9_GetNorm2(V9 *vector);

V9* V9_GetInverse(V9 *v);

float V9_GetDistance(V9 *v1,V9 *v2);

float V9_GetDistance2(V9 *v1,V9 *v2);

//result = v2-v1
V9* V9_Difference(V9* v2,V9* v1,V9* result);

V9* V9_Sum(V9* v2,V9* v1,V9* result);

V9* V9_Product(V9* v,float factor,V9* result);

V9* V9_Division(V9* v,float divisor,V9* result);

float V9_DotProduct(V9 *v1,V9 *v2);

V9* V9_Normalize(V9* v);

bool V9_IsNullVector(V9* v);

void V9_GetPosAssi(V9* v,int function);

V9* V9_SumProd(const V9* v1,const V9* v2,float v2_fact,V9* result);

#endif
