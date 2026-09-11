/*

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"
.global _GB_filtra;

.SEGMENT/dm seg_dmda1;
.var save_MR0F;
.var save_MR1F;
.var save_MR2F;
.var save_MR0B;
.var save_MR1B;
.var save_MR2B;
.var quadrante;
.ENDSEG;

.SEGMENT/PM     seg_pmco;
.global _GB_filtra;

_GB_filtra:

	//Salva registri moltiplicazione
	r1 = MR0F;
	dm(save_MR0F)=r1;
	r1 = MR1F;
	dm(save_MR1F)=r1;
	r1 = MR2F;
	dm(save_MR2F)=r1;
	r1 = MR0B;
	dm(save_MR0B)=r1;
	r1 = MR1B;
	dm(save_MR1B)=r1;
	r1 = MR2B;
	dm(save_MR2B)=r1;

	
	BIT	clr MODE2 CAFRZ;
	
	// INIZIALIZZAZIONE REGISTRI (da non toccare mai direttamente durante i conti!!)
	
	R7=0x80000000; // Maschera per ricavare il segno e anche rappresentazione del numero -1
	R6=0xFFFFFFFF; // Rappresentazione del numero -2^-31
		
	L0=0;
	B0=0;
	M0=1;
	I0=_StatoFiltri;
	L1=0;
	B1=0;
	M1=1;
	I1=_StatoFiltri+1;
	M2=0;
	I2=_SwapData;
	M3=0;
	I3=_VariabileUno;
	L8=0;
	B8=0;
	M8=1;
	I8=_CostantiFiltri;
		
	// FINE INIZIALIZZAZIONE
				
	// Primo Filtro Asse X (secondo ordine)
	R15 = dm(I0,M0);
	R14 = dm(I0,M0);
	R1 = dm(_DeltaX);	// lettura di delta_u(t)
	R14= R14+R1,			  					R11 = pm(I8,M8);	
	R0 = ASHIFT R14 by R15,	  R1  = dm(I0,M0),  R5  = pm(I8,M8);
	MRF = 0,				  R2  = dm(I0,M0);
	MR1F= R0,				  dm(I1,M1) = R14,  R12 = pm(I8,M8);
		// Modulazione con l'ingresso
	MRF = MRF + R1*R7  (SSF), dm(I1,M1) =  R0,  R4  = pm(I8,M8);
	MRB = R11*R1       (SSF), dm(I1,M1) =  R1;
	MRB = MRB + R2*R12 (SSF), R13 = dm(I0,M0);
	MRF = MRF + R2*R4  (SSF);
	MRF = MRF + R5*R1  (SSF), R2  = dm(I0,M0),  R12 = pm(I8,M8);
	    // Modulazione con lo stato passato
	MRB = MRB - R2*R12 (SSF), R3  = dm(I0,M0),  R4  = pm(I8,M8);
	MRB = MRB - R13*R4 (SSF), R1  = dm(I0,M0),  R11 = pm(I8,M8);
	MRB = MRB - R1*R11 (SSF), dm(I1,M1) =  R3,  R5  = pm(I8,M8);
    MRB = MRB - R3*R5  (SSF), dm(I1,M1) =  R1,  R11 = pm(I8,M8);
    R9  = MR2B;
    R10 = MR1B, dm(I2,0)=R9;
    MRF = MRF - R2*R4  (SSF), R14  = dm(I2,0);
	MRF = MRF - R1*R5  (SSF), R9   = R9+R14, 	dm(I2,0)=R10;
	MRF = MRF - R1*R7  (SSF), R14  = dm(I2,0);
	MRF = MRF - R3*R6  (SSF), R10  = R10+R14;
	    // Costruzione dell'uscita del primo filtro
	R9  = R9+CI;
    R8  = MR0F;  
	R0  = MR1F;
	R8  = R8 + R10;
	R0  = R0 + CI;
	R0  = R0 + R9;
	MR0F= R8;			     
	MR1F= R0,				  R9  = dm(I3,M3),   R5  = pm(I8,M8);
	MRB = R9*R0 (SSF);
	IF ms R8 = NOT R8;  
	IF ms R0 = NOT R0;
	IF ms R8 = R8+1;
	IF ms R0 = R0 + CI;
	IF ms R0 = -R0;
	R8  = LSHIFT R8 BY -1;
	IF ms R8 = -R8; 
	
	// Secondo Filtro Asse X (secondo ordine)
	
		// Modulazione con l'ingresso
	MRF = MRF + R1*R7  (SSF), dm(I1,M1) =  R8,  R12 = pm(I8,M8);
	MRF = MRF + R3*R6  (SSF);
	MRB = R11*R1       (SSF), dm(I1,M1) =  R0,  R4  = pm(I8,M8);
	MRB = MRB + R2*R12 (SSF);
	MRB = MRB + R3*R5  (SSF);
	MRB = MRB + R13*R4 (SSF), R13 = dm(I0,M0);
	MRF = MRF + R2*R4  (SSF); 
	MRF = MRF + R5*R1  (SSF), R2  = dm(I0,M0),	R12 = pm(I8,M8);
	    // Modulazione con lo stato passato
	MRB = MRB - R2*R12 (SSF), R3  = dm(I0,M0),  R4  = pm(I8,M8);
	MRB = MRB - R13*R4 (SSF), R1  = dm(I0,M0),  R11 = pm(I8,M8);
	MRB = MRB - R1*R11 (SSF), dm(I1,M1) =  R3,  R5  = pm(I8,M8);
    MRB = MRB - R3*R5  (SSF), dm(I1,M1) =  R1,  R11 = pm(I8,M8);
    R9  = MR2B;
    R10 = MR1B, dm(I2,0)=R9;
    MRF = MRF - R2*R4  (SSF), R14  = dm(I2,0);
	MRF = MRF - R1*R5  (SSF), R9   = R9+R14, 	dm(I2,0)=R10;
	MRF = MRF - R1*R7  (SSF), R14  = dm(I2,0);
	MRF = MRF - R3*R6  (SSF), R10  = R10+R14;
	    // Costruzione dell'uscita del secondo filtro
	R9  = R9+CI;
    R8  = MR0F;  
	R0  = MR1F;
	R8  = R8 + R10;
	R0  = R0 + CI;
	R0  = R0 + R9;
	MR0F= R8;			     
	MR1F= R0,				  R9  = dm(I3,M3),  R5  = pm(I8,M8);
	MRB = R9*R0 (SSF);
	IF ms R8 = NOT R8;  
	IF ms R0 = NOT R0;
	IF ms R8 = R8+1;
	IF ms R0 = R0 + CI;
	IF ms R0 = -R0;
	R8  = LSHIFT R8 BY -1;
	IF ms R8 = -R8; 

	// Terzo Filtro Asse X (primo ordine)
		
		// Modulazione con l'ingresso	
	MRB = R3*R5        (SSF), dm(I1,M1) =  R8;
	MRB = MRB + R1*R11 (SSF), dm(I1,M1) =  R0,  R11 = pm(I8,M8);
	MRF = R1*R5        (SSF), R3  = dm(I0,M0),  R5  = pm(I8,M8);
		// Modulazione con lo stato passato
	MRB = MRB - R3*R5  (SSF), R1  = dm(I0,M0);
	MRB = MRB - R1*R11 (SSF);
	MRF = MRF - R1*R5  (SSF);
	R9  = MR2B;
    R10 = MR1B;
	R9  = R9 + R9;
    R10 = R10 + R10;
    R9  = R9+CI;
    R8  = MR0F;  
	R0  = MR1F;
	R8  = R8 + R10;
	R0  = R0 + CI;
	R0  = R0 + R9;
	MR0F= R8;			     
	MR1F= R0,				  R9  = dm(I3,M3);
	MRB = R9*R0 (SSF);
	IF ms R8 = NOT R8;  
	IF ms R0 = NOT R0;
	IF ms R8 = R8+1;
	IF ms R0 = R0 + CI;
	IF ms R0 = -R0;
	R8  = LSHIFT R8 BY -1;
	IF ms R8 = -R8; 
    
	//Elaborazione dell'uscita calcolata (Contenuta in R0)	
	R15 = -R15,				  dm(I1,M1) =  R8;
	F0 = FLOAT R0 BY R15,     dm(I1,M1) =  R0;
	R5 = FIX F0,			  R2 = dm(I0,M0);// pos precedente
	R3 = R5 - R2;			// differenza
	R14 = 0x5;
	R3 = CLIP R3 BY R14;
	R5 = R2+R3;
	R2 = R3;
	dm(I1,M1) = R5;// agg. pos precedente
	
	// in r2 c'è il n.ro di impulsi da dare alla cpld
	R3 = 0x03;				// abilitazione + dir
	R0 = dm(_Vx+v_Dr);		// direzione asse
	R1 = R0 * R2 (SSI);		// dir movimento
	R1 = pass R1,			  R14 = dm(I1,M1);
	if lt R3=R3-1;			// cambia dir

	R2 = abs R2,			  R15 = dm(I0,M0),  R11 = pm(I8,M8);	
	R2 = LSHIFT R2 BY 3;
	R3 = R2 or R3,			  R14 = dm(I0,M0);
	

	//Calcolo numero con segno di impulsi comandati
	r0 = dm(Pulse_X);
	r2 = LSHIFT r0 by -3 ;
	btst r0 by 0;
	if sz r2 = -r2;
	//Calcolo numero con segno di impulsi dopo il filtraggio
	r0 = r3;
	r1 = LSHIFT r0 by -3 ;
	btst r0 by 0;
	if sz r1=-r1;
	//Calcolo la differenza
	r1 = r2-r1;
	//Sommo la differenza alla variabile diffX
	i4 = _Vx;
	r2 = dm(v_DiffGB, i4);
	r2=r1+r2;
	dm(v_DiffGB, i4) = r2;
	
	//Imposto il numero di impulsi filtrati
	dm(Pulse_X) = r3;

	// Primo Filtro Asse Y (secondo ordine)
	
	R1  = dm(_DeltaY);	// lettura di delta_u(t)
	R14 = R1+R14;			  	
	R0  = ASHIFT R14 by R15,  R1  = dm(I0,M0),  R5  = pm(I8,M8);
	MRF = 0,				  R2  = dm(I0,M0);
	MR1F= R0,				  dm(I1,M1) = R14,  R12 = pm(I8,M8);
		// Modulazione con l'ingresso
	MRF = MRF + R1*R7  (SSF), dm(I1,M1) =  R0,  R4  = pm(I8,M8);
	MRB = R11*R1       (SSF), dm(I1,M1) =  R1;
	MRB = MRB + R2*R12 (SSF), R13 = dm(I0,M0);
	MRF = MRF + R2*R4  (SSF);
	MRF = MRF + R5*R1  (SSF), R2  = dm(I0,M0),  R12 = pm(I8,M8);
	    // Modulazione con lo stato passato
	MRB = MRB - R2*R12 (SSF), R3  = dm(I0,M0),  R4  = pm(I8,M8);
	MRB = MRB - R13*R4 (SSF), R1  = dm(I0,M0),  R11 = pm(I8,M8);
	MRB = MRB - R1*R11 (SSF), dm(I1,M1) =  R3,  R5  = pm(I8,M8);
    MRB = MRB - R3*R5  (SSF), dm(I1,M1) =  R1,  R11 = pm(I8,M8);
    R9  = MR2B;
    R10 = MR1B, dm(I2,0)=R9;
    MRF = MRF - R2*R4  (SSF), R14  = dm(I2,0);
	MRF = MRF - R1*R5  (SSF), R9   = R9+R14, 	dm(I2,0)=R10;
	MRF = MRF - R1*R7  (SSF), R14  = dm(I2,0);
	MRF = MRF - R3*R6  (SSF), R10  = R10+R14;
	    // Costruzione dell'uscita del primo filtro
	R9  = R9+CI;
    R8  = MR0F;  
	R0  = MR1F;
	R8  = R8 + R10;
	R0  = R0 + CI;
	R0  = R0 + R9;
	MR0F= R8;			     
	MR1F= R0,				  R9  = dm(I3,M3),   R5  = pm(I8,M8);
	MRB = R9*R0 (SSF);
	IF ms R8 = NOT R8;  
	IF ms R0 = NOT R0;
	IF ms R8 = R8+1;
	IF ms R0 = R0 + CI;
	IF ms R0 = -R0;
	R8  = LSHIFT R8 BY -1;
	IF ms R8 = -R8;

	// Secondo Filtro Asse Y (primo ordine)
		
		// Modulazione con l'ingresso	
	MRB = R3*R5        (SSF), dm(I1,M1) =  R8;
	MRB = MRB + R1*R11 (SSF), dm(I1,M1) =  R0,  R11 = pm(I8,M8);
	MRF = R1*R5        (SSF), R3  = dm(I0,M0),  R5  = pm(I8,M8);
		// Modulazione con lo stato passato
	MRB = MRB - R3*R5  (SSF), R1  = dm(I0,M0);
	MRB = MRB - R1*R11 (SSF);
	MRF = MRF - R1*R5  (SSF);
	R9  = MR2B;
    R10 = MR1B;
	R9  = R9 + R9;
    R10 = R10 + R10;
    R9  = R9+CI;
    R8  = MR0F;  
	R0  = MR1F;
	
	R8  = R8 + R10;
	R0  = R0 + CI;
	R0  = R0 + R9;
	MR0F= R8;			     
	MR1F= R0,				  R9  = dm(I3,M3);
	MRB = R9*R0 (SSF);
	IF ms R8 = NOT R8;  
	IF ms R0 = NOT R0;
	IF ms R8 = R8+1;
	IF ms R0 = R0 + CI;
	IF ms R0 = -R0;
	R8  = LSHIFT R8 BY -1;
	IF ms R8 = -R8; 
	
	//Elaborazione dell'uscita calcolata (Contenuta in R0)	
	R15 = -R15,				  dm(I1,M1) =  R8;
	F0 = FLOAT R0 BY R15,     dm(I1,M1) =  R0;
	R5 = FIX F0,			  R2 = dm(I0,M0);// pos precedente
	R3 = R5 - R2;			// differenza
	R14= 0x5;
	R3 = CLIP R3 BY R14;
	R5 = R2+R3;
	R2 = R3;
	dm(I1,M1) = R5;// agg. pos precedente	
	
	R3 = 0x03;				// abilitazione + dir
	R0 = dm(_Vx+AVL+v_Dr);		// direzione asse
	R1 = R0 * R2 (SSI);		// dir movimento
	R1 = pass R1;
	if lt R3=R3-1;			// cambia dir

	R2 = abs R2;	
	R2 = LSHIFT R2 BY 3;	// numero impulsi
	R3 = R2 or R3;
	
	//Calcolo numero con segno di impulsi comandati
	r0 = dm(Pulse_Y);
	r2 = LSHIFT r0 by -3 ;
	btst r0 by 0;
	if sz r2=-r2;
	//Calcolo numero con segno di impulsi dopo il filtraggio
	r0 = r3;
	r1 = LSHIFT r0 by -3 ;
	btst r0 by 0;
	if sz r1=-r1;
	//Calcolo la differenza
	r1 = r2-r1;
	//Sommo la differenza alla variabile diffX
	i4 = _Vx+AVL;
	r2 = dm(v_DiffGB, i4);
	r2=r1+r2;
	dm(v_DiffGB, i4) = r2;
	
	//Imposto il numero di impulsi filtrati
	dm(Pulse_Y) = r3;	

exit_filtro:	
	BIT	set MODE2 CAFRZ;
	
	//Ripristina registri moltiplicazione
	r1 = dm(save_MR2B);
	MR2B = r1;
	r1 = dm(save_MR1B);
	MR1B = r1;
	r1 = dm(save_MR0B);
	MR0B = r1;
	r1 = dm(save_MR2F);
	MR2F = r1;
	r1 = dm(save_MR1F);
	MR1F = r1;
	r1 = dm(save_MR0F);
	MR0F = r1;
		
	rts;
	nop;
	nop;
		
_GB_filtra.end:

		
.ENDSEG;

.SEGMENT/DM seg_dmda1;

//  LUXOTTICA  (400 - 450 - 60)
.var	_CostantiFiltri[32]={  0xe0460000, //NX1_1LSB 
                               0x80092593, //NX1_1MSB 
                               0x4b988400, //NX1_2LSB 
                               0x7ff70c12, //NX1_2MSB 
                               0x04b01a00, //DX1_2LSB 
                               0x7fe261e9, //DX1_2MSB 
                               0xb04bfc00, //DX1_1LSB 
                               0x801dccff, //DX1_1MSB 
                               0xda3f2400, //NX2_1LSB 
                               0x8004b1b3, //NX2_1MSB 
                               0x0fbd3800, //NX2_2LSB 
                               0x7ffb9ec7, //NX2_2MSB 
                               0x68d0ce00, //DX2_2LSB 
                               0x7ff62944, //DX2_2MSB 
                               0xccce6c00, //DX2_1LSB 
                               0x800a1fe0, //DX2_1MSB 
                               0x791bb880, //NX3_1LSB 
                               0x141ef0a9, //NX3_1MSB 
                               0xc58e8200, //DX3_1LSB 
                               0x976eb485, //DX3_1MSB 
                               0x876a8000, //NY1_1LSB 
                               0x800752c5, //NY1_1MSB 
                               0x19a85a00, //NY1_2LSB 
                               0x7ff945b1, //NY1_2MSB 
                               0x09b6f200, //DY1_2LSB 
                               0x7fcf3806, //DY1_2MSB 
                               0x910e5000, //DY1_1LSB 
                               0x8031943e, //DY1_1MSB 
                               0x04618980, //NY2_1LSB 
                               0x1f0a14c0, //NY2_1MSB 
                               0x92cf7800, //DY2_1LSB 
                               0x972ad192};//DY2_1MSB 


.global _CostantiFiltri;							

.ENDSEG;

.SEGMENT/DM seg_dmda1;


// LUXOTTICA  (400 - 450 - 60)

.var	_StatoFiltri[26]= { 11, //Fattore di Scaling X 
                            0, //UXppr
                            0, //UX_1MSB 
                            0, //UX_2MSB 
                            0, //SX1_2LSB 
                            0, //SX1_2MSB 
                            0, //SX1_1LSB 
                            0, //SX1_1MSB 
                            0, //SX2_2LSB 
                            0, //SX2_2MSB 
                            0, //SX2_1LSB 
                            0, //SX2_1MSB 
                            0, //SX3_1LSB 
                            0, //SX3_1MSB 
                            0, //Xppr; 
                            11, //Fattore di Scaling Y 
                            0, //UYppr; 
                            0, //UY_1MSB 
                            0, //UY_2MSB 
                            0, //SY1_2LSB 
                            0, //SY1_2MSB 
                            0, //SY1_1LSB 
                            0, //SY1_1MSB 
                            0, //SY2_1LSB 
                            0, //SY2_1MSB 
                            0};//Yppr;	 

                            
.var	_SwapData; 
.var	_DeltaX, _DeltaY;
.var	_VariabileUno=1;


.global _VariabileUno,_SwapData,_StatoFiltri,_DeltaX,_DeltaY;

.ENDSEG;

*/

.SEGMENT/DM seg_dmda1;
.var	_DeltaX, _DeltaY;
.global _DeltaX,_DeltaY;
.ENDSEG;

