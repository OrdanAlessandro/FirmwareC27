#include "Quaternion.h"
#include "V3.h"
#include "..\Include\math.h"
#include "..\Include\define.h"

#define EPS_ANGLE_DEG 1e-9     /* soglia per considerare l’angolo nullo   */
#define EPS_NORM      1e-12    /* soglia per divisioni sicure            */

segment("pm_sdram")  Quat Quat_FromAxisAngle(const V3 *aa){            /*x,y,z: norma=angolo in gradi*/

	double theta_deg = V3_GetNorm(aa);
	if (theta_deg < EPS_ANGLE_DEG) {          /* rotazione identità            */
		return (Quat){1.0, 0.0, 0.0, 0.0};
	}
	double theta_rad = Deg2Rad(theta_deg);
	double half_sin = sin(theta_rad * 0.5);
	double half_cos = cos(theta_rad * 0.5);
	
	V3 axis;
	V3_Product(aa, 1.0 / theta_deg,&axis);
	
	return (Quat){
		half_cos,
		axis.x* half_sin,
		axis.y* half_sin,
		axis.z* half_sin
	};
}


//Prodotto tra quaternioni
segment("pm_sdram") Quat Quat_Multiply(Quat a, Quat b){
	return (Quat){
		a.w* b.w - a.x * b.x - a.y * b.y - a.z * b.z,
			a.w* b.x + a.x * b.w + a.y * b.z - a.z * b.y,
			a.w* b.y - a.x * b.z + a.y * b.w + a.z * b.x,
			a.w* b.z + a.x * b.y - a.y * b.x + a.z * b.w
	};
}

//Coniugato quaternionico
segment("pm_sdram") Quat Quat_Conjugate(Quat q) { 
	return (Quat){ q.w, -q.x, -q.y, -q.z }; 
}

//Calcola la trasformazione relativa da A->B
segment("pm_sdram") Quat Quat_Relative(Quat qa,Quat qb) { 
	return Quat_Multiply(qb, Quat_Conjugate(qa));
}
