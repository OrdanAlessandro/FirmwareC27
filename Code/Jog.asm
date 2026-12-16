//------------------------------------------------------------
//	FUNZIONI di JOG
//------------------------------------------------------------

.GLOBAL _Jog_control;
.GLOBAL _Jog_preset_start;
.GLOBAL _Jog_preset_end;

.EXTERN _X_move, _Y_move, _Z_move;


//------------------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"
#include "save_reg_i.h"

//------------------------------------------------------------
//	AVVIO MOVIMENTO MANUALE
//------------------------------------------------------------

.SEGMENT/PM  pm_sdram;

_Jog_control:
	leaf_entry;

	//Salva i registri R e I modificati
	save_reg;
	save_reg_i;
	
	i2 = dm(_V_addr);
	r0 = dm(_flag_move);
	r1 = dm(v_Iflag, i2);
	btst r1 by move_in;				// asse già in movimento?
	if not sz jump JC_10;			// s

	btst r0 by move_rq;				// rq movimento asse?
	if sz jump JC_exit;				// n

	r4 = dm(v_Cpos, i2);			// controllo quadrante
	f8 = dm(v_Cfq, i2);
	f8 = pass f8;
	if lt r4 = -r4;
	
	//Verifica se ci sono limiti ausiliari attivi
	r2 = dm(_lim_sup_jog);
	r3 = dm(_lim_inf_jog);
	r6 = dm(_lim_jog_flag); //Bit0 => limite inferore valido; Bit1 => limite superiore valido

	r1 =0;							// azzera Iflag
	btst r0 by move_rqdir;			// quale e' la direzione richiesta?
	if not sz jump JC_01;			// INDIETRO

	r5 = dm(v_lim, i2);				// vi sono limiti al movimento?
	r5 = pass r5;
	if eq jump JC_02;				// n

	r8 = dm(v_lim_sup_i, i2);		// distanza dal limite superiore
	r8 = r8 - r4;
	
    //Limite superiore aggiuntivo attivo?
    btst r6 by 1;
    if sz jump SET_LIM_SUP;
    //Limite aggiuntivo inferiore valido, lo verifica
	r5 = r2;
	r5 = r5 - r4;
	comp(r5,r8);
	//Se il limite aggiuntivo è più stretto, lo imposta
	if lt r8=r5;
	
SET_LIM_SUP:
	
	dm(v_Sr, i2) = r8;				// spazio rimanente
	r8 = pass r8;
	if eq jump JC_exit;				// se spazio rimanente nullo
	
	jump JC_02;

JC_01:
	r1 = bset r1 by move_dir;		// direzione di movimento indietro

	r5 = dm(v_lim, i2);				// vi sono limiti al movimento?
	r5 = pass r5;
	if eq jump JC_02;				// n

	r8 = dm(v_lim_inf_i, i2);		// distanza dal limite inferiore
	r8 = r4 - r8;
	
//Limite inferiore aggiuntivo attivo?
    btst r6 by 0;
    if sz jump SET_LIM_INF;
    
	//Verifica limiti movimento aggiuntivi
	r5 = r3;
	r5 = r4-r5;
	comp(r5,r8);
	//Se il limite aggiuntivo è più stretto, lo imposta
	if lt r8=r5;
	
SET_LIM_INF:
	
	dm(v_Sr, i2) = r8;				// spazio rimanente
	r8 = pass r8;
	if eq jump JC_exit;				// se spazio rimanente nullo

JC_02:
	f2 = dm(_vmm);					// gestione mov minimo
	f3 = 1.0;
	comp (f2, f3);
	if eq jump JC_03;				// se mov libero

	f3 = dm(v_Fxi, i2);
	f3 = f3 * f2;
	r3 = fix f3;
	
	r5 = dm(v_lim, i2);				// vi sono limiti al movimento?
	r5 = pass r5;
	if eq jump JC_02_01;			// n
	
   	//Se il movimento a step è maggiore dello spazio residuo, mantiene lo spazio residuo
	r4 = dm(v_Sr, i2);
	comp(r4,r3);
	if lt r3 = r4; 
	
JC_02_01:	
	
	dm(v_Sr, i2) = r3;				// spazio rimanente

JC_03:
	f4 = dm(_vin);					// velocità iniziale
	dm(v_Vc, i2)=f4;

	r1 = bset r1 by move_in;		// asse in movimento!
	dm(v_Iflag, i2) = r1;
	jump JC_exit;


// asse gia' in movimento ----------------


JC_10:
	btst r0 by move_rq;				// rq di movimento ancora attiva?
	if sz jump JC_12;				// n, richiedi l'arresto

	btst r0 by move_rqdir;			// direzione richiesta di movimento AVANTI?
	if sz jump JC_11;				// s

	// direzione richiesta INDIETRO
	btst r1 by move_dir;			// direzione corrente di movimento INDIETRO?
	if not sz jump JC_exit;			// s, ok
	jump JC_12;

JC_11:
	// direzione richiesta AVANTI
	btst r1 by move_dir;			// direzione corrente di movimento AVANTI?
	if sz jump JC_exit;				// s, ok

JC_12:
	r1 = bset r1 by move_alt;		// attiva richiesta di arresto
	dm(v_Iflag, i2) = r1;

JC_exit:

	//Ripristina registri modificati
	restore_reg_i;
	restore_reg;

	leaf_exit;
	nop;
	nop;
	nop;
_Jog_control.END:


//------------------------------------------------------------
//	CONTROLLO MOVIMENTO MANUALE
//------------------------------------------------------------

_Jog_int:
	i2 = dm(_V_addr);
	r4 = dm(v_Iflag, i2);
	btst r4 by move_in;				// asse in movimento?
	if sz jump _exit_int;			// n, esci
	
	f1 = dm(v_Vc, i2);				// trasformo la vel. corrente in spazio
	f2 = dm(v_Ift, i2);				// fxi / dtp_timer
	f1 = f1 * f2;
	r1 = fix f1;
	
	r2 = dm(v_Sr, i2);				// aggiorno lo spazio rimanente
	
	f8 = dm(_vmm);					// gestione mov minimo
	f3 = 1.0;
	comp (f8, f3);
	if eq jump Jint_022;
	//Movimento a step, se Sr != 0 ==> r1 = max(r1,1)

	r2 = pass r2;
	if eq jump Jog_fine_movimento;	//Se Sr==0 ==> termina il movimento			
	//Spazio rimantente non nullo
	
	r3=1;
	comp(r1,r3);
	if ge jump Jint_022;
	//Velocità nulla, setta velocità 1 per completare il movimento
	r1 = r3;
	
Jint_022:

	r2 = r2 - r1;
	dm(v_Sr, i2) = r2;

	f8 = dm(v_Cfq, i2);
	r8 = fix f8;
	r1 = r1 * r8 (SSI);

	btst r4 by move_dir;			// quale dir di movimento?
	if not sz r1 = -r1;

	M12 = 0;
	I12 = dm(v_Fmove, i2);			// call XYZ move
	call(M12,I12);

	r4 = dm(v_Iflag, i2);
	btst r4 by move_alt;			// richiesta di arresto attiva?
	if not sz jump Jog_Dec;			// s, a decelerare


	f1 = dm(v_Vc, i2);				// vel. attuale > vel. volantino?
	f2 = dm(_Jog_Vl);
	comp(f1, f2);
	if gt jump Jog_Dec;				// s, a decelerare

	f2 = dm(_vmm);					// gestione mov minimo
	f3 = 1.0;
	comp (f2, f3);
	if ne jump Jint_01;				// se mov non libero

	r5 = dm(v_lim, i2);				// vi sono limiti al movimento asse?
	r5 = pass r5;
	if eq jump Jint_02;				// n, accelera

Jint_01:
	f1 = dm(v_Vc, i2);				// calcolo Sd Spazio di decelerazione
	f1 = f1 * f1;					// Va^2
	f2 = dm(v_jmDec, i2);			// 1/(2*acc_media)
	f1 = f1 * f2;					// Sd = Va^2 * 1/(2*acc_media)
	f2 = dm(v_Fxi, i2);				// converto Sd mm > impulsi
	f1 = f1 * f2;
	r1 = fix f1;
	r2 = dm(v_Sr, i2);
	comp(r2, r1);					// Spazio rimanente > Sd?
	if lt jump Jog_Dec;				// a decelerare

Jint_02:
	f1 = dm(v_Vc, i2);				// accelerazione
	f2 = dm(v_jAcc, i2);
	f1 = f1 + f2;					// Va + (acc_media * dtp)
	dm(v_Vc, i2) = f1;
	jump _exit_int;

Jog_Dec:
	f1 = dm(v_Vc, i2);				// decelerazione
	f2 = dm(v_jDec, i2);
	f1 = f1 - f2;					// Va - (acc_media * dtp)
	dm(v_Vc, i2) = f1;

	f3 = 0.1;
	comp(f1, f3);					// Va < vin?
	if gt jump _exit_int;

Jog_fine_movimento:

	r4 = bclr r4 by move_in;		// asse fermo
	dm(v_Iflag, i2) = r4;			// salva flag
	r4 = dm(_flag_move);
	r4 = bclr r4 by move_rq;
	dm(_flag_move) = r4;
	jump _exit_int;

_Jog_int.END:


// --- preset per l'asse Z -----------------------


_Jog_preset_start:
	leaf_entry;
	
	//Salva i registri R e I modificati
	save_reg;
	save_reg_i;
	
	r0 = Jog_preset_int;			// indirizzo per l'interrupt di timer
	dm(_IntFA) = r0;

	i2 = _Vx + AVL*2;
	r0 = 0;							// init flags
	r0 = bset r0 by move_in;		// asse in movimento
	dm(v_Iflag, i2) = r0;

	//Ripristina registri modificati
	restore_reg_i;
	restore_reg;
	
	leaf_exit;
	nop;
	nop;
	nop;
_Jog_preset_start.END:



// --- interrupt di mappatura per gli assi XY -----------------------

.global _Map_int_x, _Map_int_y;


_Map_int_x:
	i2 = _Vx;
	r4 = dm(v_Iflag, i2);

	R5 = dm(_INS_port);				// read porta sensori
	btst R5 by SENSZDW;				// sensore preset disattivo?
	if sz jump Map_x;				// n

	r4 = bclr r4 by move_in;		// asse fermo
	dm(v_Iflag, i2) = r4;			// salva flag
	jump _exit_int;

Map_x:
	btst r4 by move_in;				// asse X in movimento?
	if sz jump _exit_int;			// n

	r1 = dm(v_Scnt, i2);
	CALL _X_move;					// muove l'asse

	jump _exit_int;
	nop;
	nop;
	nop;
_Map_int_x.END:


_Map_int_y:
	i2 = _Vx + AVL;
	r4 = dm(v_Iflag, i2);

	R5 = dm(_INS_port);				// read porta sensori
	btst R5 by SENSZDW;				// sensore preset disattivo?
	if sz jump Map_y;				// n

	r4 = bclr r4 by move_in;		// asse fermo
	dm(v_Iflag, i2) = r4;			// salva flag
	jump _exit_int;

Map_y:
	btst r4 by move_in;				// asse Y in movimento?
	if sz jump _exit_int;			// n

	r1 = dm(v_Scnt, i2);
	CALL _Y_move;					// muove l'asse

	jump _exit_int;
	nop;
	nop;
	nop;
_Map_int_y.END:


.ENDSEG;



.SEGMENT/PM  seg_pmco;

// --- interrupt di preset per l'asse Z -----------------------


Jog_preset_int:

	i2 = _Vx + AVL*2;
	r4 = dm(v_Iflag, i2);
	btst r4 by move_in;				// asse in movimento?
	if sz jump _exit_int;			// n, esce
	
	R5 = dm(_INS_port);				// read porta sensori
	btst R5 by SENSZDW;				// sensore preset attivo?
	if not sz jump Jog_01;			// n
	
	r4 = bset r4 by preset_ok;		// preset completato
	r4 = bclr r4 by move_in;		// asse fermo
	dm(v_Iflag, i2) = r4;			// salva flag
	jump _exit_int;

Jog_01:
	r1 = 60;
	CALL _Z_move;					// muove l'asse
	jump _exit_int;
	nop;
	nop;
	nop;
Jog_preset_int.END:


// --- interrupt di Allinea Lastre per gli assi XY -----------------------


.global _Lastra_int_x, _Lastra_int_y;


_Lastra_int_x:
	i2 = _Vx;
	r4 = dm(v_Iflag, i2);
	btst r4 by move_in;				// asse in movimento?
	if sz jump _exit_int;			// n, esci

	r5 = dm(_INS_port);				// read porta sensori
	btst r5 by SENSZDW;				// sensore preset attivo?
	if not sz jump Lastra_x;		// n

	r4 = bclr r4 by move_in;		// asse fermo
	dm(v_Iflag, i2) = r4;			// salva flag
	jump _exit_int;

Lastra_x:
	r1 = dm(v_Scnt, i2);
	CALL _X_move;					// muove l'asse

	jump _exit_int;
	nop;
	nop;
	nop;
_Lastra_int_x.END:


_Lastra_int_y:
	i2 = _Vx + AVL;
	r4 = dm(v_Iflag, i2);
	btst r4 by move_in;				// asse in movimento?
	if sz jump _exit_int;			// n, esci

	r5 = dm(_INS_port);				// read porta sensori
	btst r5 by SENSZDW;				// sensore preset attivo?
	if not sz jump Lastra_y;		// n

	r4 = bclr r4 by move_in;		// asse fermo
	dm(v_Iflag, i2) = r4;			// salva flag
	jump _exit_int;

Lastra_y:
	r1 = dm(v_Scnt, i2);
	CALL _Y_move;					// muove l'asse

	jump _exit_int;
	nop;
	nop;
	nop;
_Lastra_int_y.END:


.ENDSEG;
