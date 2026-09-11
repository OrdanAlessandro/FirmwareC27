//
/* This	program	contains the interrupt table for the ADSP-21065L		*/

/* When	the C program exits either by returning	from main() or by an	*/
/* explicit or implicit	call to	exit(),	control	will transfer to the	*/
/* label ___lib_prog_term.  Currently, the ___lib_prog_term label is	*/
/* defined at the end of the reset vector as an	IDLE instruction.	*/
/* If your application needs to	perform	some operation AFTER the C	*/
/* program has finished	executing, remove the ___lib_prog_term label	*/
/* from	the runtime header, and	place it at the	beginning of your	*/
/* code.	*/
// -----------------------------------------------------------------------

#define	__ADSP21060__	1
#undef	__ADSP21020__

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"

.GLOBAL	___lib_prog_term;		/* Termination address				*/
.GLOBAL	__done_execution;
.EXTERN	___lib_setup_c;

.GLOBAL	_Init_hw;
.GLOBAL	_exit_int;
.GLOBAL	_Jog_int;
.GLOBAL	_exit_aux;
.EXTERN	Modbus_TX, Modbus_RX;
.extern _GB_filtroX, _GB_filtroY,_GB_filtra;
.EXTERN	Agg_Pos_Encoder;
.EXTERN	_Baxis_int;
.global read_io;
.global _AsmRound;

/*!**************************************************************************
!*
!* This	segment	is the run-time	header - where the interrupt vectors go.
!*
!***************************************************************************/

.SEGMENT/PM	seg_rth;

/* The loader begins with the interrupts up to and including the low	*/
/*  priority timer interrupt.						*/

reserved_0x8:		NOP;NOP;NOP;NOP;	/* Reserved interrupt	    */

//___lib_RSTI:	  IDLE;					/* Implicit IDLE instruction	*/
RSTI_SVC:    IDLE;					/* Implicit IDLE instruction	*/
		JUMP ___lib_start;				/* Begin loader			*/
		NOP;NOP;					/* Pad to next interrupt	*/
int_res_1:		NOP;NOP;NOP;NOP;		/* Reserved interrupt		*/

/* Vector for status stack/loop	stack overflow or PC stack full:	*/

//___lib_SOVFI:	  RTI;RTI;RTI;RTI;
SOVFI_SVC:   RTI;RTI;RTI;RTI;

/* Vector for high priority timer interrupt:				*/

//___lib_TMZHI:
TMZHI_SVC:   jump timer_int;
			 RTI;RTI;RTI;
/* Vectors for external	interrupts:					*/

//___lib_VIRPTI:  RTI;RTI;RTI;RTI;
VIRPTI_SVC:  RTI;RTI;RTI;RTI;
//___lib_IRQ2I:	  RTI;RTI;RTI;RTI;
IRQ2I_SVC:   RTI;RTI;RTI;RTI;
//___lib_IRQ1I:	  RTI;RTI;RTI;RTI;
IRQ1I_SVC:   RTI;//jump	usb_int;
			 RTI;RTI;RTI;

//___lib_IRQ0I:	  RTI;RTI;RTI;RTI;
IRQ0I_SVC:   NOP;
			 NOP;NOP;NOP;

int_res2:	NOP;NOP;NOP;NOP;		/* Reserved interrupt	*/

/* Vectors for Serial port DMA channels:				*/

//___lib_SPR0I:	  RTI;RTI;RTI;RTI;
SPR0I_SVC:   RTI;RTI;RTI;RTI;
//___lib_SPR1I:	  RTI;RTI;RTI;RTI;
SPR1I_SVC:   RTI;RTI;RTI;RTI;
//___lib_SPT0I:	  RTI;RTI;RTI;RTI;
SPT0I_SVC:   RTI;RTI;RTI;RTI;
//___lib_SPT1I:	  RTI;RTI;RTI;RTI;
SPT1I_SVC:   RTI;RTI;RTI;RTI;

/* Vectors for link port DMA channels:					*/
//___lib_LP2I:	  RTI;RTI;RTI;RTI;
LP2I_SVC:    RTI;RTI;RTI;RTI;
//___lib_LP3I:	  RTI;RTI;RTI;RTI;
LP3I_SVC:    RTI;RTI;RTI;RTI;

/* Vectors for External	port DMA channels:				*/
//___lib_EP0I:	  RTI;RTI;RTI;RTI;
EP0I_SVC:    RTI;RTI;RTI;RTI;
//___lib_EP1I:	  RTI;RTI;RTI;RTI;
EP1I_SVC:    RTI;RTI;RTI;RTI;
//___lib_EP2I:	  RTI;RTI;RTI;RTI;
EP2I_SVC:    RTI;RTI;RTI;RTI;
//___lib_EP3I:	  RTI;RTI;RTI;RTI;
EP3I_SVC:    RTI;RTI;RTI;RTI;

/* Vector for Link service request					*/
//___lib_LSRQ:	  RTI;RTI;RTI;RTI;
LSRQ_SVC:    RTI;RTI;RTI;RTI;

/* Vector for DAG1 buffer 7 circular buffer overflow			*/
//___lib_CB7I:	  RTI;RTI;RTI;RTI;
CB7I_SVC:    RTI;RTI;RTI;RTI;

/* Vector for DAG2 buffer 15 circular buffer overflow			*/
//___lib_CB15I:	  RTI;RTI;RTI;RTI;
CB15I_SVC:   RTI;RTI;RTI;RTI;


/* Vector for lower priority timer interrupt				*/
//___lib_TMZLI:	  RTI;RTI;RTI;RTI;
TMZLI_SVC:  //jump Read_Usb_Run;
			RTI;RTI;RTI;RTI;

___lib_start:
			CALL ___lib_setup_c;			/* Setup C runtime model			*/
		CALL _Init_hw;

#ifdef MAIN_RTS
			CJUMP _main (DB);				/* Begin C program					*/
			DM(I7,M7)=R2;
			DM(I7,M7)=PC;
#else
			JUMP _main;						/* Begin C program					*/
#endif

/* Setting the __done_execution	flag indicates that this processor is	*/
/* finished executing, for the benefit of anyone who may be watching.	*/

___lib_prog_term:	PM(__done_execution)=PC;
			IDLE;
			JUMP ___lib_prog_term;		/* Stay	put							*/
___lib_prog_term.END:

.VAR __done_execution =	0;

.ENDSEG;

/**************************************************************************/

.SEGMENT/DM seg_dmda1;

.VAR timer_save_stky;			// save	stky in timer interrupt

.ENDSEG;

/**************************************************************************/


.SEGMENT/PM	pm_sdram;

/* ---------------------------------------------------------------------------
;  Nome	routine:	     _Init_hw
;  Data	ultima modifica:     01/08/01
;  Registri usati :	     Normali: R0,B1,I1,L1,MODE1,WAIT,IOCTL,SDRDIV.
;  Dati	salvati:
;  Chiamata da:		     __Lib_start dopo il segmento seg_rth.
;  Descrizione routine:	     Inizializza l'harware impostando i	registri del controllore SDRAM,	registro di WAIT
;			     e i registri dell'UART per	la seriale RS232.
;			     Inoltre vengono inizializzati i buffer di ricezione e le variabili	di conteggio.
;
----------------------------------------------------------------------------*/
_Init_hw:

    // impostazioni Sdram Vshark
    ustat1 = 907;				// Calculated like p 10-14 in 21065L prelim user's man
    DM(SDRDIV) = ustat1;
    nop;
//	ustat1 = 0xA872A0FF;
	ustat1 = 0xA87298FF;
	/*  Set	up SDRAM control regs
			enable signals
			enable SDCLK1
			512-word page size
			self-refresh enabled
			CAS latency = 2	cycles
			tRAS spec = 3 cycles
			tRP spec = 3 cycles
			power-up option	= precharge, 8 CBR ref,	mod reg	set
			bank select = 0
			buffer = disable
			nro. SDRAM banks = 4 (01)
			start power-up sequence
			Flags 4-5-6-7-8-9-10-11	are outputs (Flag9 per il momento out in futuro	in (21/10/02))
						(pg E69	tech ref)*/
    DM(IOCTL) =	ustat1;
	NOP;

    //imposta il registro di WAIT */
	//banco	0 = 0 Wait states e no ack(00001);
	//banco	1 = 6 Wait e no	ACK (11001);
	//banco	2 = 6 Wait e no	ACK (11001);
	//banco	3 = 2 Wait e no	ACK (01001);
//	ustat1=0x2194E721;
//	ustat1=0x2194C721;
	ustat1=0x2194B721;
//	ustat1=0x2194A721;
	//banco	0 = 0 Wait states e no ack(00001);
	//banco	1 = 6 Wait e no	ACK (11001);
	//banco	2 = 3 Wait e no	ACK (01101);
	//banco	3 = 2 Wait e no	ACK (01001);
    DM(WAIT) = ustat1;

	bit set	mode2 FLG0O;		// imposta linea FLG0 come output
	bit set	mode2 FLG1O;		// imposta linea FLG1 come output
	bit clr	mode2 FLG2O;		// imposta linea FLG2 come input
	bit clr	mode2 FLG3O;		// imposta linea FLG3 come input

    bit	set astat FLG0;			// imposta linea FLG0 alta
    bit	set astat FLG1;			// imposta linea FLG1 alta

	// setta a 1 FLAG 4-5-6-7-8-9-10-11
	R1 = DM(IOSTAT);
	R1 = BSET R1 BY	0;
	R1 = BSET R1 BY	1;
	R1 = BSET R1 BY	2;
	R1 = BSET R1 BY	3;
	R1 = BSET R1 BY	4;
	R1 = BSET R1 BY	5;
	R1 = BSET R1 BY	6;
	R1 = BSET R1 BY	7;
	DM(IOSTAT) = R1;

//	call _Init_motori;
	bit clr	astat FLG0;
	R0 = 0;						// velocita' spindle
	DM(SPD)	= R0;
	DM(RES_CNT) = R0;			// reset contatori encoder

    BIT	clr MODE1 ALUSAT;		// ALU saturation : set.
    BIT	set MODE1 RND32;		// round floating point	data to	32 bits.
	BIT clr	MODE1 TRUNCATE;		// floating point rounding : round to nearest.
	BIT set	MODE1 NESTM;		// Interrupt nesting : enable.
	BIT set	MODE1 CSEL;			// Condition code select : bus master condition.

	/*inizializza buffer circolare CMD per ricezione da PC*/
    R0 = _cmd_fifo;
	DM(_cmd_base_add) = R0;
    DM(_cmd_curr_add) =	R0;
	R0 = @_cmd_fifo;
    DM(cmd_fifo_len) = R0;

	R0 = 0;
	DM(_cnt_stringa_cmd) = R0;
	DM(_cnt_stringa_cmd) = R0;
	DM(_cnt_char_cmd) = R0;
	DM(_flag_fifo_iso) = R0;
	DM(_blocco_ricevuto) = R0;
	DM(_flag_extr) = R0;
	DM(_cage_fifo_in) = R0;
	DM(_cage_fifo_out) = R0;
	
	//Inizializza puntatori a registri IO
	i1 = _reg_in;
	r0 = _SAA_port;
	dm(0,i1) = r0;
	r0 = _INS_port;
	dm(1,i1) = r0;
	r0 = _IAX_port;
	dm(2,i1) = r0;
	r0 = _IAV_port;
	dm(3,i1) = r0;
	r0 = _INA_port;
	dm(4,i1) = r0;
	r0 = _plc_ingressi;
	dm(5,i1) = r0;
	i1 = _reg_out;
	r0 = _OUT1_port;
	dm(0,i1) = r0;
	r0 = _OUTB_port;
	dm(1,i1) = r0;
	r0 = _plc_uscite;
	dm(2,i1) = r0;

	//r0 = 0x7F1B1E40;
	r0 = 0;		//0xFF1B1E3F;
//	DM(_time_counter) = R0;

	bit set	mode1 SRD1H;				// activate alternate register DAG1 4-7
	nop;
	//imposta registri DAG4
	B4 = DM(_cmd_base_add);
	I4 = DM(_cmd_curr_add);
    L4 = DM(cmd_fifo_len);
	M4 = 1;
	bit clr	mode1 SRD1H;				// activate alternate register DAG1 4-7
	nop;

	/*inizializza buffer circolare Rd per trasmissione verso PC*/
	R0 = _Rd_fifo;
	DM(_Rd_base_add)	= R0;
    DM(_Rd_curr_add) = R0;
	DM(_Rd_fifo_pnt) = R0;
	R1 = @_Rd_fifo;
    DM(Rd_fifo_len) = R1;

	R0 = 0x00;
	DM(_cnt_char_Rd) = R0;

	/*impostazioni interrupt IRQ1 per USB */
	BIT CLR	MODE1 IRPTEN;	    // disabilita gli interrupt
    BIT	clr MODE2 IRQ1E;		// Set IRQ1 sul	livello
	//BIT SET IMASK	IRQ1I;		// Set priorità	IRQ1
	BIT set	MODE1 IRPTEN;		// abilita gli interrupt
// -------------------------------------------------------------------------


	bit clr	mode2 TIMEN0;			// disabilita il timer

	R0 = 1;							// cicli duty-cicle
    DM(TPWIDTH0) = R0;

    bit	set mode2 PWMOUT0;			// modalita' pwm

	bit set	mode2 INT_HI0 |	INT_HI1;


//--------------------------------------------------------------------------
// imposta Timer 1 per 35 msec di conteggio

	R0 = 0;
	DM(_kb_cnt) = R0;				// contatore
	DM(_kb_last) = R0;				// temporaneo lettura
	DM(_kb_stato) =	R0;

    bit	clr mode2 TIMEN1;			// disabilita il timer1
    bit	set mode2 PWMOUT1;			// modalita' pwm

	R0 = 1;							// cicli duty-cicle
    DM(TPWIDTH1) = R0;

	bit set	imask TMZHI;			// maschera di int
	bit clr	mode2 INT_HI1;
	bit set	mode2 INT_HI0;
    bit	set mode1 IRPTEN;			// abilitazione	int

	R0 = 2310000;					// 35 msec
	DM(TPERIOD1) = R0;
	bit set	mode2 TIMEN1;			// abilita il timer

lab01:
	R0 = STKY;
	BTST R0	BY 15;					// CNT_EXP1 = 1	?
	if sz jump lab01;				// se no, aspetta

	bit clr	stky 0x8000;			// clear CNT_EXP1
	r1 = r1+1;
	r0 = 100;
	comp(r1,r0);
	if lt jump lab01;

	bit clr	mode2 TIMEN1;

	R0 = 660;									// cicli duty-cicle
    DM(TPWIDTH1) = R0;
	bit set	mode2 TIMEN1;

	// impostazione	registri canale	seriale	1B.
	// registri per	clock in trasmissione e	ricezione.
//	R0 = 0x001B001B;
	r0 = 0x103390;
	DM(TDIV1) = R0;
	// registro di configurazione canale di	trasmissione.
	R0 = 0;
	DM(STCTL1) = R0;
	ustat1 = 0x10364f0;	//0x10064f0   0x364f0 per disabilitare il clock
//	ustat1 = 0x10064f0;
	DM(STCTL1) = ustat1;

	// scrittura registro di controllo dac.
	R0 = 0xD002;
	DM(TX1_B) = R0;
	
	r0 = 0x0000;		// abilitazione usb
	dm(_tx_reset) = r0;
	
	rts;
	nop;
	nop;
	nop;
_Init_hw.END:


//-------------------------------------------------------------------

.ENDSEG;


.SEGMENT/PM	seg_pmco;
//-------------------------------------------------------------------
//
//				funzioni di interrupt del timer0
//
//-------------------------------------------------------------------

timer_int:
	bit clr	imask TMZHI;
	bit set	mode1 SRRFL;	// R7-R0 alternativi
    bit	set mode1 SRRFH;	// R15-R8 alternativi
	nop;
	bit set	mode1 SRD1L;	// DAG1	3-0 alternativi
	bit set	mode1 SRD1H;
	bit set	mode1 SRD2H;	// DAG2	15-12 alternativi
	nop;

	R0 = STKY;
	DM(timer_save_stky) = R0;

	R0 = DM(_time_counter);	// gestione time counter
	R0 = R0+1;
	DM(_time_counter) = R0;

    bit	clr astat FLG0;		// accesso alla	cpld
    
    //DEBUG SET ECR PER VERIFICARE DURATA INTERRUPT
    /*R12 = 0x400;
    DM(OUT1) = R12;*/

// -----------------------------------------------

	//SCRITTURA IMPULSI

	//X+B
	r3 = dm(Pulse_X);
	r0 = dm(Pulse_B);
	r0 = lshift r0 by 6;
	r3 = r0 or r3;
	dm(P1X) = r3;			// scrittura porta asse X + B
	
	//Gestisce diversamente F1TRM da altre macchine, nella versione con bascule motorizzate
	//la CPLD è differente!
	r1 = dm(_csl_asm);
	r2 = CSL_F1TRM;
	comp(r1,r2);
	if eq jump F1TRM;

	//Macchina Standard
	//Y+C
	r3 = dm(Pulse_Y);
	r0 = dm(Pulse_C);
	r0 = lshift r0 by 6;
	r3 = r0 or r3;
	dm(P1Y) = r3;			// scrittura porta asse Y + C
	
	//Z+V
	r3 = dm(Pulse_Z);
	r0 = dm(Pulse_V);
	r0 = lshift r0 by 6;
	r3 = r0 or r3;
	dm(P1Z) = r3;			// scrittura porta asse Z + V
	
	//A+W
	r3 = dm(Pulse_A);
	r0 = dm(Pulse_W);
	r0 = lshift r0 by 6;
	r3 = r0 or r3;
	dm(P1K) = r3;			// scrittura porta asse A + W
	
	jump END_WRITE_PULSES;
	
F1TRM:

	//Macchina TRS + bascule motorizzate
	//Y+V
	r3 = dm(Pulse_Y);
	r0 = dm(Pulse_V);
	r0 = lshift r0 by 6;
	r3 = r0 or r3;
	dm(P1Y) = r3;			// scrittura porta asse Y + C
	
	//Z+W
	r3 = dm(Pulse_Z);
	r0 = dm(Pulse_W);
	r0 = lshift r0 by 6;
	r3 = r0 or r3;
	dm(P1Z) = r3;			// scrittura porta asse Z + V
	
	//A
	r3 = dm(Pulse_A);
	dm(P1K) = r3;			// scrittura porta asse A + W

END_WRITE_PULSES:
	
	r3 = 0;
	dm(Pulse_X) = r3;
	dm(Pulse_Y) = r3;
	dm(Pulse_Z) = r3;
	dm(Pulse_A) = r3;
	dm(Pulse_B) = r3;
	dm(Pulse_C) = r3;
	dm(Pulse_V) = r3;
	dm(Pulse_W) = r3;
	
	dm(_DeltaX) = r3;
	dm(_DeltaY) = r3;

// -----------------------------------------------

    R12	= dm(_OUT1_port);	// scrittura porta OUT1
    DM(OUT1) = R12;
	
	R12 = dm(_OUTB_port);	// scrittura porta OUTB
	R0 = dm(_tx_reset);		// per abilitare usb
	R12 = R12 or R0;
	DM(OUTB) = R12;

// ----------------------------------------------- 20/08/2019 COPIATA DA C14 gestione SAT

	r0 = dm(_sat_ic);		// asse A satinatrice
	r0 = pass r0;
	if eq jump sat01;
	
	r1 = dm(_sat_timer);
	r1 = pass r1;
	if eq jump sat05;
	r1 = r1-1;
	dm(_sat_timer) = r1;
	jump sat02;
	
sat05:
	r1 = dm(_sat_ivr);
	comp(r1,r0);
	if eq jump sat02;		// a regime
	if lt jump sat03;		// a decelerare	

	r0 = r0+1;				// accelera
	jump sat04;
	
sat03:
	r0 = r0-1;				// decelera
sat04:	
	dm(_sat_ic)= r0;	
	r1 = 20;
	dm(_sat_timer)= r1;

sat02:	
	r1 = dm(_sat_sum);
	r0 = r0+r1;
	dm(_sat_sum)= r0;
	r1 = 256;
	comp(r0,r1);
	if lt jump sat01;
	
	r0 = dm(_sat_sum);
	r1 = 0x00ff;
	r0 = r0 and r1;
	dm(_sat_sum)= r0;
	
	i2 = _Vx + AVL*4;
	r3 = 0x03;				// abilitazione + dir
	r0 = dm(v_Dr, i2);		// direzione asse
	r1 = r0 * r1 (SSI);		// dir movimento
	r1 = pass r1;
	if lt r3=r3-1;			// cambia dir

	r2 = 0x05;				// 5 impulsi
	r2 = LSHIFT r2 BY 3;	
	r3 = r2 or r3;
	
	dm(Pulse_B) = r3;
sat01:

// -----------------------------------------------

	I4 = INS;				// lettura porta INS
	r0 = DM(0,I4);
	DM(_INS_port) =	r0;

	I4 = IAX;				// lettura porta IAX
	r0 = DM(0,I4);
	DM(_IAX_port) =	r0;

	I4 = INA;				// lettura porta INA
	r0 = DM(0,I4);
	DM(_INA_port) =	r0;

	I4 = SAA;				// lettura porta SAA
	r0 = DM(0,I4);
	DM(_SAA_port) =	r0;

	I4 = IAV;				// lettura porta IAV
	r0 = DM(0,I4);
	DM(_IAV_port) =	r0;

	I4 = EN_XY;				// lettura encoder XY
	r0 = DM(0,I4);
	DM(_EN_XY_port)	= r0;

	I4 = EN_ZK;				// lettura encoder ZK
	r0 = DM(0,I4);
	DM(_EN_ZK_port)	= r0;

	I4 = EN_HL;				// lettura encoder HL
	r0 = DM(0,I4);
	DM(_EN_HL_port)	= r0;

	bit set	astat FLG0;

	call Agg_Pos_Encoder;
	
		
	//-----------------------------------------------------
	//
	//	    CONTROLLO ALLARMI VELOCI
	//
	//-----------------------------------------------------
	
	r1 = dm(_probe3d_attivo);
	btst r1 by 1;
	if sz jump lb_alm_next1;
	//Controlla attivazione sgn probe3D
	
	r1 = dm(_INS_port);			// read porta sensori
	btst r1 by SENSZDW;// sensore attivo?
	if not sz jump lb_alm_next1;// no: continua
	//Sensore attivo! Allarme!
	r1 = msg_integrita_probe3d;
	dm(_Fault)=r1;
	jump lb_alm_stop;
	
	
lb_alm_stop:
	//Annullo esecuzione corrente!
	r1 = _exit_int;
	dm(_IntFA) = r1;
	jump lb_alm_end;
	
lb_alm_next1:
lb_alm_end:

	M12 = 0;
	I12 = DM(_IntFA);		// jump	alla funzione attiva
	jump(M12,I12);

_exit_int:

//Gestione Fuzione ausiliaria
	r0 = DM(_IntFA2);
	r0 = pass r0;
	if eq jump _exit_aux;
	M12 = 0;
	I12 = DM(_IntFA2);
	call(M12,I12);
	
_exit_aux:
	
	call _Ciclo_FSB;		// lettura/scrittura porte GSB
	call Read_Usb_Run;
	
//Gestione comunicazione modbus
	r0 = dm(_nio_asm);
	r0 = pass r0;
	if eq jump NO_PLC;
	call Modbus_RX;
	call Modbus_TX;
NO_PLC:
	
//Gestione filtro vibrazioni
	
/*
	r0 = dm(_opt_asm);
	r1 = opt_GB;
	r0 = r0 and r1;
	if ne call _GB_filtra;
	*/
	
	//DEBUG CLR ECR PER VERIFICARE DURATA INTERRUPT
    /*R12 = 0;
    DM(OUT1) = R12;
	bit set	astat FLG0;*/
	
//Fine interrupt
    R0 = DM(timer_save_stky);
    STKY = R0;

	bit clr	mode1 SRD1L;
	bit clr	mode1 SRD1H;
	bit clr	mode1 SRD2H;
	bit clr	mode1 SRRFL;	// restore register
    bit	clr mode1 SRRFH;
	nop;

	bit set	imask TMZHI;
	rti;
	nop;
	nop;
	nop;
timer_int.END:
_exit_int.END:
_exit_aux.END:




//R0 	<= risposta
//R4 	=> value
_AsmRound:
	BIT clr	MODE1 TRUNCATE;		//round to nearest.
	R0 = FIX F4;
	leaf_exit;
	nop;
	nop;
	nop;
_AsmRound.END:


//------------------------------------------------
.ENDSEG;  // End of segment seg_pmco.



