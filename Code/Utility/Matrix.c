#include "Matrix.h"
#include "V3.h"
#include "..\Include\math.h"
#include "..\Include\define.h"

#include <string.h>
#include <math.h>

//Annulla la matrice
segment("pm_sdram") Matrix * Matrix_Clear(Matrix *m){
	Matrix_Identity(m);
	Matrix_Enable(m,false);
	return m;
}


//Abilita o disabilita la trasformazione
segment("pm_sdram") Matrix* Matrix_Enable(Matrix *m, bool enable){
	m->enabled = enable;
	return m;
}

//Ritorna se la matrice di trasformazione è abilitata
segment("pm_sdram") bool Matrix_Enabled(const Matrix *m){
	return m->enabled;	
}

//Crea matrice identità, resetta traslazioni
segment("pm_sdram") Matrix * Matrix_Identity(Matrix *m){
	memset(m->data,0,sizeof(m->data));
	m->data[0][0] = m->data[1][1] = m->data[2][2] = m->data[3][3] = 1;
	return m;
}

//Ritorna true se la matrice agisce solo sulle componenti XY
segment("pm_sdram") bool Matrix_IsXYTransform(const Matrix* m){
	if(m->data[0][2] != 0) return false;
	if(m->data[1][2] != 0) return false;
	
	return true;
}


//Ritorna true se la matrice ha componente rotazionale
segment("pm_sdram") bool Matrix_HasRotation(const Matrix* m){
	static float epsy = 0.0000001;
	if(fabs(m->data[0][1]) > epsy) return true;
	if(fabs(m->data[0][2]) > epsy) return true;
	if(fabs(m->data[1][0]) > epsy) return true;
	if(fabs(m->data[1][2]) > epsy) return true;
	if(fabs(m->data[2][0]) > epsy) return true;
	if(fabs(m->data[2][1]) > epsy) return true;
	
	return false;
}

//Calcola prototto result = m1*m2 e ritorna result
segment("pm_sdram") Matrix* Matrix_Product(const Matrix* m1,const Matrix* m2,Matrix* result){
	Matrix tmp = {0};
	Matrix* target = result;
	int row,col,i;
	if(result == m1 || result == m2) target = &tmp;
	
	for(row=0;row<4;row++){
		for(col=0;col<4;col++){
			target->data[row][col] = 0;
			for(i=0;i<4;i++) target->data[row][col] += m1->data[row][i] * m2->data[i][col];
		}
	}
	
	if(result == m1 || result == m2)
		memcpy(result->data,target->data,sizeof(target->data));
		
	return result;
}

//Moltiplica M per la matrice di tralazione m=m*T(x,y,z)
segment("pm_sdram") Matrix* Matrix_Translate(Matrix *m,float x,float y,float z){
	m->data[3][0]+=x;
	m->data[3][1]+=y;
	m->data[3][2]+=z;
	return m;
}

//Crea matrice di rotazione
segment("pm_sdram") Matrix* Matrix_CreateRotation(Matrix *m,float angle_deg,V3 u){
	float c = cos(Deg2Rad(angle_deg));
	float s = sin(Deg2Rad(angle_deg));
	
	Matrix_Identity(m);
	
	m->data[0][0] = u.x*u.x*(1-c)+c;		m->data[0][1] = u.x*u.y*(1-c)+u.z*s;	m->data[0][2] = u.x*u.z*(1-c)-u.y*s;
	m->data[1][0] = u.x*u.y*(1-c)-u.z*s;	m->data[1][1] = u.y*u.y*(1-c)+c;		m->data[1][2] = u.y*u.z*(1-c)+u.x*s;
	m->data[2][0] = u.x*u.z*(1-c)+u.y*s;	m->data[2][1] = u.y*u.z*(1-c)-u.x*s;	m->data[2][2] = u.z*u.z*(1-c)+c;
	
	return m;
}


//Moltiplica M per la matrice di rotazione R data dalla rotazione canonica attorno al vettore unitario U(x,y,z) m=m*Ru
segment("pm_sdram") Matrix* Matrix_Rotate(Matrix *m,float angle_deg,V3 normalized_axis){
	Matrix R;
	Matrix_CreateRotation(&R,angle_deg,normalized_axis);
	
	Matrix_Product(m,&R,m);
	return m;
}


segment("pm_sdram") void Matrix_TransformW(const Matrix* m,float *x,float *y, float *z,float w){
	if(!m->enabled) return;
	
	V3 tmp = {0};
	V3 res = {0};
	int i,j;
	if(x) tmp.x = *x;
	if(y) tmp.y = *y;
	if(z) tmp.z = *z;
	
	for(i=0;i<3;i++){
		(&res.x)[i] = 0;
		for(j=0;j<3;j++)
			(&res.x)[i]+=(&tmp.x)[j]*m->data[j][i];
		
		//Applica traslazione
		(&res.x)[i] += w * m->data[3][i];
	}
	
	
	if(x) *x = res.x;
	if(y) *y = res.y;
	if(z) *z = res.z;
}

//Trasforma la posizione P(XYZ) = P*M
segment("pm_sdram") void Matrix_Transform(const Matrix* m,float *x,float *y, float *z){
	if(!m->enabled) return;
	
	Matrix_TransformW(m,x,y,z,1.);
}

