//-------------------------------------------
//-			C14/FUNZIONE di GOHOME			-
//-------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"


.GLOBAL _GoHome_int, _Avv_Sens, _Ricerca_Sens, _Zero_Encoder,_Ricerca_Zero_Encoder;


// --- interrupt di GOHOME ------------------------------------------------


.SEGMENT/PM  seg_pmco;

_GoHome_int:
	i2 = _Vx;
	LCNTR=HMA, DO gh UNTIL LCE;

	r4 = dm(v_Iflag, i2);
	btst r4 by move_in;			// asse in movimento?
	if sz jump gh;				//se no passa al successivo
	
//Asse in movimento

	call GH_00;		// s
	
	nop;
	nop;
	nop;
	
gh:	modify (i2, AVL);
	jump _exit_int;				// esce da interrupt
	nop;
	nop;

GH_00:
	f1 = dm(v_Vc, i2);			// trasformo la vel. corrente in spazio
	f2 = dm(v_Ift, i2);			// fxi / dtp_timer
	f1 = f1 * f2;
	r1 = fix f1;

	r2 = dm(v_Sr, i2);			// aggiorno lo spazio rimanente
	r2 = r2 - r1;
	dm(v_Sr, i2) = r2;

	f8 = dm(v_Cfq, i2);
	r8 = fix f8;
	r1 = r1 * r8 (SSI);

	btst r4 by move_dir;		// quale dir di movimento?
	if not sz r1 = -r1;

	m12 = 0;
	i12 = dm(v_Fmove, i2);		// call XYZ move
	call(m12,i12);
	nop;
	nop;

	r4 = DM(_arresta_movimento);
	r4 = pass r4;
	if eq jump GH_07;
	
// ARRESTO di EMERGENZA ==> DECELERAZIONE
	f1 = dm(v_Vc, i2);			// decelerazione x arresto
	f2 = dm(_acc_arresto);
	f1 = f1 - f2;
	dm(v_Vc, i2) = f1;
	f3 = dm(_vin);
	comp(f1, f3);				// Va < 0?
	if gt jump GH_06;
	
	r4 = 0;						// asse fermo
	dm(v_Iflag, i2) = r4;
	jump GH_06;

GH_07:
	m12 = 0;
	i12 = dm(v_Fadd,i2);		// jump alla funzione attiva
	jump(m12,i12);


// --- Avvicinamento al sensore -------------------------------

_Avv_Sens:
	r2 = dm(v_Sr, i2);
	r2 = pass r2;
	if le jump Avv_01;

	f1 = dm(v_Vc, i2);			// calcolo Sd Spazio di decelerazione
    f1 = f1 * f1;				// Va^2
	f2 = dm(v_jmDec, i2);		// 1/(2*acc_media)
	f1 = f1 * f2;				// Sd = Va^2/(2*acc_media)
	f2 = dm(v_Fxi, i2);			// converto Sd da mm a livelli
	f1 = f1 * f2;
	r1 = fix f1;
	r2 = dm(v_Sr, i2);
	comp(r2, r1);				// Spazio rimanente > Sd?
	if gt jump Avv_02;			// a accelerare

	// decelerazione
	f1 = dm(v_Vc, i2);
	f2 = dm(v_jDec, i2);		//jDec è espressa in (mm/s)/ciclo
	f1 = f1 - f2;				// Va - acc_media
	dm(v_Vc, i2) = f1;
	f3 = 5.0;
	comp(f1, f3);				// Va < 5?
	if gt jump GH_06;

Avv_01:
	r0 = _Ricerca_Sens;			// attiva la ricerca del sensore
	dm(v_Fadd, i2) = r0;
	f0 = dm(_vlh);
	dm(v_Ve, i2) = f0;
	jump GH_06;

	// accelerazione
Avv_02:
	f1 = dm(v_Vc, i2);
	f2 = dm(v_jAcc, i2);
	f1 = f1 + f2;				// Va + acc_media
	f2 = dm(v_Ve, i2);
	comp (f1, f2);
	if gt f1 = f2;
	dm(v_Vc, i2) = f1;
	jump GH_06;

_Avv_Sens.end:

// --- Ricerca sensore ----------------------------------------

_Ricerca_Sens:
	r4 = dm(v_Iflag, i2);
   	btst r4 by move_alt;		// asse in fermata?
	if not sz jump GH_05;		// s, a decelerare

	i3 = dm(v_Sinp, i2);
	r5 = dm(0, i3);				// read porta sensori
	r0 = dm(v_Smsk, i2);		// sensore attivo?

	r1 = dm(v_Fm, i2);			
	btst r1 by fm_inv_sensore;	// inversione livello logico del sensore?
	if not sz jump GH_01;		// s

	r5 = r5 and r0;				// asse lineare
	if eq jump GH_02;			// sensore attivo
	jump GH_03;

GH_01:
	r5 = r5 and r0;				// asse di rotazione
	if eq jump GH_03;			// sensore non attivo

GH_02:
	//Sensore attivo! Inizia a decelerare!
	r4 = bset r4 by move_alt;
	jump GH_05;

	//Sensore non attivo, continua accelerazione
GH_03:
	f1 = dm(v_Vc, i2);
	f2 = dm(v_jAcc, i2);
	f1 = f1 + f2;				// Va + acc_media
	f2 = dm(v_Ve, i2);
	comp(f1, f2);
	if gt f1 = f2;
	dm(v_Vc, i2) = f1;
	jump GH_06;

	// decelerazione x arresto
GH_05:
	f1 = dm(v_Vc, i2);
	f2 = dm(v_jDec, i2);
	f1 = f1 - f2;				// Va - acc_media
	dm(v_Vc, i2) = f1;

	f3 = dm(_vin);
	comp(f1, f3);				// Va < vin?
	if gt jump GH_06;

	r4 = bclr r4 by move_dir;	// cambia la direzione di movimento
	dm(v_Iflag, i2) = r4;

	r0 = Uscita_Sens;			// attiva l'uscita dal sensore
	dm(v_Fadd, i2) = r0;
	f1 = dm(v_Aux, i2);			// carica la velocita di ricerca zero encoder
	dm(v_Vc, i2) = f1;
	jump GH_06;					// esce

Uscita_Sens:
	i3 = dm(v_Sinp, i2);
	r5 = dm(0, i3);				// read porta sensori
	r0 = dm(v_Smsk, i2);		// sensore X attivo?

	r1 = dm(v_Fm, i2);			// inversione livello logico del sensore?
	btst r1 by fm_inv_sensore;
	if not sz jump xusc01;		// s

	r5 = r5 and r0;				// asse lineare
	if eq jump GH_06;			// sensore attivo
	jump xusc02;

xusc01:
	r5 = r5 and r0;				// asse di rotazione
	if ne jump GH_06;			// sensore attivo

xusc02:
	//USCITA DA SENSORE COMPLETATA
	
	r0 = dm(v_Cpos, i2);		// salva l'errore posizione: valore contatore Cpos al sensore induttivo
	dm(v_Err, i2) = r0;

	r0 = dm(v_Pe, i2);			// è richiesto l'azzeramento su encoder?
	btst r0 by 1;
	if sz jump xusc03;			// n

	r0 = _Zero_Encoder;			// attiva azzeramento su encoder
	dm(v_Fadd, i2) = r0;
	f0 = dm(v_Aux, i2);			// carica la velocita di ricerca zero encoder
	dm(v_Vc, i2) = f0;
	
	r0 = 0;
	dm(v_Cpos, i2) = r0;		// azzera posizione corrente in modo da poter contare lo spazio
	dm(v_Ngiri, i2) = r0;		// percorso alla ricerca dello zero encoder
	dm(v_X_pt, i2) = r0;
	dm(v_Epos, i2) = r0;		// azzera posizione encoder
	dm(v_Ezpos, i2) = r0;		
	jump GH_06;					// esce

xusc03:
	r0 = dm(v_Sius, i2);		// è richiesto allontanamento?
	r0 = pass r0;
	if eq jump Arresta_Asse;			// n
	dm(v_Scnt, i2) = r0;

	r0 = All_Sens;				// attiva l'allontanamento dal sensore
	dm(v_Fadd, i2) = r0;
	jump GH_06;					// esce

// --- allontanamento dal sensore -----------------------------

All_Sens:
	r5 = dm(v_Scnt, i2);		// aggiorna cnt livelli in uscita
	r5 = r5 -1;
	dm(v_Scnt, i2) = r5;
	if gt jump GH_06;			// s, esce

Arresta_Asse:
	r0 = 0;
    dm(v_Iflag, i2) = r0;		// asse fermo

GH_06:
	rts;
	nop;
	nop;

	
// --- ricerca zero encoder




// --- Ricerca sensore ----------------------------------------

_Ricerca_Zero_Encoder:
	r4 = dm(v_Iflag, i2);
   	btst r4 by move_alt;		// asse in fermata?
	if not sz jump RZE_03;		// s, a decelerare

	i3 = dm(v_Eport, i2);
	r5 = dm(0, i3);				// read porta encoder
	r0 = dm(v_Emsk, i2);		// maschera encoder
 	r5 = r5 and r0;				// zero encoder trovato?
 	
 	r1 = dm(v_Pe, i2);
 	btst r1 by pe_inv_zero_enc;
 	if sz jump no_inversione1;
 	
 	//Deve invertire la logica
 	r5 = r5 xor r0;
 	
 no_inversione1:
 	r5 = pass r5;

 	if eq jump RZE_01;			
 	//No!
 	
 	//Zero encoder non ancora trovato, valuta il movimento effettuato finora
 	//quindi se superiore a 2 giri si ferma e va in allarme
 	r0 = dm(v_Cpos, i2);		// calcola distanza tra sensore e zero encoder
	r1 = dm(v_Ezpos, i2);
	r0 = r0 - r1;
	r0 = abs r0;
	//Calcola in numero di livelli giro motore (non asse)
	f1 = dm(v_Ni, i2);
	r1 = fix f1;
	r5 = dm(v_Nl, i2);
	r1 = r1*r5 (UUI);
	r5 = 2;
	r1 = r1*r5 (UUI);
	comp (r0,r1);
	if lt jump RZE_02;	//Accelerazione
	
	//Superati due giri motore, termino e vado in errore!
	r0 = msg_allarme_zero_encoder;
	dm(_Fault) = r0;
 	r0 = 0;
    dm(v_Iflag, i2) = r0;		// asse fermo
    jump GH_06;

RZE_01:
	// Zero encoder trovato!
	r4 = bset r4 by move_alt;
	dm(v_Iflag, i2) = r4;
	jump RZE_03;//Decelerazione

	// accelerazione
RZE_02:
	f1 = dm(v_Vc, i2);
	f2 = dm(v_jAcc, i2);
	f1 = f1 + f2;				// Va + acc_media
	f2 = dm(v_Ve, i2);
	comp(f1, f2);
	if gt f1 = f2;
	dm(v_Vc, i2) = f1;
	jump GH_06;

	// decelerazione x arresto
RZE_03:
	f1 = dm(v_Vc, i2);
	f2 = dm(v_jDec, i2);
	f1 = f1 - f2;				// Va - acc_media
	dm(v_Vc, i2) = f1;

	f3 = dm(_vin);
	comp(f1, f3);				// Va < vin?
	if gt jump GH_06;


//Terminato arresto asse! Zero encoder ancora attivo?
	i3 = dm(v_Eport, i2);
	r5 = dm(0, i3);				
	r0 = dm(v_Emsk, i2);	
 	r5 = r5 and r0;
	if eq jump zero_encoder_trovato;	
	
//Superato lo zero encoder, effettua la ricerca nella direzione opposta a velocità ridotta!
		
	r4 = bset r4 by move_dir;	// cambia la direzione di movimento
	dm(v_Iflag, i2) = r4;

	r0 = _Zero_Encoder;			// attiva l'uscita dal sensore
	dm(v_Fadd, i2) = r0;
	f1 = dm(v_Aux, i2);			// carica la velocita di ricerca zero encoder
	dm(v_Vc, i2) = f1;
	jump GH_06;					// esce


// --- azzeramento su 0 encoder -----------------------------

_Zero_Encoder:
	i3 = dm(v_Eport, i2);
	r5 = dm(0, i3);				// read porta encoder
	r0 = dm(v_Emsk, i2);		// maschera encoder
 	r5 = r5 and r0;
 	
 	r1 = dm(v_Pe, i2);
 	btst r1 by pe_inv_zero_enc;
 	if sz jump no_inversione;
 	
 	//Deve invertire la logica
 	r5 = r5 xor r0;
 	
 no_inversione:
 	r5 = pass r5;
 	if eq jump zero_encoder_trovato;
 		
 	//Zero encoder non ancora trovato, valuta il movimento effettuato finora
 	//quindi se superiore a 2 giri si ferma e va in allarme
 	r0 = dm(v_Cpos, i2);		// calcola distanza tra sensore e zero encoder
	r1 = dm(v_Ezpos, i2);
	r0 = r0 - r1;
	r0 = abs r0;
	//Calcola in numero di livelli giro motore (non asse)
	f1 = dm(v_Ni, i2);
	r1 = fix f1;
	r5 = dm(v_Nl, i2);
	r1 = r1*r5 (UUI);
	r5 = 2;
	r1 = r1*r5 (UUI);
	comp (r0,r1);
	if lt jump GH_06;
	//Superati due giri motore, termino e vado in errore!
	r0 = msg_allarme_zero_encoder;
	dm(_Fault) = r0;
 	r0 = 0;
    dm(v_Iflag, i2) = r0;		// asse fermo
    jump GH_06;
 	
zero_encoder_trovato:	
 	r0 = dm(v_Cpos, i2);		// calcola distanza tra sensore e zero encoder
	r1 = dm(v_Ezpos, i2);
	r0 = r0 - r1;
	dm(v_Ezpos, i2) = r0;
    jump Arresta_Asse;

_Zero_Encoder.end:
_Ricerca_Zero_Encoder.end:
_Ricerca_Sens.end:
_GoHome_int.END:

.ENDSEG;

