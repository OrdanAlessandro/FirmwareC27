//-------------------------------------------------------------------
//	funzioni di RUN
//-------------------------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"

.EXTERN _X_move, _Y_move, _Z_move, _A_move, _B_move, _C_move, _V_move, _W_move, sine, cosine;


//-------------------------------------------------------------------

.SEGMENT/dm seg_dmda1;

.var	_runOpt,	// opzioni di esecuzione Run
		_Va,		// velocità attuale
		_Vr,		// velocità richiesta
		_Ve,		// velocità di esecuzione
		_Sp,		// spazio percorso
		_angle_rad;
		
.global	_runOpt, _Va, _Ve, _Vr, _Sp, _angle_rad;		

.ENDSEG;


.SEGMENT/dm seg_dmda1;

.var	_cage_fifo_in,
		_cage_fifo_out;

.global	_cage_fifo_in, _cage_fifo_out;

.ENDSEG;


//----------------------------------------------------------------------
// interrupt di RUN

.SEGMENT/PM  seg_pmco;

.global	_Run_int;

_Run_int:

	r4 = dm(_flag_run_int);			// in esecuzione?
	btst r4 BY 0;
	if sz jump _exit_int;			// n, esce

	i2 = _Vx;
	
	i3 = dm(_vect_addr);			// indirizzo del vettore
	r1 = i3;		
	r2 = dm(_vettore_inizio_arresto);
	
	comp(r1,r2);
	if ne jump normal_exe;

	//Inizia l'arresto sequenza: sta terminando la sequenza corrente e quella successiva non è ancora pronta!
	// inizia a fermarsi (o continua l'arresto). In questa modalità effettua solo decelerazione
	r1 = 1;
	dm(_flag_arresto_sequenza) = r1;
		
normal_exe:

	f1 = dm(_Va);// velocità corrente in mm/s rispetto Asse X
	f2 = 0.;
	comp(f1, f2);
	//Se la velocità è zero, lascia zero
	if eq jump convert_speed;
	//altrimenti la converte in intero e prende 1 come minimo valore
	f2 = dm(_Fxi_velocita_riferimento);	// converto in livelli/ciclo
	f1 = f1*f2;
	f2 = 1.;
	comp(f1, f2);
	if ge jump convert_speed;
	f1 = 1.;
convert_speed:
	r1 = fix f1;					// converto in intero
	
	r2 = dm(_Sp);					// aggiorno lo spazio percorso
	r2 = r1 + r2;
	r1 = dm(idx_len, i3);
	comp(r1, r2);
	if lt r2 = r1;
	dm(_Sp) = r2;
	f2 = float r2;

	r4 = dm(idx_flag_assi, i3);
	btst r4 BY int_circolare;		// interpolazione circolare?
	if sz jump interpolazione_lineare;			// n, vai a interpolazione lineare
	
// 	INTERPOLAZIONE CIRCOLARE --------------------------------

	//Calcola la lunghezza dell'arco percorsa: per archi XY, XZ la componente è cosx,
	//per archi YZ è cosy
	
	//Ricava il coseno direttore corretto
	if sz jump len_cosy;
	f3 = dm(idx_cosx, i3);
	jump calc_len;
len_cosy:
	f3 = dm(idx_cosy, i3);
	
calc_len:
	//Calcola la lunghezza dell'arco: lunghezza vettore * coseno direttore assegnato
	f2 = f3 * f2;
	
	f3 = dm(idx_invradius, i3);
	f0 = f2 * f3;					// angolo = Sp * invradius

	btst r4 BY int_oraria;			// se interpolazione circolare oraria
	if not sz f0 = -f0;				// - angolo

	f3 = dm(idx_angoloi, i3);
	f0 = f0 + f3;					// angolo = Sp * invradius + angolo iniziale
	f6 = f0;						// salva angolo

	dm(_angle_rad) = f0;
	CALL sine;
	f5 = f0;						// salva seno

	f0 = f6;						// ripristina angolo
	dm(_angle_rad) = f0;
	CALL cosine;

	f3 = dm(idx_raggio, i3);
	f6 = f5 * f3;					// raggio * sen(angolo)	in mm
	f7 = f0 * f3;					// raggio * cos(angolo)	in mm

	r4 = dm(idx_flag_assi, i3);
	btst r4 BY xmove_circolare;		// asse da muovere?
	if sz jump y_int_circolare;		// n, passa a Y

	//Asse X: è sempre  X = Cx + radius * cos(angolo) in tutti i piani
	i2 = _Vx;
	f3 = dm(idx_xid, i3);
	f1 = dm(v_Fxi, i2);
	f8 = f1*f7;						// converte in livelli
	f3 = f8 + f3;					// X = Cx + radius * cos(angolo)
	r1 = fix f3;

	r3 = dm(v_Cpos, i2);
	r1 = r1 - r3;					// n.ro livelli = pos reale - pos ideale
	if ne call _X_move;

y_int_circolare:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY ymove_circolare;		// asse da muovere?
	if sz jump z_int_circolare;		// n, passa a Z

	//Asse Y: è Y = Cy + radius * sen(angolo) su piano XY, Y = Cy + radius * cos(angolo) su piano YZ
	i2 = _Vx + AVL;
	f3 = dm(idx_yid, i3);
	f1 = dm(v_Fxi, i2);
	f8 = f1*f6;						// converte in livelli
	
	btst r4 BY zmove_circolare;
	if not sz f8 = f1*f7;

	f5 = f8 + f3;					// Y = Cy + radius * sen(angolo)
	r1 = fix f5;

	r3 = dm(v_Cpos, i2);
	r1 = r1 - r3;
	if ne call _Y_move;

z_int_circolare:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY zmove_circolare;				// asse da muovere?
	if sz jump altri_assi;			// n, fine

	//Asse Z: è sempre  Z = Cz + radius * sen(angolo) in tutti i piani
	i2 = _Vx + AVL*2;
	f3 = dm(idx_zid, i3);
	f1 = dm(v_Fxi, i2);
	f8 = f1*f6;						// converte in livelli
	f3 = f3 - f8;					// Z = Cz - radius * sen(angolo)
	r1 = fix f3;

	r3 = dm(v_Cpos, i2);
	r1 = r1 - r3;
	if ne call _Z_move;

altri_assi:
	//Riparte dall'analisi dell'asse X in interpolazione lineare

// 	INTERPOLAZIONE LINEARE --------------------------------

interpolazione_lineare:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY xmove;				// asse da muovere?
	if sz jump Run_Y_int;			// n, passa a Y

	f1 = dm(idx_cosx, i3);			// aggiorna posizione ideale
	f1 = f1 * f2;
	f3 = dm(idx_xid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;		// pos ideale in intero

	i2 = _Vx;						// indice vettore asse
	r3 = dm(v_Cpos, i2);
	r1 = r1 - r3;					// n.ro livelli = pos reale - pos ideale
	if ne call _X_move;	


// --- interrupt di Run per l'asse Y ---------------------------------------


Run_Y_int:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY ymove;				// asse Y da muovere?
	if sz jump Run_Z_int;			// n

	f1 = dm(idx_cosy, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_yid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;

	i2 = _Vx + AVL;
	r3 = dm(v_Cpos, i2);
	r1 = r1 - r3;		
	if ne call _Y_move;		

	
// --- interrupt di Run per l'asse Z ---------------------------------------


Run_Z_int:

	r4 = dm(idx_flag_assi, i3);
	btst r4 BY zmove;				// asse Z da muovere?
	if sz jump Run_A_int;			// n

	f1 = dm(idx_cosz, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_zid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;

	i2 = _Vx + AVL*2;
	r3 = dm(v_Cpos, i2);
	r1 = r1 - r3;					
	if ne call _Z_move;		
	
// --- interrupt di Run per l'asse K ---------------------------------------


Run_A_int:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY amove;				// asse A da muovere?
	if sz jump Run_B_int;			// n

	f1 = dm(idx_cosa, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_aid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;	
	
	i2 = _Vx + AVL*3;
	R6 = DM(idx_agiri, i3);
	R5 = DM(v_Ngiri, i2);
	R5 = R6 - R5;
	R6 = DM(v_livelli_giro, i2);
	R5 = R6 * R5 (SSI);
	R1 = R1 + R5;
	R3 = dm(v_Cpos, i2);
	r1 = r1 - r3;					
	if ne call _A_move;	
	

// --- interrupt di Run per l'asse H ---------------------------------------


Run_B_int:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY bmove;				// asse B da muovere?
	if sz jump Run_C_int;			// n

	f1 = dm(idx_cosb, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_bid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;
	
	i2 = _Vx + AVL*4;
	R6 = DM(idx_bgiri, i3);
	R5 = DM(v_Ngiri, i2);
	R5 = R6 - R5;
	R6 = DM(v_livelli_giro, i2);
	R5 = R6 * R5 (SSI);
	R1 = R1 + R5;
	R3 = dm(v_Cpos, i2);
	r1 = r1 - r3;					
	if ne call _B_move;	
	

// --- interrupt di Run per l'asse L ---------------------------------------


Run_C_int:

	r4 = dm(idx_flag_assi, i3);
	btst r4 BY cmove;				// asse C da muovere?
	if sz jump Run_V_int;			// n

	f1 = dm(idx_cosc, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_cid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;
	
	i2 = _Vx + AVL*5;
	R6 = DM(idx_cgiri, i3);
	R5 = DM(v_Ngiri, i2);
	R5 = R6 - R5;
	R6 = DM(v_livelli_giro, i2);
	R5 = R6 * R5 (SSI);
	R1 = R1 + R5;
	R3 = dm(v_Cpos, i2);
	r1 = r1 - r3;						
	if ne call _C_move;	
	

// --- interrupt di Run per l'asse V ---------------------------------------


Run_V_int:

	r4 = dm(idx_flag_assi, i3);
	btst r4 BY vmove;				// asse V da muovere?
	if sz jump Run_W_int;				// n

	f1 = dm(idx_cosv, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_vid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;

	i2 = _Vx + AVL*6;
	R6 = DM(idx_vgiri, i3);
	R5 = DM(v_Ngiri, i2);
	R5 = R6 - R5;
	R6 = DM(v_livelli_giro, i2);
	R5 = R6 * R5 (SSI);
	R1 = R1 + R5;
	R3 = dm(v_Cpos, i2);
	r1 = r1 - r3;			
	if ne call _V_move;
	

// --- interrupt di Run per l'asse W ---------------------------------------


Run_W_int:
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY wmove;				// asse V da muovere?
	if sz jump Run_acc;			// n

	f1 = dm(idx_cosw, i3);
	r2 = dm(_Sp);
	f2 = float r2;
	f1 = f1 * f2;
	f3 = dm(idx_wid, i3);
	f1 = f1 + f3;
	r1 = FIX f1;

	i2 = _Vx + AVL*7;
	R6 = DM(idx_wgiri, i3);
	R5 = DM(v_Ngiri, i2);
	R5 = R6 - R5;
	R6 = DM(v_livelli_giro, i2);
	R5 = R6 * R5 (SSI);
	R1 = R1 + R5;
	R3 = dm(v_Cpos, i2);
	r1 = r1 - r3;			
	if ne call _W_move;
	
// --- controllo accelerazione ---------------------------------------------


Run_acc:

//Verifica se richiesto arresto di emergenza, nel qual caso passa direttamente
	//alla decelerazione, la decelerazione per arresto è sempre maggiore di quella
	//utilizzata nel movimento
	r1 = DM(_arresta_movimento);
	r1 = pass r1;
	if ne jump RA_ARRESTO_EMERGENZA;
	
	//Verifica la condizione di flag arresto sequenza
	r1 = dm(_flag_arresto_sequenza);
	r1 = pass r1;
	if ne jump RA02_arresto;	//Se richiesto arresto sequenza passa direttamente alla decelerazione!

	//Spazio di accelerazione: formula 2*A*S = V^2- V0^2
	//Conti effettuati in mm e secondi
	
	f1 = dm(_Va);						// calcolo lo spazio di decelerazione Sd in mm
    f3 = f1 * f1;						// Va^2
    f4 = dm(idx_Vfm, i3);
    
    //Calcola la velocità interpolata finale da raggiungere
    f5 = dm(idx_Kinterp_fin, i3);
    f6 = dm(_Ve);
    f5 = f5*f6;
    
    //deve applicare % di override?
    r6 = dm(_runOpt);
    btst r6 by bit_runOpt_disabilita_perc; //setta sz se 0
    if not sz jump NoPercent1;
    
    
    r6 = dm(_Percent);
    f6 = float r6;				// secondo la percentuale
	f7 = 0.01;
	f6 = f6*f7;
	f5 = f5*f6;
	
NoPercent1:
	//Valuta il valore minimo tra Vfm e Ve*kinterp_fin
    comp(f5,f4);
    if gt f5=f4;
    
    //F5 contiene la velocità finale da raggiungere!----------------------------------------
    
	f4 = f5 * f5;               		// Vft^2
	f4 = f3 - f4;						// Va^2 - Vft^2
	f3 = dm(idx_Acc_inv, i3);			// 1/(2*acc_media)
	f4 = f4 * f3;						// Sd = (Va^2 - Vft^2)/(2*acc_media)
	
	//Converte in livelli
	f3 = dm(_Fxi_spazio_riferimento);
	f4 = f4*f3;
	
	//Ora aggiunge allo spazio di accelerazione quello percorso eseguendo
	//un ciclo alla velocità iniziale e un ciclo alla velocità finale.+
	//Questo serve per essere certi di aver raggiunto la velocità richiesta,
	//essendo il tempo di ciclo il tempo minimo di risposta del sistema
	f3 = dm(idx_Vfm, i3);
	f1 = f1 + f3;
	f3 = dm(_Fxi_velocita_riferimento);
	//Converte velocità in livelli/ciclo
	f1 = f1*f3;

	//Somma a spazio accelarazione
	f4 = f4+f1;
	
	//Converte a interi
	r4 = fix f4;
	
	r1 = dm(idx_len, i3);
	r3 = dm(_Sp);
	r1 = r1 - r3;				// Spazio rimanente = len - spazio percorso
	
	comp(r1, r4);				// F5 contiene la velocità finale da raggiungere!----------------------------------------
	if lt jump RA02;			// decelera per spazio di decelerazione insufficiente
	
	// quale è il limite di velocità?
	r1 = dm(_Percent);			// aggiorna la vel. di esecuzione
	f1 = float r1;				// secondo la percentuale
	f2 = 0.01;
	f1 = f1 * f2;
	f3 = dm(_Ve);
	f3 = f3 * f1;
	
	// -----------------

	f4 = dm(idx_Kinterp_max, i3);		// costante correttiva per la velocità interpolata
	f5 = f3 * f4;

	// -----------------

	f4 = dm(idx_Vmt, i3);		// vel. max vettore
	comp(f5, f4);
	if gt f5 = f4;
	dm(_Vr) = f5;				// velocità richiesta

	
	
    //F5 contiene la velocità target da raggiungere!----------------------------------------
	
	f5 = pass f5;
	if eq jump RA02_arresto;	// richiesta velocità a zero, decelera per arresto

	f1 = dm(_Va);
	comp(f1, f5);				// Va > Vlimite?
	if gt jump RA02;			// decelera per velocità target inferiore alla corrente F5 contiene la velocità da raggiungere!----------------------------------------
	if eq jump RA03;			// mantiene la velocità corrente
	
//Altrimenti accelera per velocità target superiore alla corrente

	f2 = dm(idx_Acc, i3);		// accelerazione in mm/(s*ciclo)
	f1 = f1 + f2;				// Va + acc

	comp(f1, f5);				// Va > Vlimite?
	if gt f1 = f5;				// s,
	dm(_Va) = f1;
	jump RA03;
	
	
RA_ARRESTO_EMERGENZA:
	//Decelerazione per arresto di emergenza
	f1 = dm(_Va);		
	f2 = dm(_acc_arresto);
	f1 = f1 - f2;				// Va - acc_media

	f3 = 0.0;
	comp(f1, f3);				// Va < vin?
	if lt f1 = f3;				// s,
	dm(_Va) = f1;
	jump RA03;

RA02:
	//Decelerazione con velocità target in F5
	f1 = dm(_Va);				// decelerazione
	f2 = dm(idx_Acc, i3);
	f1 = f1 - f2;				// Va - acc_media
	
	//Imposta la velocità minima per terminare la decelerazione e il movimento: se la velocità target è nulla ==> arriva anche a V=0, se non nulla imposta la V>vin
	f3 = dm(_vin);
	//Se la velocità target è zero, consente di decelerare a 0
	f2 = 0.0;
	F5 = pass F5;
	if eq f3 = f2;
	
	comp(f1, f3);				// Va < f3?
	if lt f1 = f3;				// s,
	dm(_Va) = f1;
	jump RA03;
	
RA02_arresto:
	//Decelerazione per arresto
	f1 = dm(_Va);				// decelerazione
	f2 = dm(idx_Acc, i3);
	f1 = f1 - f2;				// Va - acc_media

	f3 = 0.0;
	comp(f1, f3);				// Va < vin?
	if lt f1 = f3;				// s,
	dm(_Va) = f1;

RA03:

	//Verifica lettura da calibro lineare
	r4 = dm(idx_flag_assi, i3);
	btst r4 BY gage_on;			// tastatura in corso?
	if sz jump check_fine_movimento;			// n
	
	//Tastatura in corso, aggiorna dati di lettura
	call UpdateCalReadData;
	
	//Ripristina eventuali registri modificati da UpdateCalReadData
	i3 = dm(_vect_addr);
	r4 = dm(idx_flag_assi, i3);
		
check_fine_movimento:

	r1 = dm(idx_len, i3);		// confronto lunghezza vettore
	r2 = dm(_Sp);				// con spazio percorso
    comp(r1, r2);
	if gt jump _exit_int;

	
// --- controllo tastatura -------------------------------------------------


	r4 = dm(idx_flag_assi, i3);
	btst r4 BY gage_on;			// tastatura in corso?
	if sz jump RAseq;			// n
	
	i2 = _Vx;					// indice vettore asse X
	r3 = dm(v_Cpos, i2);
	f3 = float r3;
	f4 = dm(v_Fix, i2);
	f3 = f3 * f4;
	dm(idx_xid, i3) = f3;
	
	i2 = _Vx + AVL;				// indice vettore asse Y
	r3 = dm(v_Cpos, i2);
	f3 = float r3;
	f4 = dm(v_Fix, i2);
	f3 = f3 * f4;
	dm(idx_yid, i3) = f3;
		
	i2 = _Vx + AVL*2;			// indice vettore asse Z
	r3 = dm(v_Cpos, i2);
	f3 = float r3;
	f4 = dm(v_Fix, i2);
	f3 = f3 * f4;
	dm(idx_zid, i3) = f3;
	
	f3 = dm(_pos_corrente_mm_cage);
	dm(idx_aid, i3) = f3;
		
//INIZIO TEST TIMESTAMP ---------------	
	//Salva timestamp fine esecuzione vettore
	r2 = dm(_time_counter);
	dm(idx_auxint, i3) = r2;
	
	r2 = dm(_cage_delay);
	r2 = pass r2;
	if eq jump timestamp_end;
	
	//Se cage_fifo_out è NULL o la fifo è vuota (in==out) la inizializza sul vettore corrente
	r4 = i3;
	r3 = dm(_cage_fifo_out);
	r3 = pass r3;
	if eq r3 = r4;
	r2 = dm(_cage_fifo_in);
	comp(r2,r3);
	if eq r3 = r4;
	dm(_cage_fifo_out) = r3; 	//Inizializza cage_fifo_out al vettore corrente
	
	//Aggiorna fifo in
	r1 = dm(_vect_addr);		
	r2 = sizeofvect;
	r1 = r1 + r2;
	r2 = dm(_vect_start_addr);
	r3 = sizeofvect * nro_max_vettori;
	r3 = r2 + r3;				
	comp(r1, r3);
	if ge r1 = r2;
	dm(_cage_fifo_in) = r1;	
	
timestamp_end:
	
//FINE TEST TIMESTAMP ---------------		
	
	//Marca il vettore se sono uscito dalla finestra di probing
	r2 = 0;
	f3 = dm(_pos_corrente_mm_cage);
	
	f4 = QUOTA_ALLARME_CONTATTO;
	comp(f3, f4);
	if ge jump check_cage_window1;
	
	//Perdita di contatto! Allarme!!
	r0 = msg_alm_contatto_probe;
	dm(_Fault) = r0;
	r0 = rq_pause;
	dm(_request) = r0;	
	
check_cage_window1:

	f4 = QUOTA_MINIMA;
	comp(f3, f4);
	if lt r2 = r2+1;
	
	f4 = QUOTA_MASSIMA;
	comp(f3, f4);
	if gt r2 = r2+1;
	
	r2 = pass r2;
	if eq jump RAseq;
	
	r2 = gage_req_c;
	r4 = dm(idx_flag_assi, i3);
	r2 = r2 or r4;
	dm(idx_flag_assi, i3) = r2;
	
	
// --- controllo vettore in sequenza ---------------------------------------


RAseq:
	r1 = dm(idx_cmd, i3);
	r2 = null_vect;
	dm(idx_cmd, i3) = r2;		// annullo il vettore

	r2 = linear_move_seq;		// vettore in sequenza?
	comp(r1,r2);
	if ne jump RA20;			// n, fine movimento

	r1 = dm(_vect_addr);		// aggiorna pnt a vettore
	r2 = sizeofvect;
	r1 = r1 + r2;

	r2 = dm(_vect_start_addr);
	r3 = sizeofvect * nro_max_vettori;
	r3 = r2 + r3;				// fine fifo vettori?
	comp(r1, r3);
	if eq r1 = r2;
	dm(_vect_addr) = r1;		// nuovo indirizzo del vettore
	i3 = r1;
	
	// controllo se il vettore contiene codici di tipo F o S
	r0 = dm(idx_auxint, i3);	
	r1 = F_feed_rate;
	comp(r0,r1);
	if ne jump RA10;
	f2 = dm(idx_auxfloat, i3);
	dm(_vxi) = f2;				// aggiorna vxi
	f0 = dm(_Ve);
	f1 = 0.0;
	comp(f0,f1);
	if eq f2 = f1; 
	dm(_Ve) = f2;				// aggiorna Vesecuzione
	
RA10:
	r0 = dm(idx_s_auxint, i3);
	r1 = S_spindle_speed;
	comp(r0,r1);
	if ne jump RA11;
	f0 = dm(idx_s_auxfloat, i3);
	r2 = fix f0;
	dm(_vcf) = r2;				// aggiorna vcf
	
RA11:	
	r1 = 0;
	dm(_Sp) = r1;			    // azzera spazio percorso
	jump _exit_int;

	
// --- fine movimento -----------------------------------------------------

RA20:
	r4 = 0;						// assi fermi
	dm(_flag_run_int) = r4;		// salva flag

	jump _exit_int;
	nop;
	nop;
	nop;
_Run_int.end:


.global	_CheckContattoCalibro;

_CheckContattoCalibro:
	//Verifica se c'è stato il contatto calibro
	r1 = dm(_flag_check_preset);
	r2 = 0;
	comp(r1,r2);
	if ne jump arresto;
	
	f1 = dm(_pos_corrente_mm_cage);
	f2 = dm(_pos_intermedia_cage);
	comp(f1,f2);
	if lt rts;
	nop;
	nop;
arresto:
	//Compressione maggiore o uguale a quanto richiesto, effettua arresto controllato
	r4 = 1;
	dm(_flag_check_preset) = r4;
	r2 = 0;
	dm(_Ve) = r2;
	//Verifico se si è fermato
	f2 = dm(_Va);
	f1 = 0;
	comp(f1,f2);
	if ne rts;	
	nop;
	nop;
	//Preset completato,revoca flag run
	r4 = 0;
	dm(_flag_run_int) = r4;
	r4 = 2;
	dm(_flag_check_preset) = r4;
	
	rts;
	nop;
	nop;
	nop;
_CheckContattoCalibro.end:

.global	_CheckContattoTastatore;

_CheckContattoTastatore:
	//Verifica se c'è stato il contatto con il tastatore
	r1 = dm(_flag_check_preset);
	r2 = 0;
	comp(r1,r2);
	if ne jump arresto1;
	
	//Verifica attivazione sgn preset
	r2 = dm(_INS_port);				// read porta sensori
	btst r2 by SENSZDW;				// sensore preset attivo?
	if not sz rts;				// no: continua
	nop;
	nop;
arresto1:
	//Contatto stabilito!
	r2 = 0;
	//Fermo il movimento
	dm(_Ve) = r2;
	dm(_Va) = r2;
	//Preset completato,revoca flag run
	dm(_flag_run_int) = r2;
	r2 = 1;
	dm(_flag_check_preset) = r2;
	rts;
	nop;
	nop;
_CheckContattoTastatore.end:


.global	_Tastatore3DRicercaContatto;

//Ricerca contatto con tastatore 3D:
//-flag_check_preset=0 all'inizio
//-Testa segnale BITPROBE3D
//-Quando il sengnale si attiva setta flag_check_preset=1
//-Decelera fino a fermarsi e setta flag_check_preset=2

_Tastatore3DRicercaContatto:
	//Verifica se c'è stato il contatto con il tastatore
	r1 = dm(_flag_check_preset);
	r2 = 0;
	comp(r1,r2);
	if ne jump arresto2;
	
	//Verifica attivazione sgn preset
	r2 = dm(_INS_port);			// read porta sensori
	btst r2 by SENSZDW;// sensore attivo?
	
	if not sz rts;				// no: continua
	nop;
	nop;
	//Contatto stabilito la prima volta, imposta la nuova accelerazione
	i1 = dm(_vect_addr);
	f1 = dm(idx_AccArresto,i1);
	dm(idx_Acc,i1) = f1;
	f1 = dm(idx_AccArresto_inv,i1);
	dm(idx_Acc_inv,i1) = f1;
	
	//Salva la posizione corrente
	r1 = dm(_Sp);
	dm(idx_SpContatto,i1) = r1;
	
arresto2:
	//Contatto stabilito!
	r4 = 1;
	dm(_flag_check_preset) = r4;
	r2 = 0;
	dm(_Ve) = r2;
	//Verifico se si è fermato
	f2 = dm(_Va);
	f1 = 0;
	comp(f1,f2);
	if ne rts;
	nop;
	nop;
	//Preset completato,revoca flag run
	r4 = 0;
	dm(_flag_run_int) = r4;
	r4 = 2;
	dm(_flag_check_preset) = r4;
	rts;
	nop;
	nop;
	
_Tastatore3DRicercaContatto.end:

.global	_Tastatore3DUscitaContatto;

//Uscita dal contatto con tastatore 3D:
//-flag_check_preset=0 all'inizio
//-Testa segnale SENSZDW
//-Quando il sengnale si disattiva setta flag_check_preset=1 e termina

_Tastatore3DUscitaContatto:
	//Verifica se c'è stato il contatto con il tastatore
	r1 = dm(_flag_check_preset);
	r2 = 0;
	comp(r1,r2);
	if ne jump arresto2;
	
	//Verifica attivazione sgn preset
	r2 = dm(_INS_port);			// read porta sensori
	btst r2 by SENSZDW;// sensore attivo?
	if sz rts;				// si: continua
	nop;
	nop;
arresto3:
	//Contatto terminato!
	r2 = 0;
	//Fermo il movimento
	dm(_Ve) = r2;
	dm(_Va) = r2;
	//Preset completato,revoca flag run ==> interrompe immediatamente il movimento
	dm(_flag_run_int) = r2;
	r2 = 1;
	dm(_flag_check_preset) = r2;
	rts;
	nop;
	nop;
	
_Tastatore3DUscitaContatto.end:

.ENDSEG;  // End of segment seg_pmco.

