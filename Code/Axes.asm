//--------------------------------------------------
//
//			Aux.asm	funzioni accessorie
//
//--------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"

.global _X_move, _Y_move, _Z_move,
		_A_move, _B_move, _C_move,
		_V_move, _W_move;

.global  divide;

.EXTERN _X_move_stepper, _Y_move_stepper, _Z_move_stepper;

.SEGMENT/dm seg_dmda;

.var effe;
.var quadrante;

.ENDSEG;

// -------------------------------------- AZIONAMENTI MOTORI BRUSHLESS

// entry: in R1 numero di livelli da impostare come movimento

.SEGMENT/PM     seg_pmco;

_X_move:
	//Verifica se deve gestire delay su inversione
	r3 = dm(v_Fm, i2);
	btst r3 by fm_delay_inv;
	if not sz jump X_move_delay;
	
	call Asse_Lineare;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	//Numero di impulsi da effettuare, usato da GB_filtro
	dm(_DeltaX) = r2;
	
	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_X) = r3;

	rts;
	nop;
	nop;
	
X_move_delay:
	r2 = dm(_DelX);			// delay?
	r2 = pass r2;
	if eq jump llx00;		// n
	
	//delay ancora attivo, contina attesa confermando l'ultima direzione impostata
	r2 = r2 -1;
	dm(_DelX) = r2;
	r3 = dm(_DirX);
	jump llx02;

llx00:
	r2 = r1;				// salva r1
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	r1 = dm(_DirX);			// confronta dir
	comp(r1,r3);
	if eq jump llx01;		// se la direzione non cambia nessun delay!
	
	//altrimenti imposta delay
	dm(_DirX) = r3;			// salva dir
	r2 = 7;
	dm(_DelX) = r2;			// carico delay
	jump llx02;

llx01:
	r1 = r2;				// ripristina r1
	call Asse_Lineare;

	//Numero di impulsi da effettuare, usato da GB_filtro
	dm(_DeltaX) = r2;
	
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	dm(_DirX) = r3;

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

llx02:
	dm(Pulse_X) = r3;

llx03:
	rts;
	nop;
	nop;
	
_X_move.END:


_Y_move:
	//Verifica se deve gestire delay su inversione
	r3 = dm(v_Fm, i2);
	btst r3 by fm_delay_inv;
	if not sz jump Y_move_delay;
	
	call Asse_Lineare;
	
	//Numero di impulsi da effettuare, usato da GB_filtro
	dm(_DeltaY) = r2;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_Y) = r3;

	rts;
	nop;
	nop;
	
Y_move_delay:
	r2 = dm(_DelY);			// delay?
	r2 = pass r2;
	if eq jump lly00;		// n
	r2 = r2 -1;
	dm(_DelY) = r2;
	r3 = dm(_DirY);
	jump lly02;

lly00:
	r2 = r1;				// salva r1
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	r1 = dm(_DirY);			// confronta dir
	comp(r1,r3);
	if eq jump lly01;
	dm(_DirY) = r3;			// salva dir
	r2 = 7;
	dm(_DelY) = r2;			// carico delay
	jump lly02;

lly01:
	r1 = r2;				// ripristina r1
	call Asse_Lineare;
	
	//Numero di impulsi da effettuare, usato da GB_filtro
	dm(_DeltaY) = r2;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	dm(_DirY) = r3;

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

lly02:
	dm(Pulse_Y) = r3;

lly03:
	rts;
	nop;
	nop;
	
_Y_move.END:


_Z_move:
	//Verifica se deve gestire delay su inversione
	r3 = dm(v_Fm, i2);
	btst r3 by fm_delay_inv;
	if not sz jump Z_move_delay;
	
	call Asse_Lineare;
	
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_Z) = r3;

	rts;
	nop;
	nop;
	
Z_move_delay:
	r2 = dm(_DelZ);			// delay?
	r2 = pass r2;
	if eq jump llz00;		// n
	r2 = r2 -1;
	dm(_DelZ) = r2;
	jump llz03;

llz00:
	r2 = r1;				// salva r1
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	r1 = dm(_DirZ);			// confronta dir
	comp(r1,r3);
	if eq jump llz01;
	dm(_DirZ) = r3;			// salva dir
	r2 = 7;
	dm(_DelZ) = r2;			// carico delay
	jump llz02;

llz01:
	r1 = r2;				// ripristina r1
	call Asse_Lineare;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	dm(_DirZ) = r3;

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

llz02:
	dm(Pulse_Z) = r3;
	
llz03:
	rts;
	nop;
	nop;
	
_Z_move.END:

_A_move:
	call Asse_Rotazione;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_A) = r3;

	rts;
	nop;
	nop;
_A_move.END:

_B_move:
	call Asse_Rotazione;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_B) = r3;

	rts;
	nop;
	nop;
_B_move.END:


_C_move:
	call Asse_Rotazione;
	
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir
	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_C) = r3;
	

	rts;
	nop;
	nop;
_C_move.END:



_V_move:
	call Asse_Rotazione;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_V) = r3;

	rts;
	nop;
	nop;
_V_move.END:

_W_move:
	call Asse_Rotazione;

	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = abs r2;
	r2 = LSHIFT r2 BY 3;	// numero impulsi
	r3 = r2 or r3;

	dm(Pulse_W) = r3;

	rts;
	nop;
	nop;
_W_move.END:


// --- divide ---------------------------------------------------------------
//
//	Q = N/D
//	F0 = N
//  F12 = D
//  F11 = 2.0
//  F0 valore uscita
//  F0,F7,F12,F11 usati

divide:
 	F11 = 2.0;
    F0 = RECIPS F12, F7 = F0;
	F12 = F0*F12;
	F7 = F0*F7, F0 = F11-F12;
	F12 = F0*F12;
	F7 = F0*F7, F0 = F11-F12;
	RTS(DB), F12 = F0 * F12;
	F7 = F0 * F7, F0 = F11-F12;
	F0 = F0*F7;
divide.END:


mfmod:
	f0 = f1;
	f12 = f2;
	call	divide;
	r3 = trunc f0;
	f0 = float r3;
	f0 = f0 * f2;
	f0 = f1 - f0;
	rts;
mfmod.end:


.GLOBAL cosine, sine;

#define half_PI 1.57079632679489661923
#define PIx2	6.283185307179586476925286766559
						

cosine:
	f1 = dm(_angle_rad);
	f2 = PIx2;
	call mfmod;

	f3 = 0.;
	comp(f0,f3);
	if lt f0 = -f0;
	dm(_angle_rad) = f0;
	f12 = half_PI;
	call divide;
	r4 = trunc f0;
   	dm(quadrante) = r4;
   	
   	r1 = 0;
	comp(r4,r1);		// quadrante =0?
	if ne jump l02;
	f0 = 1.;			// f=1;
	dm(effe) = f0;
	f0 = dm(_angle_rad);
	jump l05;
	
l02:
	r1 = 1;
	comp(r4,r1);		// quadrante =1?
	if ne jump l03;
	
	f0 = -1.;			// f=-1;
	dm(effe) = f0;
	f0 = dm(_angle_rad);
	f1 = PI;
	f0 = f1 - f0;		// angle_rad=M_PI-angle_rad;
	dm(_angle_rad) = f0;
	jump l05;
		
	
l03:	
	r1 = 2;
	comp(r4,r1);		// quadrante =2?
	if ne jump l04;

	f0 = -1.;			// f=-1;
	dm(effe) = f0;
	f0 = dm(_angle_rad);
	f1 = PI;
	f0 = f0 - f1;		// angle_rad=angle_rad-M_PI;
	dm(_angle_rad) = f0;
	jump l05;

l04:	
	//default: quadrante =3 o 4
	f0 = 1.;			// f=1;
	dm(effe) = f0;
	f0 = 2.;
	f1 = PI;
	f1 = f0 * f1;
	f0 = dm(_angle_rad);
	f0 = f1 - f0;		// angle_rad=2*M_PI-angle_rad;
	dm(_angle_rad) = f0;
	
l05:
	f0 = f0 * f0;			// double x2 = angle_rad*angle_rad;
	f2 = 0.000023233; 		// c5
	f1 = f0 * f2;			// c5*x2
	f2 = -0.0013853704264;	// c4
	f1 = f1 + f2;			// c4 + c5*x2
	f1 = f0 * f1;			// x2*(c4 + c5*x2)
	f2 = 0.0416635846769;	// c3
	f1 = f1 + f2;			// (c3 + x2*(c4 + c5*x2)
	f1 = f0 * f1;			// x2*(c3 + x2*(c4 + c5*x2)
	f2 = -0.4999999053455;	// c2
	f1 = f1 + f2;			// c2 + x2*(c3 + x2*(c4 + c5*x2)
	f1 = f0 * f1;			// x2*(c2 + x2*(c3 + x2*(c4 + c5*x2))
	f2 = 0.999999953464;	// c1
	f1 = f1 + f2;			// c1 + x2*(c2 + x2*(c3 + x2*(c4 + c5*x2))
	f2 = dm(effe);
	f0 = f1 * f2;			// f*(c1 + x2*(c2 + x2*(c3 + x2*(c4 + c5*x2)));
	rts;	
	nop;
	nop;
cosine.end:

//inline double Sin(double angle_rad,TrigonometricAccuracy accurancy){
//	return Cos(M_PI/2 - angle_rad,accurancy);
//}						


sine:
	f1 = dm(_angle_rad);
	f2 = half_PI;
	f2 = f2 - F1;
	dm(_angle_rad) = f2;
	call cosine;
	rts;
	nop;
	nop;
sine.end:

.ENDSEG;


//--------------------------------------------------
// on_fresa
// in icf dato 8 bit del valore di velocità fresa.
// Questo valore deve essere shiftato di 4 bit verso sinistra.
// e aggiunto alla parola 0x4000.

.SEGMENT/PM  pm_sdram;


// --- per assi lineari --------------------------------------------------

Asse_Lineare:
	r5 = dm(v_Cpos, i2);	// agg posizione asse X
	r5 = r5 + r1;
	dm(v_Cpos, i2) = r5;
	
	f0 = float r5;			// gestione blocco timer
	f2 = dm(v_inv_Nl, i2);
	f2 = f0 * f2;
	r2 = trunc f2;			// Tronca a intero
	
	r5 = dm(v_X_pt, i2);	// numero impulsi già effettuati
	r2 = r2 - r5;			// numero di impulsi da effettuare
	r5 = r5 + r2;			// agg. numero impulsi effettuati
	dm(v_X_pt, i2) = r5;
		
	rts;
	nop;
	nop;
Asse_Lineare.END:


// --- per assi di rotazione --------------------------------------------------


Asse_Rotazione:
	R8 = DM(v_X_pt, i2);	// aggiorna variabile temporanea di posizione asse
	R9 = DM(v_Cpos, i2);	// aggiorna posizione asse
	R5 = R9 + R1;
	R0 = DM(v_Ngiri, i2);
	R3 = 1;
	
	R2 = DM(v_livelli_giro, i2);
	comp(R5,R2);
	if gt jump incrementa;
	R2 = -R2;
	comp(R5,R2);
	if ge jump fine;
	
//Decrementa

	//Aggiorna Ngiri
	R0 = R0 - R3;
	DM(v_Ngiri, i2) = R0;
	
	//Aggiorna Cpos
	R2 = DM(v_livelli_giro, i2);
	R5 = R5 + R2;
	
	//Aggiorna Epos
	R2 = DM(v_Epos, i2);
	R11 = DM(v_impulsi_giro_encoder, i2);
	R2 = r2 + R11;
	DM(v_Epos, i2) = R2;
	
	//Aggiorna Xpt
	R11 = DM(v_impulsi_giro_asse, i2);
	R8 = R8 + R11;

	jump fine;
	
incrementa:
	
	//Aggiorna Ngiri
	R0 = R0 + R3;
	DM(v_Ngiri, i2) = R0;
	
	//Aggiorna Cpos
	R2 = DM(v_livelli_giro, i2);
	R5 = R5 - R2;
	
	//Aggiorna Epos
	R2 = DM(v_Epos, i2);
	R11 = DM(v_impulsi_giro_encoder, i2);
	R2 = r2 - R11;
	DM(v_Epos, i2) = R2;
	
	//Aggiorna Xpt
	R11 = DM(v_impulsi_giro_asse, i2);
	R8 = R8 - R11;
	
fine:
	//Salva Cpos
	DM(v_Cpos, i2) = R5;
	
	F5 = float R5;
	F2 = DM(v_inv_Nl, i2);
	F5 = F5 * F2;	//Cpos convertito a impulsi
	r2 = trunc F5;	//Tronca a intero
	
	r2 = r2 - r8;	// numero di impulsi da effettuare
	r8 = r8 + r2;
	dm(v_X_pt, i2) = r8;
	
	rts;
	nop;
	nop;
Asse_Rotazione.end:

.ENDSEG;


// eof

