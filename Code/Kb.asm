//-------------------------------------------------------------------
//
//	funzioni di lettura della tastiera
//
//-------------------------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "save_reg_i.h"

.EXTERN Parity;
.EXTERN _cmd_lcd;
.EXTERN _cnt_lcd;
.EXTERN _dati_lcd;
.EXTERN _index_lcd;
.EXTERN _scrivi_lcd;
.EXTERN _seq_porte;
.EXTERN _time_counter;

.GLOBAL _Componi_FSB;
.GLOBAL _Ciclo_FSB;

//-------------------------------------------------------------------
.SEGMENT/DM seg_dmda1;

.VAR	_kb_cnt, _kb_stato, _kb_funct, _kb_last, _kb_lastfunct, _kb_led;
.GLOBAL _kb_cnt, _kb_stato, _kb_funct, _kb_last, _kb_lastfunct, _kb_led;

.VAR	_addr_FSB, _index_FSB, _flag_FSB, _addr_tmp;
.GLOBAL _addr_FSB, _index_FSB, _flag_FSB, _addr_tmp;

.VAR	temp_I5, temp_M5;
.GLOBAL temp_I5, temp_M5;

.VAR 	_Sequenza_porte[5]={0, 1, 2, 3, 4};
.GLOBAL _Sequenza_porte;

.VAR 	_K_stato_tmp[6]={0, 0, 0, 0, 0, 0};
.GLOBAL _K_stato_tmp;

.VAR 	_nro_tacche_tmp[2]={0, 0};
.GLOBAL _nro_tacche_tmp;

.VAR	_IAX_port, _INA_port, _OUT1_port, _INS_port, _SAA_port, _IAV_port, _OUTB_port;
.VAR	_EN_XY_port, _EN_ZK_port, _EN_HL_port;
.GLOBAL	_IAX_port, _INA_port, _OUT1_port, _INS_port, _SAA_port, _IAV_port, _OUTB_port;
.GLOBAL	_EN_XY_port, _EN_ZK_port, _EN_HL_port;

.VAR	_time_aux;	//ddt
.GLOBAL	_time_aux;

.VAR	_ab_terminale;
.GLOBAL	_ab_terminale;

.ENDSEG;


//------------------------------------------------
.SEGMENT/PM seg_pmco;
//-----------------------------------------------------------------
//Ciclo_FSB  gestisce le fasi di comunicazione FSB
//-----------------------------------------------------------------
_Ciclo_FSB:
	R1 = DM(_time_aux);
	r1 = r1+1;
	DM(_time_aux) = r1;

	// test per frame attuale completato	
	r0 = dm(_INA_port);
 	BTST R0 BY 7;					// op. completata?
 	if sz jump vai_ciclo;
 	// controllo time_aux
 	R0 = 6;
	comp(R1,R0);
	if le jump exit_Ciclo;
	
 	// reset condizione frame.
 	bit clr astat FLG0;				// abilita accesso CPLD
	DM(OUTA) = R0;
	bit set astat FLG0;

vai_ciclo:
	// trasmissione e ricezione frame precedente completata
	// prelievo dato ricevuto, verifica dispositivo interrogato
	// e dato ricevuto. Aggiornamento variabile associata alla
	// porta interrogata se l'operazione è di tipo read.
	// legge dato FSB ricevuto
	bit clr astat FLG0;
	R0 = DM(ISU);
	bit set astat FLG0;

	r1 = 1;
	dm(_ab_terminale) = r1;

	// filtro per indirizzo dispositivo
	M4 = idx_disp;
	I4 = DM(_addr_FSB);
	R1 = DM(M4,I4);
	R2 = FEXT R0 BY 0:3;			// filtro per l'indirizzo
	comp(R2,R1);
	if eq jump filtro_dato;

	r1 = 0;
	dm(_ab_terminale) = r1;

	jump new_Ciclo;

filtro_dato:
	R0 = FEXT R0 BY 8:8;			// filtro per i dati

	// test per stabilire se l'ultima
	// comunicazione FSB era in lettura.
	M4 = idx_R_W;
	I4 = DM(_addr_FSB);
	R1 = DM(M4,I4);
	R3 = 0;
	comp(R1,R3);
	// se comunicazione in lettura allora vado a test_Rw
	// i controlli del Read.
	if eq jump test_Rw;
	M4 = idx_porta;
	R1 = DM(M4,I4);
	R3 = 7;
	comp(R1,R3);
	if ne jump new_Ciclo;
	// altrimenti sono in write lcd
	// controllo che il dato ricevuto sia identico
	// al dato trasmesso. Se cio' non e' verificato
	// metto FSB_write_err=1.
	M4 = idx_dato;
	R1 = DM(M4,I4);
	comp(R1,R0);
	if eq jump new_Ciclo;
	jump new_Ciclo;

test_Rw:
	DM(temp_I5) = I5;
	DM(temp_M5) = M5;

Reg_dato:
	M4 = idx_dato;
	// aggiorna dato in seq_porte[index_FSB]= R0
	DM(M4,I4) = R0;
	nop;
	// controllo tipo porta
	M4 = idx_porta;
	I4 = DM(_addr_FSB);
	R1 = DM(M4,I4);
	// porta n.ro 4 stato Display
serie03:
	R2 = 2;
	comp(R1,R2);
	if gt jump new_Ciclo;
	// se nro porta>2 allora aggiorno vettori K_stato_tmp
	B4 = _K_stato_tmp;
	L4 = @_K_stato_tmp;
	I4 = _K_stato_tmp;
	M4 = R1;
	R2 = 3;
	R1 = B4;
	R1 = R1 + R2;
	R2 = DM(_addr_tmp);
	comp(R2,R1);
	if lt jump serie_01;
	R1 = M4;
	R2 = 3;
	R1 = R1 + R2;
	M4 = R1;
serie_01:
	DM(M4,I4) = R0;
	I4 = DM(_addr_tmp);
	R0 = DM(I4,1);
	DM(_addr_tmp) = I4;
	// impostazione nuovo ciclo di comunicazione FSB.
new_Ciclo:
	B4 = _Sequenza_porte;
	L4 = @_Sequenza_porte;
	I4 = DM(_index_FSB);
	R0 = DM(I4,1);
    DM(_index_FSB) = I4;
	// calcola l'indirizzo per il prossimo seq_porte[index_FSB]
	R1 = _seq_porte;
	R2 = 5;
	R2 = R0 * R2 (SSI);
	R1 = R1 + R2;
	DM(_addr_FSB) = R1;
	// test se il dispositivo interrogato e' il display
	I4 = R1;
	M4 = idx_porta;
	R0 = DM(M4,I4); 				// nro porta
	R2 = 7;
	comp(R0,R2);
	if ne jump write_FSB;
	// test se scrivi_lcd=1
	R0 = DM(_scrivi_lcd);
	R2 = 1;
	comp(R0,R2);
	if ne jump new_Ciclo;
	// test Display in condizione pronto a ricevere dati.
	R0 = DM(_index_lcd);
	R1 = _cmd_lcd;
	I5 = R1;
	M5 = R0;
	R1 = DM(M5,I5);			//cmd_lcd[index_lcd]
	M4 = idx_Addr_cmd;
	DM(M4,I4) = R1;
	//	seq_porte[out_lcd].FSB_dato = dati_lcd[index_lcd];
	R1 = _dati_lcd;
	I5 = R1;
	R1 = DM(M5,I5);			//dati_lcd[index_lcd]
	M4 = idx_dato;
	DM(M4,I4) = R1;

	//	index_lcd++;
	R0 = R0 + 1;
	DM(_index_lcd) = R0;
	//	cnt_lcd--;
	R0 = DM(_cnt_lcd);
	R0 = R0 - 1;
	DM(_cnt_lcd) = R0;
	//	if (!cnt_lcd) scrivi_lcd=0;
	R1 = 0;
	comp(R0,R1);
	if gt jump write_FSB;
	DM(_scrivi_lcd) = R1;
write_FSB:
	I5 = DM(temp_I5);
	M5 = DM(temp_M5);
	// dal valore di _addr_FSB prepara la parola da scrivere in OSU
	I4 = DM(_addr_FSB);
	M4 = idx_R_W;
	R0 = DM(M4,I4); 				// test bit R/W
	R1 = 0;
	comp(R0,R1);
	if eq jump IN_FSB;
	// componi parola per operazione di tipo OUT
	M4 = idx_Addr_cmd;
	R1 = DM(M4,I4); 				// parola per richiesta
	M4 = idx_dato;
	R0 = DM(M4,I4); 				// dato in OUT
	R0 = LSHIFT R0 BY 8;
	R1 = R0 OR R1;					// componi parola richiesta + dato
	jump exit_write;
IN_FSB:
	// componi parola per operazione di tipo IN
	M4 = idx_Addr_cmd;
	R1 = DM(M4,I4);
exit_write:
	// scrittura dato in porta OSU per innesco comunicazione FSB
	bit clr astat FLG0;				// abilita accesso CPLD
	DM(OSU) = R1;
	bit set astat FLG0;				// disabilita accesso CPLD
	nop;
	nop;
	r1 = 0;
	DM(_time_aux) = r1;

exit_Ciclo:
	rts;
	nop;
	nop;

_Ciclo_FSB.END:

//------------------------------------------------
.ENDSEG;  // End of segment seg_pmco.


//-------------------------------------------------------------------
.SEGMENT/PM  pm_sdram;

_Componi_FSB:
	leaf_entry;
	
	//Salva i registri R e I modificati
	save_reg;
	save_reg_i;
	
	I4 = DM(_addr_FSB);					// indirizzo primo elemento della struttura PORTA_FSB
	M4 = idx_disp;
	R0 = DM(M4,I4); 					// indirizzo dispositivo FSB
	M4 = idx_porta;
	R1 = DM(M4,I4); 					// indirizzo porta dispositivo FSB
	R1 = LSHIFT R1 BY 3;
	R1 = R0 OR R1;						// componi parola indirizzo porta  + indz disp.
	M4 = idx_R_W;
	R0 = DM(M4,I4); 					// comando R/W
	R0 = LSHIFT R0 BY 6;
	R1 = R0 OR R1;						// aggiungi comando R/W
	M4 = idx_Addr_cmd;
	DM(M4,I4) = R1;						// aggiorna parola richiesta comunicazione FSB
	
	//Ripristina registri modificati
	restore_reg_i;
	restore_reg;
	
	leaf_exit;
	nop;
	nop;
_Componi_FSB.END:

.ENDSEG;

