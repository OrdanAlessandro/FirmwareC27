#ifndef QUATERNION_H
#define QUATERNION_H
 

typedef struct Quat{
	double w;
	double x;
	double y;
	double z;
} Quat;

struct V3;

//Calcola quaternione da axis-angle
Quat Quat_FromAxisAngle(const struct V3 *aa);

//Prodotto tra quaternioni
Quat Quat_Multiply(Quat a,Quat b);

//Coniugato quaternionico
Quat Quat_Conjugate(Quat q);

//Calcola la trasformazione relativa da A->B
Quat Quat_Relative(Quat qa,Quat qb);
	
#endif
