// Routines e strutture dati per la comunicazione seriale
// Modbus con il DSP 21065L.
//
// Il tutto è stato realizzato e provato con il canale 0B
// ----------------------------------------------------------------

#define __ADSP21060__	1
#undef  __ADSP21020__

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"
#include "save_reg_i.h"

.GLOBAL Modbus_TX, Modbus_RX;

// ----------------------------------------------------------------

.SEGMENT/DM seg_dmda1;

.var	 _cnt_Tx, _cnt_Rx, _flg_Tx, _flg_Rx;
.global	 _cnt_Tx, _cnt_Rx, _flg_Tx, _flg_Rx;

.ENDSEG;

.SEGMENT/DM dm_sdram;

// Buffer RX Modbus
.VAR 	 _RX_Modbus_buffer[MODBUS_BUFFER_SIZE];
.GLOBAL  _RX_Modbus_buffer;

.VAR     _RX_base_add, _RX_Modbus_pnt, _RX_Modbus_len, _RX_Modbus_ext, _RX_curr_add;
.GLOBAL  _RX_base_add, _RX_Modbus_pnt, _RX_Modbus_len, _RX_Modbus_ext, _RX_curr_add;

// Buffer TX Modbus
.VAR 	 _TX_Modbus_buffer[MODBUS_BUFFER_SIZE];
.GLOBAL  _TX_Modbus_buffer;

.VAR     _TX_base_add, _TX_Modbus_pnt, _TX_Modbus_len, _TX_Modbus_ext, _TX_curr_add;
.GLOBAL  _TX_base_add, _TX_Modbus_pnt, _TX_Modbus_len, _TX_Modbus_ext, _TX_curr_add;

.VAR	_tx_start, _tx_end, _tx_dly,
		_tx_dly1, _tx_dly2, _tx_dly3,
		_time_wait_char, _time_int_char_ok, _time_end_frame;

.ENDSEG;

// ------------------------------------------------
//		TRASMISSIONE A PLC
// ------------------------------------------------

.SEGMENT/PM	seg_pmco; //pm_sdram;

Modbus_TX:
	r0 = dm(_tx_dly);			// gestione delay?
	r1 = 0;
	comp (r0,r1);
	if eq jump Mx00;			// n

	r0 =  DM(_time_counter);
	r1 = dm(_tx_start);
	r0 = r0-r1;
	r1 = dm(_tx_dly);
	comp(r0,r1);
	if lt jump exit_TX;

	r0 = 0;
	dm(_tx_dly) = r0;

Mx00:
	r0 = dm(_cnt_Tx);		// caratteri in Tx?
	r1 = 0;
	comp (r0,r1);
	if ne jump M00;				// s

	r0 = dm(_flg_Tx);		// Tx in corso?
	r1 = 0;
	comp (r0,r1);
	if eq jump exit_TX;		// n

// CLEAR FLAG A FINE FRAME

	R1 = dm(STCTL0);			// tx buffer vuoto?
	R1 = FEXT R1 BY 27:2;
	R3 = 0;
	comp(R1,R3);
	if ne jump exit_TX;		// n

Mx01:
	r0 = 0;
	dm(_flg_Tx) = r0;
	bit clr astat FLG1;			// fine tx frame.
	r0 =  DM(_time_counter);
	dm(_tx_end) = r0;

	r0 = 1;						// abilita Rx
	dm(_flg_Rx) = r0;
	r0 = 0;
	dm(_cnt_Rx) = r0;

	r0 = DM(_RX_base_add);
	r1 = DM(_RX_curr_add);
	r1 = r1-r0;
	DM(_RX_Modbus_pnt) = R1;
	jump exit_TX;

// SET FLAG A INIZIO FRAME

M00:
	r0 = dm(_flg_Tx);		// Tx iniziata?
	r1 = 0;
	comp (r0,r1);
	if ne jump M01;				// s

Mx12:
	r0 = 1;
	dm(_flg_Tx) = r0;
	bit set astat FLG1;			// inizio tx frame.
	r0 =  DM(_time_counter);
	dm(_tx_start) = r0;
	r0 = dm(_tx_dly1);
	dm(_tx_dly) = r0;

	R0 = _TX_Modbus_buffer;		//ddt
    DM(_TX_curr_add) = R0;

    // svuoto il ricevitore
	R1 = dm(SRCTL0);
	R1 = FEXT R1 BY 27:2;
	R3 = 0;
	comp(R1,R3);
	if eq jump exit_TX;		// rx vuoto
	r0 = dm(RX0_B);
	jump Mx12;


 // SEND FRAME

M01:
	R1 = dm(STCTL0);			// tx buffer vuoto o parzialmente vuoto?
	R1 = FEXT R1 BY 27:2;
	R3 = 3;
	comp(R1,R3);
	if eq jump exit_TX;		// n

	B4 = DM(_TX_base_add);		// leggo dato
	I4 = DM(_TX_curr_add);
	L4 = DM(_TX_Modbus_len);
	R0 = DM(I4,1);
	DM(TX0_B) = R0;				// trasmetto dato

	DM(_TX_curr_add) = I4;		// incremento pnt
	R1 = DM(_cnt_Tx);			// decremento cnt
	R1 = R1 - 1;
	DM(_cnt_Tx) = R1;

exit_TX:
	rts;
	nop;
	nop;
	nop;
Modbus_TX.END:

// ------------------------------------------------
//		RICEZIONE DA PLC
// ------------------------------------------------

Modbus_RX:
	R1 = dm(SRCTL0);
	R1 = FEXT R1 BY 27:2;
	R3 = 2;
	comp(R1,R3);
	if lt jump exit_RX;			// rx vuoto

	// receive in a 30 bit transmission
	// start bit triggers frame sync
	r0 = dm(RX0_B);
	r4 = fext r0 by 25:1;		// bit 0
	r1 = fext r0 by 22:1;		// bit 1
	r4 = r4 or fdep r1 by 1:1;
	r1 = fext r0 by 19:1;		// bit 2
	r4 = r4 or fdep r1 by 2:1;
	r1 = fext r0 by 16:1;		// bit 3
	r4 = r4 or fdep r1 by 3:1;
	r1 = fext r0 by 13:1;		// bit 4
	r4 = r4 or fdep r1 by 4:1;
	r1 = fext r0 by 10:1;		// bit 5
	r4 = r4 or fdep r1 by 5:1;
	r1 = fext r0 by 7:1;		// bit 6
	r4 = r4 or fdep r1 by 6:1;
	r1 = fext r0 by 4:1;		// bit 7
	r4 = r4 or fdep r1 by 7:1;
	r0 = r4;					// r4 contains received word

	r1 = dm(_flg_Rx);			// Rx abilitata?
	r1 = pass r1;
	if eq jump exit_RX;			// n

	B4 = DM(_RX_base_add);
	I4 = DM(_RX_curr_add);
	L4 = DM(_RX_Modbus_len);
	DM(I4,1) = R0;
	DM(_RX_curr_add) = I4;

	R1 = DM(_cnt_Rx);		// incrementa n.ro caratteri ricevuti
	R1 = R1 + 1;
	DM(_cnt_Rx) = R1;

exit_RX:
	rts;
	nop;
	nop;
	nop;
Modbus_RX.END:

.ENDSEG;

// ----------------------------------------------------------------
//	Setup_UART	routine per il setup uart dsp
//
//	Input:
//		r4 = DSP operating frequency
//		r8 = desired BAUD rate
// ----------------------------------------------------------------

.SEGMENT/PM	pm_sdram;

_Setup_UART:
.global _Setup_UART;

	leaf_entry;
	
	//Salva i registri R e I modificati
	save_reg;
	save_reg_i;

	// Calculate divisors based on DSP clock frequency and BAUD rate

	// F0 = 1 / F8 = desired BAUD rate
	F0 = 1.0;
	F1 = 3.0;
	F8 = F1 * F8;
	F12 = F8;
	// -----------------------------------------------------------------
	// --- divide ---------------------------------------------------------------
	//	Q = N/D
	//	F0 = N
	//  F12 = D
	//  F11 = 2.0
	//  F0 valore uscita
	//  F0,F7,F12,F11 usati

 	F11 = 2.0;
	F0 = RECIPS F12, F7 = F0;
	F12 = F0 * F12;
	F7 = F0 * F7, F0 = F11-F12;
	F12 = F0 * F12;
	F7 = F0 * F7, F0 = F11-F12;
	F12 = F0 * F12;
	F7 = F0 * F7, F0 = F11-F12;
	F0 = F0 * F7;
	// --------------------------------
	F5 = F4 * F0;
	F2 = F5 * F1;		// 3*(Dsp clock / desired BAUD rate) == valore divisore per frequenza di ricezione 3 volte quella di trasmissione.
	R2 = fix F2;		// questo per riportare il divisore alla frequenza di baud rate desiderata.
	R2 = R2 - 1;
	// Setup Transmit
	R1 = 13<<16;		// 11 bits per frame
	R4 = R1 + R2;
	// baud rate transmitter
	dm(TDIV0) = R4;
	// baud rate receiver
	R1 = 30<<16;
	R5 = fix F5;
	R4 = R1 + R5;
	dm(RDIV0) = R4;

	// inizializzazione
	// _time_wait_char, _time_int_char_ok, _time_end_frame, _time_reply;
	// F0 = tempo bit per frequenza 3*baud rate
	F1 = 3.0;
	F0 = F0 * F1;	// tempo bit per frequenza baud rate.
	F1 = 550000.0;	// 11*50000  equivale a == 11 bit / tempo ciclo timer (1/50Khz).
	// numero cicli timer carattere.
	F5 = F0 * F1;	// tempo bit * 11 * (1/tempo ciclo timer (1/50Khz)) == numero cicli timer carattere.
	F1 = 5000.0;
	F4 = F1 * F5; 	// 0.5 Tchar.
	R4 = fix F4;
	DM(_time_wait_char) = R4;
	F1 = 1.5;
	F4 = F1 * F5; 	// 1.5 Tchar.
	R4 = fix F4;
	DM(_time_int_char_ok) = R4;
	F1 = 3.5;
	F4 = F1 * F5; 	// 3.5 Tchar.
	R4 = fix F4;
	DM(_time_end_frame) = R4;


	r0=0x00000000;			// initially clear SPORT control register
	dm(STCTL0)=r0;			// tx on sport 0
	dm(SRCTL0)=r0;			// rx on sport 0
	ustat1=r0;

	// Setup SPORT0 - Transmit
//		bit set ustat1 SENDN | LAFS | LTFS | ITFS | TFSR | ICLK | SLEN11 | SPEN_B;
	// SENDN Endian data word format =1 LSB first
	// LAFS  Late TFS/RFS genera un ritardo nel primo bit per ogni data word
	// LTFS  Attiva stato logico di TFS (1 Attivo basso)
	// ITFS  TFS source. 1 uso del clock seriale interno
	// TFSR  Transmit frame sync. 1 Ogni data word richiede una frame sync signal.
	// ICLK  Transmit and receive clock source. 1 Uso del clock interno del processore.
	// SLEN11 Lunghezza della parola seriale. 11 bit formato standard seriale RS-232.
	// SPEN_B Enable SportB. bit di abilitazione sport.
	// FS_BOTH = 0
	// DITFS = 0 Segnale TFS generato solo se vi è un dato nel TX Buffer.
	// CKRE = 1 segnale TFS attivo sul fronte di salita del clock.
	ustat1 = 0x10274B8;
	dm(STCTL0) = ustat1;


	// Setup SPORT0 - Receive
	ustat1 = 0;
//		bit set ustat1 LAFS | LRFS | RFSR | ICLK | SLEN29 | SPEN_B | CKRE;
	ustat1 = 0x010325D0;
	dm(SRCTL0) = ustat1;

	// inizializzazione buffer e variabili modbus.
	// _nro_frame_Tx, _nro_byte_Tx,
	// _nro_frame_Rx, _nro_byte_Rx, _nro_byte_Rx_str;
	// _richiesta_Modbus, _funzione_richiesta;
	R0 = 0;
	DM(_cnt_Tx) = R0;
	DM(_cnt_Rx) = R0;
	DM(_flg_Tx) = R0;
	DM(_flg_Rx) = R0;

	// Buffer TX Modbus : _TX_Modbus_buffer
	// _TX_base_add, _TX_Modbus_pnt, _TX_Modbus_len, _TX_Modbus_ext, _TX_curr_add;
	DM(_TX_Modbus_pnt) = R0;
	R0 = _TX_Modbus_buffer;
	DM(_TX_base_add) = R0;
	DM(_TX_curr_add) = R0;
	R0 = @_TX_Modbus_buffer;
	DM(_TX_Modbus_len) = R0;

	// Buffer RX Modbus : _RX_Modbus_buffer
	// _RX_base_add, _RX_Modbus_pnt, _RX_Modbus_len, _RX_Modbus_ext, _RX_curr_add;
	R0 = _RX_Modbus_buffer;
	DM(_RX_base_add) = R0;
	DM(_RX_curr_add) = R0;
	r0 = 0;
	DM(_RX_Modbus_pnt) = R0;
	R0 = @_RX_Modbus_buffer;
	DM(_RX_Modbus_len) = R0;

	bit clr astat FLG1;		// setta a 0 FLAG 1

	r0 = 5;
	dm(_tx_dly1) = r0;
	r0 = 20;
	dm(_tx_dly2) = r0;
	r0 = 1;
	dm(_tx_dly3) = r0;
	r0 = 0;
	dm(_tx_dly) = r0;
	
	//Ripristina registri modificati
	restore_reg_i;
	restore_reg;
	
	leaf_exit;
	nop;
	nop;
	nop;
_Setup_UART.END:


.ENDSEG;

// eof



