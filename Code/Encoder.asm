//---------------------------------------------------
// AGGIORNAMENTO POSIZIONE ENCODER
//---------------------------------------------------

.GLOBAL  Agg_Pos_Encoder;

//---------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"

//---------------------------------------------------
.segment/dm seg_dmda1;

.var	_lettura_corrente_cage;
.var	_lettura_precedente_cage;
.var	_pos_corrente_cage = 0;
.var	_dir_encoder_cage = 1;
.var	_conversione_in_mm_cage = 0.001;
.var	_pos_corrente_mm_cage;

.GLOBAL _pos_corrente_mm_cage, _pos_corrente_cage,_conversione_in_mm_cage;

.endseg;

//---------------------------------------------------

.SEGMENT/PM  seg_pmco;

Agg_Pos_Encoder:
	i2 = _Vx;
	r3 = dm(_EN_XY_port);		
	dm(v_Einp, i2) = r3;	//X
	i2 = _Vx + AVL;
	r3 = LSHIFT r3 BY -9;
	dm(v_Einp, i2) = r3;	//Y
	i2 = _Vx + AVL*2;
	r3 = dm(_EN_ZK_port);		
	dm(v_Einp, i2) = r3;	//Z
	i2 = _Vx + AVL*3;
	r3 = LSHIFT r3 BY -9;
	dm(v_Einp, i2) = r3;	//A
	i2 = _Vx + AVL*4;
	r3 = dm(_EN_HL_port);		
	dm(v_Einp, i2) = r3;	//B

	// salva lettura encoder tastatore
	r3 = LSHIFT r3 BY -9;
	dm(_lettura_corrente_cage) = r3;	//C
	
	r8 = 256;
	r9 = 128;
	r2 = 255;
	
	r1 = 1;
	//Indice asse corrente
	r3 = 1;
	
	i2 = _Vx;
	LCNTR=5, DO cp UNTIL LCE; 

	r11 = dm(v_Pa, i2);		// verifica presenza asse
	r11 = pass r11;
	if eq jump next_axis;
	
	r11 = dm(v_Pe, i2);		// verifica presenza encoder
	btst r11 by 0;
	if sz jump next_axis;

	r11 = dm(v_Einp, i2);		
	r6 = r11 and r2;			// filtro primi 8 bit
	r7 = dm(v_De, i2);
	r6 = r7 * r6 (SSI);

	r7 = dm(v_Elp, i2);
	
	dm(v_Elp, i2) = r6;
	r6 = r6 - r7;
	
	r7 = r6 - r9;
	if gt r6 = r6 - r8; 	// se r6 > 128
	r7 = r6 + r9;
	if lt r6 = r6 + r8; 	// se r6 < -128
	
	r7 = dm(v_Epos, i2);	// agg. pos encoder
	r7 = r7 + r6;
	dm(v_Epos, i2) = r7;	
	f7 = float r7;

	r6 = dm(v_Cpos, i2);	// normalizza pos. asse all'encoder
	f6 = float r6;
	f10 = dm(v_Rem, i2);
	f10 = f10 * f6;	
	
	r6  = dm(v_DiffGB, i2);	// diff. filtro GB in impulsi
	f6 = float r6;
	f0 = 0.002;				// trasformo in mm
	f6 = f6 * f0;
	f6 = abs f6;
	
	f10 = f7 - f10;			// differenza tra encoder e asse
	f10 = abs f10;			// in valore assoluto
	
	r0 = dm(_encoders_status);
	
	f7 = dm(v_Ei, i2);		// errore inseguimento in mm
	f7 = f7 + f6;			// sommo diff GB
	f6 = dm(v_Fei, i2);		// converte errore in impulsi encoder
	f7 = f7 * f6;
	f7 = f7 - f10;
	if gt jump no_enc_alarm;
	
	//else... allarme encoder per l'asse corrente
	
	//Setto il bit di allarme corrispondente all'indice asse corrente
	r0 = r0 or r3;
	dm(_encoders_status) = r0;
	jump next_axis;
	
no_enc_alarm:
	//Resetto il bit di allarme corrispondente all'indice asse corrente
	r7 = not r3;
	r0 = r0 and r7;
	dm(_encoders_status) = r0;
	
next_axis:
	//Shift maschera bit di allarme corrente
	r3 = lshift r3 by 1;			

	//Avanza indice asse, continua ciclo
cp:	modify (i2, AVL);

	// encoder linear gage
	
.extern	_probe_flag;

	r0 = dm(_probe_flag);
	btst r0 by bit_probe_lineare;
	if sz jump cpexit;	
	
	r3 = dm(_lettura_corrente_cage);		
	r6 = r3 and r2;					// filtro primi 8 bit
	r7 = dm(_dir_encoder_cage);
	r6 = r7 * r6 (SSI);

	r7 = dm(_lettura_precedente_cage);
	dm(_lettura_precedente_cage) = r6;
	r6 = r6 - r7;
	r7 = r6 - r9;
	if gt r6 = r6 - r8; 			// se r6 > 128
	r7 = r6 + r9;
	if lt r6 = r6 + r8; 			// se r6 < -128
	
	r7 = dm(_pos_corrente_cage);	// agg. pos encoder
	r7 = r7 + r6;
	dm(_pos_corrente_cage) = r7;	
	f7 = float r7;
	f6 = dm(_conversione_in_mm_cage);
	f6 = f7 * f6;
	dm(_pos_corrente_mm_cage) = f6;
	
	
//------------- INIZIO AGGIORNAMENTO FIFO LETTURA CALIBRO -----------

	//aggiorna fifo lettura cage
	r0 = dm(_cage_fifo_in);
	r1 = dm(_cage_fifo_out);
	
	//Sono uguali? ==> la fifo è vuota
	comp(r0,r1);
	if eq jump fifo_update_end;
	
	//Uno dei due è nullo? ==> Condizione anomala, probabilmente valore spurio dovuto a interrupt durante azzeramento di entrambi i valori
	r0 = pass r0;
	if eq jump fifo_update_end;
	r1 = pass r1;
	if eq jump fifo_update_end;
	
	//delay attivo?
	f3 = dm(_cage_delay);
	f3 = pass f3;
	if eq jump fifo_update_end; //delay non attivo
	
	//Verifica se è un vettore di acquisizione calibro
	i2 = r1;
	r3 = dm(idx_flag_assi,i2);
	btst r3 BY gage_on;	// tastatura richiesta? Se no aggiorna direttamente la fifo!
	if sz jump aggiorna_fifo;
	
	//Converte delay da millisecondi a num cicli 20us
	f2 = msecf;
	f3 = f2 * f3;
	r3 = trunc f3;
	
	//lettura valida?
	r2 = dm(idx_auxint,i2);
	//se auxint == 0 ==> problema di qualche tipo, dovrebbe contenere il timestamp di esecuzione
	r2 = pass r2;
	if eq jump aggiorna_fifo;
	
	r2 = r2+r3;
	r3 = dm(_time_counter);
	
	comp(r3,r2);
	if lt jump fifo_update_end;
	
	//Da aggiornare!
	f3 = dm(_pos_corrente_mm_cage);
	dm(idx_aid, i2) = f3;
	
	r3 = 0;
	dm(idx_auxint,i2) = r3;
	
aggiorna_fifo:
	r1 = i2;		
	r2 = sizeofvect;
	r1 = r1 + r2;
	r2 = dm(_vect_start_addr);
	r3 = sizeofvect * nro_max_vettori;
	r3 = r2 + r3;				
	comp(r1, r3);
	if ge r1 = r2;
	dm(_cage_fifo_out) = r1;	
	
fifo_update_end:

//-------------FINE AGGIORNAMENTO FIFO LETTURA CALIBRO -----------

	f7 = dm(_cage_pos_allarme);
	comp(f6,f7);
	if le jump cpexit;
	
	r0 = _exit_int;				// blocca l'interrupt di timer
	dm(_IntFA) = r0;
	
	r0 = msg_allarme_cage;
	dm(_Fault) = r0;
	r0 = rq_emergenza;
	dm(_request) = r0;

cpexit:
	rts;
	nop;
	nop;
	nop;
Agg_Pos_Encoder.END:


.ENDSEG;  // End of segment seg_pmco.


