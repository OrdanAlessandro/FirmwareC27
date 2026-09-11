//-------------------------------------------------------------------
//
//	funzioni di I/O USB Versione FT8U245BM
//
//-------------------------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"

.GLOBAL Read_Usb_Run;


/* ---------------------------------------------------------------------------
;  Nome routine:             Read_Usb_Run
;  Chiamata da:              interrupt timer1
;  Descrizione routine:      Routine chiamata in int. timer 1.
;							 legge i caratteri da FT8U245BM e li scrive in cmd_fifo.

----------------------------------------------------------------------------*/
.SEGMENT/PM seg_pmco;

Read_Usb_Run:

	//Controllo se vi sono caratteri da decrementare per effetto
	//della routine Leggi_stringa.
	R0 = DM(_flag_extr);
	r0 = pass r0;
	if eq jump cmd_ctrl;
	R0 = DM(_cnt_char_str);
	R1 = DM(_cnt_char_cmd);
	R1 = R1 - R0;
	DM(_cnt_char_cmd) = R1;
	R0 = DM(_cnt_stringa_cmd);	// decremento n° righe ricevute.
	R0 = R0 - 1;
	DM(_cnt_stringa_cmd) = R0;
	R0 = 0;
	DM(_flag_extr) = R0;

cmd_ctrl:
    R0 = L_CMD_B;				// Controllo riempimento fifo
	R1 = DM(_cnt_char_cmd);
	comp(R1,R0);
	if ge jump end_wr_run; 	 	// se n° caratteri ricevuti > L_CMD_B allora esci

wr_cmd_run:
	bit tst astat FLG2;			// dato presente?
	if not tf jump end_wr_run;	// no

	R0 = DM(USBRD);				// legge dato

	R0 = FEXT R0 BY 0:8;		// filtro primi 8 bit
	r0 = pass r0;				// ignora carattere nullo
	if eq jump no_str_run;

	B4 = DM(_cmd_base_add);		// pnt a fifo cmd
	I4 = DM(_cmd_curr_add);
    L4 = DM(cmd_fifo_len);
	M4 = 1;

    DM(I4,1) = R0;				// salva dato ricevuto in cmd_fifo
	DM(_cmd_curr_add) = I4;		// aggiorna pnt fifo

	R1 = DM(_cnt_char_cmd);		// incrementa n.ro caratteri ricevuti
	R1 = R1 + 1;
	DM(_cnt_char_cmd) = R1;

	R1 = 0xD;					// controllo se R0 = 0xD => incremento n° stringhe
	comp(R0,R1);
	if ne jump no_str_run;
    R1 = DM(_cnt_stringa_cmd);
	R1 = R1 + 1;				// incrementa n.ro stringhe
	DM(_cnt_stringa_cmd) = R1;

no_str_run:
/*
	R0 = DM(_Df_min_cr);		// controllo cnt_int
	R1 = DM(_cnt_int);
	comp(R1,R0);
	if le jump Rd_cycle;
	R0 = 1;
	DM(_blocco_ricevuto) = R0;
	R0 = 0;
	DM(_cnt_int) = R0;
*/
end_wr_run:

// --- Write_Usb

Rd_cycle:
	r0 = dm(_Rd_fifo_pnt);		// caratteri da trasmettere?
	r2 = DM(_Rd_curr_add);
	comp(r0, r2);
	if eq jump end_Rdi;			// no, esci

	B4 = DM(_Rd_base_add);
	I4 = DM(_Rd_curr_add);
    L4 = DM(Rd_fifo_len);
    R1 = n_byte_tx;				// init cnt cicli

Rd_cyclei:
	bit tst astat FLG3;			// test se flag3 = 1 allora DSP scrive in FT245BM (DSP --> FT245BM)
	if not tf jump end_Rdi;

	R2 = DM(I4,1);				// legge dato da fifo RD_fifo puntato da Rd_curr_add
	DM(USBWR) = R2;				// scrive dato verso FT245BM

	DM(_Rd_curr_add) = I4;		// aggiorna Rd_curr_add
	r2 = i4;
	comp(r0, r2);				// fine tx?
	if eq jump end_Rdi;			// si

	R1 = R1 - 1;				// aggiorna cnt cicli
	if ne jump Rd_cyclei;

end_Rdi:
	rts;
	nop;
	nop;
	nop;
Read_Usb_Run.END:


.ENDSEG;

//--- eof

