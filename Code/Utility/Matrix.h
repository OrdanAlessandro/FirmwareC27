#ifndef MATRIX_
#define MATRIX_

#include "V3.h"

//Struttura matrice per vettori riga prodotto a destra

typedef struct{
	bool enabled;	
	float data[4][4];
	
}Matrix;


//Annulla la matrice
Matrix * Matrix_Clear(Matrix *m);

//Crea matrice di rotazione attorno al vettore unitario (ux,uy,uz) di angolo angle_deg
Matrix* Matrix_CreateRotation(Matrix *m,float angle_deg,V3 normalized_axis);

//Abilita o disabilita la trasformazione
Matrix* Matrix_Enable(Matrix *m, bool enable);

//Ritorna se la matrice di trasformazione è abilitata
bool Matrix_Enabled(const Matrix *m);

//Crea matrice identità, resetta traslazioni
Matrix * Matrix_Identity(Matrix *m);

//Calcola prototto result = m1*m2 e ritorna result
Matrix* Matrix_Product(const Matrix* m1,const Matrix* m2,Matrix* result);

//Moltiplica M per la matrice di tralazione m=m*T(x,y,z)
Matrix* Matrix_Translate(Matrix *m,float x,float y,float z);

//Moltiplica M per la matrice di rotazione m=m*R
Matrix* Matrix_Rotate(Matrix *m,float angle_deg,V3 normalized_axis);

//Trasforma la posizione P(XYZ) = P*M
void Matrix_Transform(const Matrix* m1,float *x,float *y, float *z);
void Matrix_TransformW(const Matrix* m1,float *x,float *y, float *z,float w);

//Ritorna true se la matrice agisce solo sulle componenti XY
bool Matrix_IsXYTransform(const Matrix* m);

//Ritorna true se la matrice ha componente rotazionale
bool Matrix_HasRotation(const Matrix* m);

#endif
