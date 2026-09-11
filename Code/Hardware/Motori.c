//-------------------------------------------
//-											-
//-				MC_motori.c					-
//-											-
//-------------------------------------------

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Bolina.h"

#include "Define.h"
#include "Prototype.h"
#include "Structure.h"
#include "Extern.h"

// inizializzazione indirizzi routines scrittura verso motori.
segment("pm_sdram") void Motori_init(void){
	cst_timer = cst_brush;
}

/*********************** CONFIGURAZIONE LIVELLI MOTORE ****************************/

/*Determinazione della risoluzione in livelli:

VINCOLO 1)

	- La velocità minima non nulla si ottiene producendo un livello a interrupt timer ==> 20um o 50K livelli a secondo
	- Si vuole ottenere una velocità minima per il movimento di un singolo asse lineare pari a VELOCITA_MINIMA mm/s
	- Il numero di livelli per impulso deve essere un numero intero
	- il numero di livelli per mm deve essere un numero intero
	
	Dato un asse di riferimento con controllo settato a IMPULSI_GIRO impusi giro, un passo vite pari a PASSO_VITE, un riduttore
	meccanico con rapporto di riduzione RAPPORTO_RIDUZIONE, si ricava la risoluzione minima che rispetta il vincolo di velocità:
	
	VELOCITA_MINIMA_MOTORE [giri/s] = VELOCITA_MINIMA * RAPPORTO_RIDUZIONE/PASSO_VITE
	
	VELOCITA_MINIMA_IMPULSI [impulsi/s] = VELOCITA_MINIMA_MOTORE * IMPULSI_GIRO
	
	si definisce RISOLUZIONE_IMPULSO = num_livelli/num_impulsi il numero di livelli da eseguire per produrre un impulso
	
	VELOCITA_MINIMA_IMPULSI = VELOCITA_MINIMA_LIVELLI/RISOLUZIONE_IMPULSO
	
	VELOCITA_MINIMA_LIVELLI = 1 livello/interrupt = 50000 livelli/s
	
	
	 ==>   	VELOCITA_MINIMA_IMPULSI = VELOCITA_MINIMA_MOTORE * IMPULSI_GIRO = VELOCITA_MINIMA_LIVELLI/RISOLUZIONE_IMPULSO
	 
	 ==> 	RISOLUZIONE_IMPULSO = VELOCITA_MINIMA_LIVELLI/(VELOCITA_MINIMA_MOTORE * IMPULSI_GIRO)
	 
	 ==>	RISOLUZIONE_IMPULSO = 50000 / (VELOCITA_MINIMA_MOTORE * IMPULSI_GIRO)
	 
	 ==>	RISOLUZIONE_IMPULSO = 50000 / ((VELOCITA_MINIMA * RAPPORTO_RIDUZIONE / PASSO_VITE) * IMPULSI_GIRO)
	 
	 Applicando il vincolo di interezza sulla RISOLUZIONE_IMPULSO e definendo CEIL(a) = Operatore Ceilig(a) = Intero superiore di a:
	 
	 ****************************************************************************************************************************************
	 *																																		*
(1)	 *		RISOLUZIONE_IMPULSO >= CEIL(50000 * PASSO_VITE / (VELOCITA_MINIMA * RAPPORTO_RIDUZIONE * IMPULSI_GIRO)) [livelli/impulso]		*
	 *																																		*
	 ****************************************************************************************************************************************
	 
	 
	 Si ottiene quindi la risoluzione RISOLUZIONE_GIRO [livelli/giro]:
	 
	 numero_giri = numero_impulsi / IMPULSI_GIRO = (numero_livelli/RISOLUZIONE_IMPULSO)/IMPULSI_GIRO
	 
	 ==> numero_livelli/numero_giri = RISOLUZIONE_GIRO = RISOLUZIONE_IMPULSO * IMPULSI_GIRO
	 
	 
	 ********************************************************************
	 *																	*
(2)	 *		RISOLUZIONE_GIRO = RISOLUZIONE_IMPULSO * IMPULSI_GIRO		*		Interezza sempre soddisfatta se IMPULSI_GIRO è intero
	 *																	*
	 ********************************************************************
	 
	 
	 Infine si ottiene la risoluzione RISOLUZIONE_MM [livelli/mm]:
	 
	 distanza_mm = numero_giri_motore * PASSO_VITE / RAPPORTO_RIDUZIONE
	 
	 ==>	distanza_mm = (numero_impulsi / IMPULSI_GIRO) * PASSO_VITE / RAPPORTO_RIDUZIONE
	 
	 ==> 	distanza_mm = ((numero_livelli / RISOLUZIONE_IMPULSO) / IMPULSI_GIRO) * PASSO_VITE / RAPPORTO_RIDUZIONE
	 
	 ==>	RISOLUZIONE_MM = numero_livelli/distanza_mm = IMPULSI_GIRO * RISOLUZIONE_IMPULSO * RAPPORTO_RIDUZIONE / PASSO_VITE 
	 
	 
	 ************************************************************************************************
	 *																								*
(3)	 *	RISOLUZIONE_MM = (IMPULSI_GIRO * RISOLUZIONE_IMPULSO * RAPPORTO_RIDUZIONE) / PASSO_VITE		*
	 *																								*
	 ************************************************************************************************
	 
	 
	 Condizione sufficiente per cui la RISOLUZIONE_MM sia intera è che RISOLUZIONE_IMPULSO sia divisibile per PASSO_VITE
	 
	 ==> RISOLUZIONE_IMPULSO = CEIL(CEIL(CEIL(50000 * PASSO_VITE / (VELOCITA_MINIMA * RAPPORTO_RIDUZIONE * IMPULSI_GIRO)) / PASSO_VITE) * PASSO_VITE)
	  
	 
	 
VINCOLO 2)

	- Per un asse di rotazione il numero di livelli da produrre per eseguire un giro completo dell'asse deve essere
	  intero al fine di evitare problemi di arrotondamento e perdita di posizione nell'esecuzione di giri multipli
	- Deve essere intero anche per assi di rotazione con riduttore avente rapporto di riduzione RAPPORTO_RIDUZIONE
	- Per un asse di rotazione si utilizza la convenzione di porre un PASSO_VITE = 360 in modo tale un giro dell'asse
	  corrisponda a 360 mm, interpretabili come gradi
	- Si vuole ottenere una velocità minima di 0.1mm/s a 100 mm dal centro di rotazione ==> VELOCITA_MINIMA [°/s] = 0.0572
	  
	  RISOLUZIONE_IMPULSO >= CEIL(50000 * 360 / (0.0572 * RAPPORTO_RIDUZIONE * IMPULSI_GIRO)) [livelli/impulso]
	  
	  RISOLUZIONE_GRADI [livelli/grado] = (IMPULSI_GIRO * RISOLUZIONE_IMPULSO * RAPPORTO_RIDUZIONE) / PASSO_VITE con PASSO_VITE=360
	  
	  ==> RISOLUZIONE_GRADI (IMPULSI_GIRO * RISOLUZIONE_IMPULSO * RAPPORTO_RIDUZIONE) / 360
	  
	  Condizione sufficiente per cui la RISOLUZIONE_GRADI sia intera è che RISOLUZIONE_IMPULSO sia divisibile per 360
	  
Considerati i vincoli 1 e 2:


	| RISOLUZIONE_IMPULSO >= CEIL(50000 * PASSO_VITE / (VELOCITA_MINIMA * RAPPORTO_RIDUZIONE * IMPULSI_GIRO)) [livelli/impulso]
	| RISOLUZIONE_IMPULSO >= CEIL(50000 * 360 / (0.0572 * RAPPORTO_RIDUZIONE * IMPULSI_GIRO))
	| RISOLUZIONE_IMPULSO divisibile per PASSO_VITE assi lineari
	| RISOLUZIONE_IMPULSO divisibile per 360
	
	==> | RISOLUZIONE_IMPULSO >= CEIL(50000 * PASSO_VITE / (VELOCITA_MINIMA * RAPPORTO_RIDUZIONE * IMPULSI_GIRO)) [livelli/impulso]
		| RISOLUZIONE_IMPULSO >= CEIL(50000 * 360 / (0.0572 * RAPPORTO_RIDUZIONE * IMPULSI_GIRO))
		| RISOLUZIONE_IMPULSO divisibile per FATTORE_PASSO_VITE = mcm(PASSO_VITE,360)


		
ESEMPIO: Si consideri un asse lineare come estremo di riferimento, avente:
	 	
	 	PASSO_VITE 			= 10mm
	 	VELOCITA_MINIMA 	= <0.1mm/s
	 	IMPULSI_GIRO		= 1600 (motore passo-passo)
	 	RAPPORTO_RIDUZIONE 	= 1
	 	
	 	e un asse di rotazione come estremo di riferimento, avente:
	 	
	 	PASSO_VITE 			= 360
	 	VELOCITA_MINIMA 	= <0.1mm/s
	 	IMPULSI_GIRO		= 1600 (motore passo-passo)
	 	RAPPORTO_RIDUZIONE 	= 50
	 	
	
	RISOLUZIONE_IMPULSO_ASSE_LINEARE >= CEIL(50000 * PASSO_VITE / (VELOCITA_MINIMA * RAPPORTO_RIDUZIONE * IMPULSI_GIRO))
									 >= CEIL(50000 * 10 / (0.1 * 1 * 1600)) = 3125
									 
	RISOLUZIONE_IMPULSO_ASSE_ROT	 >= CEIL(50000 * PASSO_VITE / (VELOCITA_MINIMA * RAPPORTO_RIDUZIONE * IMPULSI_GIRO))
									 >= CEIL(50000 * 360 / (0.0572 * 50 * 1600)) = 3934
	
	RISOLUZIONE_IMPULSO divisibile per FATTORE_PASSO_VITE = mcm(PASSO_VITE,360)
	
	PASSO_VITE che si vogliono supportare:
		2,5,10,16,360 ==> FATTORE_PASSO_VITE = mcm(2,5,10,16,360) = 720
	
	==================================================================================================================
	
	==> RISOLUZIONE_IMPULSO = CEIL(CEIL(3934 / FATTORE_PASSO_VITE) * FATTORE_PASSO_VITE) = 4320 [livelli/impulso]
		
	
	Limiti superiori: 
		massimo valore conteggiabile per una variabile intera senza segno = 4294967295 = MAX_LIVELLI
		massimo valore conteggiabile per una variabile intera con segno = 2147483647 = MAX_LIVELLI
	
	MAX_DISTANZA = (MAX_IMPULSI / IMPULSI_GIRO) * PASSO_VITE / RAPPORTO_RIDUZIONE
	
	==> MAX_IMPULSI = (MAX_DISTANZA * IMPULSI_GIRO * RAPPORTO_RIDUZIONE) / PASSO_VITE)
	
	MAX_IMPULSI = MAX_LIVELLI/RISOLUZIONE_IMPULSO
	
	==> MAX_LIVELLI/RISOLUZIONE_IMPULSO = (MAX_DISTANZA * IMPULSI_GIRO * RAPPORTO_RIDUZIONE) / PASSO_VITE
	
	==> posto RISOLUZIONE_IMPULSO = 4320, MAX_LIVELLI = 2147483647
	
	==> MAX_DISTANZA * MAX_IMPULSI_GIRO = MAX_LIVELLI * PASSO_VITE / (RISOLUZIONE_IMPULSO * RAPPORTO_RIDUZIONE)
								  		= 2147483647 * PASSO_VITE / 4320
								  		= 497102 * PASSO_VITE
								  
		MAX_IMPULSI_GIRO = (497102*PASSO_VITE)/MAX_DISTANZA
*/


//Definizione configurazione
#define RISOLUZIONE_IMPULSO 720
#define MOLTIPLICATORE_CONTEGGIO_ENCODER 4

segment("pm_sdram") void Azzera_parametri_motori(void) {
	int ax;
	Load_Parametri_Motori();
	for (ax = 0; ax < HMA; ax++){
		//Toglie tutti gli assi
		Vx[ax].Pa = 0;
	}
		
	//Abilita solo XYZ per non dare errori visualizzazione quadro posizioni
	Vx[0].Pa=1;
	Vx[1].Pa=1;
	Vx[2].Pa=1;
}

segment("pm_sdram") void Aggiorna_parametri_motori(void) {

	int	ax, nf, i, err, nroasse;

	Load_Parametri_Motori();
		
	for (ax = 0; ax < HMA; ax++) {
	
		Vx[ax].Pa = cfg_ax[ax].Pa;			// presenza asse
		Vx[ax].Fm = cfg_ax[ax].Fm;			// flag motore
		Vx[ax].Ni =	cfg_ax[ax].Ni;			// numero impulsi
		Vx[ax].Pv = cfg_ax[ax].Pv;			// passo vite
		Vx[ax].Qr = cfg_ax[ax].Qr;			// rapporto riduzione
		Vx[ax].Dr =	cfg_ax[ax].Dr;			// direzione asse
		Vx[ax].Pe =	cfg_ax[ax].Pe;			// presenza encoder
		Vx[ax].De = cfg_ax[ax].De;			// direzione encoder
		Vx[ax].Ne =	cfg_ax[ax].Ne;			// impulsi encoder
		Vx[ax].Ei =	cfg_ax[ax].Ei;			// errore inseguimento
		Vx[ax].Li =	cfg_ax[ax].Li;			// limite inferiore
		Vx[ax].Ls =	cfg_ax[ax].Ls;			// limite superiore
		Vx[ax].mx_Vel = cfg_ax[ax].mx_Vel;	// velocità max
		Vx[ax].mx_Acc =	cfg_ax[ax].mx_Acc;	// accelerazione max
		Vx[ax].Ez =	cfg_ax[ax].Ez;			// errore azzeramento su encoder
		
		Vx2[ax].Vi = cfg_v.mx_Vel_int[ax];	// velocità di intersezione per l'asse
		
		if (!Vx[ax].Pa) continue;
		
		// numero livelli per impulso motore (risoluzione impulso)
		Vx[ax].Nl = RISOLUZIONE_IMPULSO;	
		//Conversione da livelli a impulsi
		Vx[ax].inv_Nl = 1.0 / RISOLUZIONE_IMPULSO;

		// fattori di conversione asse mm -> impulsi o angoli -> livelli
		// se X è la quantità da convertire:
		//	==> X/Pv è il numero giri dell'asse
		//	==> Qr*(X/Pv) è il numero giri del motore
		//	==> Ni*(Qr*X/Pv) è il numero di impulsi motore
		//	==> Nl*(Ni*Qr*X/Pv) è il numero di livelli per produrre X
		// 	==> Nl*(Ni*Qr/Pv) è il fattore di conversione!
		Vx[ax].Fxi = (float)(((long double)Vx[ax].Nl * Vx[ax].Ni * Vx[ax].Qr) / Vx[ax].Pv);
		
		Vx[ax].Fix = 1.0 / Vx[ax].Fxi;

		// Rapporto tra livelli e frequenza timer
		Vx[ax].Ift =  Vx[ax].Fxi / 50000.0;
		
		//Numero di livelli per un giro completo dell'asse (non del motore)== Fxi * Pv
		Vx[ax].livelli_giro = (int) (Vx[ax].Nl * (Vx[ax].Ni * Vx[ax].Qr));
		
		//Numero di impulsi encoder per giro completo dell'asse (non del motore)
		Vx[ax].impulsi_giro_encoder = (int) (Vx[ax].Ne * Vx[ax].Qr * MOLTIPLICATORE_CONTEGGIO_ENCODER);
		
		//Numero di impulsi per giro completo dell'asse (non del motore)
		Vx[ax].impulsi_giro_asse = (int) (Vx[ax].Ni * Vx[ax].Qr);
		
		//Conversione mm o gradi -> impulsi encoder
		Vx[ax].Fei = (float)((long double)(Vx[ax].Ne * MOLTIPLICATORE_CONTEGGIO_ENCODER * Vx[ax].Qr) / Vx[ax].Pv);
		//Conversione opposta, da impulsi encoder a mm o gradi
		Vx[ax].Fie = 1.0 / Vx[ax].Fei;
		
		//Conversione livelli in impulsi encoder:
		// sia X il numero di livelli,
		// ==> X/Nl è il numero di impulsi motore
		// ==> (X/Nl)/Ni è il numero di giri del motore
		// ==> Ne * MOLTIPLICATORE_CONTEGGIO_ENCODER * X/(Nl*Ni) è il numero di impulsi encoder
		// ==> Ne * MOLTIPLICATORE_CONTEGGIO_ENCODER / (Nl*Ni) è il fattore di conversione
		Vx[ax].Rem = (float)((long double)(Vx[ax].Ne * MOLTIPLICATORE_CONTEGGIO_ENCODER) / (Vx[ax].Nl*Vx[ax].Ni));

		//Accelerazione e decelerazione utilizzate in JOG
		Vx[ax].jAcc = Vx[ax].mx_Acc / 50000.0;	// accelerazione
		Vx[ax].jDec = Vx[ax].jAcc * 2.0;		// decelerazione
		Vx[ax].jmDec = 1 / (2*Vx[ax].mx_Acc);		// decelerazione media

		// limiti di movimento
		if ((Vx[ax].Li != 0.0) || (Vx[ax].Ls != 0.0)) {
			Vx[ax].lim = 1;
			Vx[ax].lim_inf_i = (int) (Vx[ax].Li * Vx[ax].Fxi);
			Vx[ax].lim_sup_i = (int) (Vx[ax].Ls * Vx[ax].Fxi);
		}
		else Vx[ax].lim = 0;
	}
	
	Motori_init();
	
	//Fattore conversione mm/s^2 ==> livelli/ciclo^2 su riferimento asse X
	Fxi_accelerazione_riferimento = Vx[Ax].Fxi/(50000.*50000.);
	//Fattore di conversione livelli/ciclo^2 ==> mm/s^2
	Fix_accelerazione_riferimento = 1/Fxi_accelerazione_riferimento;
	
	//Fattore conversione mm/s ==> livelli/ciclo su riferimento asse X
	Fxi_velocita_riferimento = Vx[Ax].Fxi/50000.;
	//Fattore di conversione livelli/ciclo ==> mm/s
	Fix_velocita_riferimento = 1/Fxi_velocita_riferimento;
	
	Fxi_spazio_riferimento = Vx[Ax].Fxi;
	//Fattore di conversione livelli/ciclo ==> mm/s
	Fix_spazio_riferimento = 1/Fxi_spazio_riferimento;
	

	vin = 0.1;				// vel. iniziale
	vlh = 50.0;				// vel. x gohome
	vlx = Vx[Ax].mx_Vel;
	vlz = Vx[Az].mx_Vel;
		
	request = rq_emergenza;	// cambia stato
	
	CheckEncoderOff();
}


// --------------------------------------------------------


segment("pm_sdram") void CheckParametriVelocita(void){
	int i;
	for(i=0;i<12;i++){
		//Il primo controllo serve per NAN
		if(cfg_v.mx_Vel_int[i]!=cfg_v.mx_Vel_int[i] || cfg_v.mx_Vel_int[i]<=0.1 || cfg_v.mx_Vel_int[i]>=1000) cfg_v.mx_Vel_int[i] = 5.;	//Default 5 mm/s, 5°/s
	}
	int size = sizeof(cfg_v.free1);
	memset(cfg_v.free1,0,size);
	size = sizeof(cfg_v.free2);
	memset(cfg_v.free2,0,size);
	
	if(cfg_v.mx_Acc_Curve!=cfg_v.mx_Acc_Curve || cfg_v.mx_Acc_Curve<1 || cfg_v.mx_Acc_Curve>10000) cfg_v.mx_Acc_Curve = 1000.;	//Default 1000 mm/s^2
	if(cfg_v.mx_Dev_Curve!=cfg_v.mx_Dev_Curve || cfg_v.mx_Dev_Curve<=0 || cfg_v.mx_Dev_Curve>45) cfg_v.mx_Dev_Curve = 5.;	//Default 5° di deviazione
}
	
// --------------------------------------------------------
	

segment("pm_sdram") void Load_Parametri_Motori(void) {
	
	CheckParametriVelocita();
	
	memset((char*)(&Vx), 0x00, HMA*sizeof(VETTORE_ASSE));	// clear vettori assi 
	memset((char*)(&Vx2), 0x00, HMA*sizeof(VETTORE_ASSE_SDRAM));	// clear vettori assi 
	
	Vx[Ax].Sa = 'X';		// suffisso asse (X,Y,Z,K,H,L)
	Vx[Ax].Cfq = 1.0;		// coeff. quadrante di lavoro
	Vx[Ax].Sinp = (char*)&INS_port;
	Vx[Ax].Smsk = SENS_X;
	Vx[Ax].Sius = 30;
	Vx[Ax].Fmove = (char*)&X_move;
	Vx[Ax].Eport = (char*)&EN_XY_port;
	Vx[Ax].Emsk = 0x0100;
	Vx2[Ax].Vi = 5.0;	//mm/s Velocità massima di intersezione
				
	Vx[Ay].Sa = 'Y';
	Vx[Ay].Cfq = -1.0;
	Vx[Ay].Sinp = (char*)&INS_port;
	Vx[Ay].Smsk = SENS_Y;
	Vx[Ay].Sius = 30;
	Vx[Ay].Fmove = (char*)&Y_move;
	Vx[Ay].Eport = (char*)&EN_XY_port;
	Vx[Ay].Emsk = 0x020000;
	Vx2[Ay].Vi = 5.0; 	//mm/s Velocità massima di intersezione
	
	Vx[Az].Sa = 'Z';
	Vx[Az].Cfq = 1.0;
	Vx[Az].Sinp = (char*)&INS_port;
	Vx[Az].Smsk = SENS_Z;
	Vx[Az].Sius = 30;
	Vx[Az].Fmove = (char*)&Z_move;
	Vx[Az].Eport = (char*)&EN_ZK_port;
	Vx[Az].Emsk = 0x0100;
	Vx2[Az].Vi = 5.0; 	//mm/s Velocità massima di intersezione			

	Vx[Aa].Sa = 'A';
	Vx[Aa].Cfq = 1.0;
	Vx[Aa].Sinp = (char*)&INS_port;
	Vx[Aa].Smsk = SENS_A;
	Vx[Aa].Fmove = (char*)&A_move;
	Vx[Aa].Eport = (char*)&EN_ZK_port;
	Vx[Aa].Emsk = 0x020000;
	Vx2[Aa].Vi = 5.0;	//°/s Velocità massima di intersezione
		
	Vx[Ab].Sa = 'B';
	Vx[Ab].Cfq = 1.0;
	Vx[Ab].Sinp = (char*)&INS_port;
	Vx[Ab].Smsk = SENS_B;
	Vx[Ab].Fmove = (char*)&B_move;
	Vx[Ab].Eport = (char*)&EN_HL_port;
	Vx[Ab].Emsk = 0x0100;
	Vx2[Ab].Vi = 5.0;	//°/s Velocità massima di intersezione
	
	Vx[Ac].Sa = 'C';	
	Vx[Ac].Cfq = 1.0;
	Vx[Ac].Sinp = (char*)&IAV_port;
	Vx[Ac].Smsk = SENS_C;
	Vx[Ac].Fmove = (char*)&C_move;
	Vx[Ac].Eport = (char*)&EN_HL_port;
	Vx[Ac].Emsk = 0x020000;
	Vx2[Ac].Vi = 5.0;	//°/s Velocità massima di intersezione
	
	Vx[Av].Sa = 'V';	
	Vx[Av].Cfq = 1.0;
	if(csl == CSL_F1TRM){
		Vx[Av].Sinp = (char*)&IAV_port;
		Vx[Av].Smsk = 0x04;
	}
	else{
		Vx[Av].Sinp = (char*)&IAX_port;		//Zero encoder
		Vx[Av].Smsk = SENS_V;
	}
	Vx[Av].Eport = (char*)&IAX_port;	//Zero encoder
	Vx[Av].Emsk = SENS_V;
	Vx[Av].Sius = 30;
	Vx[Av].Fmove = (char*)&V_move;
	Vx2[Av].Vi = 5.0;	//°/s Velocità massima di intersezione
	
	Vx[Aw].Sa = 'W';
	Vx[Aw].Cfq = 1.0;
	if(csl == CSL_F1TRM){
		Vx[Aw].Sinp = (char*)&INS_port;
		Vx[Aw].Smsk = 0x40;
	}
	else{
		Vx[Aw].Sinp = (char*)&IAV_port;
		Vx[Aw].Smsk = SENS_W;
	}
	Vx[Aw].Eport = (char*)&IAV_port;
	Vx[Aw].Emsk = SENS_W;
	Vx[Aw].Sius = 30;
	Vx[Aw].Fmove = (char*)&W_move;
	Vx2[Aw].Vi = 5.0;	//°/s Velocità massima di intersezione	
}

// --- eof

