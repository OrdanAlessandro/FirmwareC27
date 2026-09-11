#include "Circle3.h"
#ifndef EMULATOR_H
#include "..\Include\math.h"
#endif

bool Circle3_Create3Point2(Circle3 *circle,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3){
	
	long double zero_tolerance = 0.00000000001;

	//Imposta cerchio nullo
	V3_Set(&circle->centro,0,0,0);
	V3_Set(&circle->normale,0,0,0);
	circle->raggio = 0;
	
	//Calcola arco 3D passante per tre punti, trasla P1 sull'origine per ridurre la dimensione dei numeri
	V3 p1; V3_Create2(&p1,0,0,0);
	V3 p2; V3_Create2(&p2,x2-x1,y2-y1,z2-z1);
	V3 p3; V3_Create2(&p3,x3-x1,y3-y1,z3-z1);
	
	V3 v12,v13,v23;

	long double s,a,b,c,b1,b2,b3;
	
	//Calcola i lati del triangolo avente i tre punti come estremi
	v12 = p2;
	v13 = p3;
	V3_Difference(&p3,&p2,&v23);
	
	//Calcola la lunghezza dei tre lati del triangolo
	a = V3_GetNorm(&v23);
	b = V3_GetNorm(&v13);
	c = V3_GetNorm(&v12);	
	
	//Calcola raggio e centro dell'arco tramite la formula sul cerchio ciscoscritto http://en.wikipedia.org/wiki/Circumscribed_circle
	s = (a + b + c) / 2.;
	//d = 4*sqrtd(s * (s - a) * (s - b) * (s - c));
	
	//if(fabsf(d)<zero_tolerance)
	//	return false;
	
	b1 = a*a * (b*b + c*c - a*a);
	b2 = b*b * (a*a + c*c - b*b);
    b3 = c*c * (a*a + b*b - c*c);

	s = b1+b2+b3;

	if(fabsf(s)<zero_tolerance)
		return false;
		
	b1/=s;
	b2/=s;
	b3/=s;
	
	circle->centro.x = (p2.x*b2 + p3.x*b3) + x1;
	circle->centro.y = (p2.y*b2 + p3.y*b3) + y1;
	circle->centro.z = (p2.z*b2 + p3.z*b3) + z1;
	
	V3_Create2(&p1,x1,y1,z1);
	circle->raggio = V3_GetDistance(&circle->centro,&p1);//(a*b*c)/d;
#ifdef FIRMWARE_EMULATOR
	V3_Create2(&p2,x2,y2,z2);
	V3_Create2(&p3,x3,y3,z3);
	//double test_raggio = (a*b*c)/d;
	double test_raggio2 = V3_GetDistance(&circle->centro,&p2);
	double test_raggio3 = V3_GetDistance(&circle->centro,&p3);
#endif

	V3_CrossProduct(&v12,&v23,&circle->normale);
	V3_Normalize(&circle->normale);
	
	return true;
}

Circle3 Circle3_Create3Point(float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3){
	Circle3 circle;
	Circle3_Create3Point2(&circle,x1,y1,z1,x2,y2,z2,x3,y3,z3);
	return circle;
}

float Circle3_GetDistance(Circle3 *circle,float x,float y,float z){
	float distance;
	//Proiezione di P sul piano: P->P1
	V3 p;V3_Create(x,y,z);
	V3 n=circle->normale;
	V3 diff; V3_Difference(&p,&circle->centro,&diff);
	V3_Product(&n,V3_DotProduct(&diff,&n),&n);

	V3 p1; V3_Difference(&p,&n,&p1);
	//Proiezione di P1 sulla circonferenza
	V3_Difference(&p1,&circle->centro,&p1);
	V3_Normalize(&p1);
	V3_Product(&p1,circle->raggio,&p1);
	V3_Sum(&p1,&circle->centro,&p1);

	if(p1.x == circle->centro.x && p1.y == circle->centro.y && p1.z == circle->centro.z){
		//P1 == centro
		//Ottiene il quadrato della distanza
		distance = V3_GetDistance2(&p,&p1);
		if(distance==0)
			return circle->raggio;
			
		return sqrtf(circle->raggio*circle->raggio + distance); //NB distance è già il quadrato!
	}

	
	//Distanza di P da P1
	distance = V3_GetDistance(&p,&p1);
	return distance;
}

float Circle3_GetDistance2(Circle3 *circle,float x,float y,float z){
	float distance2;
	
	//Proiezione di P sul piano: P->P1
	V3 p;
	V3_Create2(&p,x,y,z);
	
	V3 n=circle->normale;
	V3 diff; V3_Difference(&p,&circle->centro,&diff);
	V3_Product(&n,V3_DotProduct(&diff,&n),&n);

	V3 p1; V3_Difference(&p,&n,&p1);
	//Proiezione di P1 sulla circonferenza
	V3_Difference(&p1,&circle->centro,&p1);
	V3_Normalize(&p1);
	V3_Product(&p1,circle->raggio,&p1);
	V3_Sum(&p1,&circle->centro,&p1);

	if(p1.x == circle->centro.x && p1.y == circle->centro.y && p1.z == circle->centro.z){
		//P1 == centro
		//Ottiene il quadrato della distanza
		distance2 = V3_GetDistance2(&p,&p1);
		if(distance2==0)
			return circle->raggio*circle->raggio;
			
		return (circle->raggio*circle->raggio + distance2); //NB distance è già il quadrato!
	}

	
	//Distanza di P da P1
	distance2 = V3_GetDistance2(&p,&p1);
	return distance2;
}

