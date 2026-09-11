//-------------------------------------------------------------------
//	CN_Data.asm
//-------------------------------------------------------------------

#include "Bolina.h"
#include "Define.h"

//-------------------------------------------------------------------
//	Memoria interna DSP
//-------------------------------------------------------------------

.SEGMENT/DM seg_dmda1;		


// A -----------------------

.var	_addr_flash, _encoders_status;
.global	_addr_flash, _encoders_status;

.var 	_acc_arresto,_arresta_movimento;
.global _acc_arresto,_arresta_movimento;

.var _IntFA2;
.global _IntFA2;

// B -----------------------

.var	_blocco_ricevuto;
.global	_blocco_ricevuto;

// C -----------------------

.VAR	_cmd_base_add, _cmd_curr_add, cmd_fifo_len,
		_cnt_char_Rd, _cnt_lcd, _cnt_stringa_cmd, _cnt_char_cmd, _cnt_char_str, _cst_timer;
.GLOBAL _cmd_base_add, _cmd_curr_add, cmd_fifo_len,
		_cnt_char_Rd, _cnt_lcd, _cnt_stringa_cmd, _cnt_char_cmd, _cnt_char_str, _cst_timer;

// D -----------------------
.VAR 	_Df_min, _Df_min_cr;
.GLOBAL _Df_min, _Df_min_cr;
		
.VAR 	_DelX, _DelY, _DelZ, _DirX, _DirY, _DirZ;
.GLOBAL _DelX, _DelY, _DelZ, _DirX, _DirY, _DirZ;
// E -----------------------


// F -----------------------
.var 	_flag_run_int,_flag_check_preset, 		// flag di vettore in esecuzione
		_flag_extr, _flag_move, _flag_host, _flash_prg, _flash_write,  _flash_tmp, _flash_error;
.global _flag_run_int,_flag_check_preset,
		 _flag_extr, _flag_move, _flag_host, _flash_prg, _flash_write,_flash_tmp, _flash_error;

// I -----------------------
.var 	_icf,				// indice corrente fresa
		_index_lcd,
		_icb,				// indice corrente b start
		_icc,				// indice corrente c start
		_icv,				// indice corrente v start
		_icw,				// indice corrente w start
		_IntFA;				// interrupt function address
.global _icf, _index_lcd, _icw, _icb, _icc, _icv, _IntFA;

// J -----------------------
.var 	_Jog_Vl;
.global _Jog_Vl;


// M -----------------------
.VAR	map_base_add, _map_curr_add, map_len, map_flag, map_pnt;

.GLOBAL map_base_add, _map_curr_add, map_len, map_flag, map_pnt;


// N -----------------------
.var 	_nroriga_lcd;
.global _nroriga_lcd;

// O -----------------------

// P -----------------------
.var 	_Percent,
		Pulse_X, Pulse_Y, Pulse_Z, Pulse_A, Pulse_B, Pulse_C,Pulse_V,Pulse_W;
		
.global _Percent,
		Pulse_X, Pulse_Y, Pulse_Z, Pulse_A, Pulse_B, Pulse_C,Pulse_V,Pulse_W;

// R -----------------------
.var 	_Rd_base_add, _Rd_curr_add, Rd_fifo_len, _Rd_fifo_pnt;
.global _Rd_base_add, _Rd_curr_add, Rd_fifo_len, _Rd_fifo_pnt;

.var 	_reg_in[NUM_IN_REG],_reg_out[NUM_OUT_REG];
.global _reg_in,_reg_out;

// S -----------------------
.var	_scrivi_lcd, _status;
.global	_scrivi_lcd, _status;

.var	_sat_ic, 			// indice corrente satinatrice
		_sat_ivr,			// indice velocità richiesta satinatrice
		_sat_timer,			// timer
		_sat_sum;			// sommatore

.global	_sat_ic, _sat_ivr, _sat_timer, _sat_sum;

// T -----------------------
.var	_time_counter, _tx_reset;
.global	_time_counter, _tx_reset;

// U -----------------------


// V -----------------------
.VAR 	_V_nro, _V_addr, _vmm,
		_vect_addr,			// indirizzo vettore in esecuzione
	 	_vect_start_addr;	// indirizzo inizio fifo vettori

		
.GLOBAL _V_nro, _V_addr, _vmm, _vect_addr, _vect_start_addr;

// X -----------------------


// Y -----------------------

.VAR    _lim_inf_jog,_lim_sup_jog,_lim_jog_flag;
.GLOBAL _lim_inf_jog,_lim_sup_jog,_lim_jog_flag;


.ENDSEG;

//-------------------------------------------------------------------
//	Memoria esterna Sdram
//-------------------------------------------------------------------

.SEGMENT/DM dm_sdram; 


// O -----------------------
.var 	_old_status;
.global _old_status;


// U -----------------------
.var 	_usb_buf[SIZEOF_USB_BUF];
.global _usb_buf;


.VAR	_dati_lcd[20], _cmd_lcd[20];
.GLOBAL	_dati_lcd, _cmd_lcd;



// B come mandrino
.var	_cpos_b,		// contatore livelli
		_VCL_b,		// velocità in livelli x ciclo
		_Vmax_b,		// velocità max in livelli
		_Flag_b,
		_Acc_b;

.global	_cpos_b,_VCL_b,_Vmax_b,_Flag_b,_Acc_b;	

// C come mandrino
.var	_cpos_c,		// contatore livelli
		_VCL_c,		// velocità in livelli x ciclo
		_Vmax_c,		// velocità max in livelli
		_Flag_c,
		_Acc_c,
		_clivelli_int_c,
		_clivelli_dec_c;	//Posizione nel giro in livelli;

.global	_cpos_c,_VCL_c,_Vmax_c,_Flag_c,_Acc_c,_clivelli_int_c,_clivelli_dec_c;	

// V come mandrino
.var	_cpos_v,		// contatore livelli
		_VCL_v,		// velocità in livelli x ciclo
		_Vmax_v,		// velocità max in livelli
		_Flag_v,
		_Acc_v,
		_clivelli_int_v,
		_clivelli_dec_v;	//Posizione nel giro in livelli

.global	_cpos_v,_VCL_v,_Vmax_v,_Flag_v,_Acc_v,_clivelli_int_v,_clivelli_dec_v;	

		
// B come mandrino
.var	_cpos_w,		// contatore livelli
		_VCL_w,		// velocità in livelli x ciclo
		_Vmax_w,		// velocità max in livelli
		_Flag_w,
		_Acc_w;
		
.global	_cpos_w,_VCL_w,_Vmax_w,_Flag_w,_Acc_w;	

.ENDSEG;

// ----------------------------------------------------------------------

.SECTION/DM/NO_INIT usb_rd;

.VAR _Rd_fifo[L_RD];	// fifo	trasmissione a EZUSB
.GLOBAL	_Rd_fifo;

.ENDSEG;

// ----------------------------------------------------------------------

.SECTION/DM/NO_INIT usb_wr;

.VAR _cmd_fifo[L_CMD];	// fifo	ricezione da EZUSB
.GLOBAL	_cmd_fifo;

.ENDSEG;

// ----------------------------------------------------------------------

.SECTION/DM/NO_INIT  seg_iso;

.VAR _iso_fifo[L_ISO];	// fifo	ricezione caratteri codice ISO
.GLOBAL	_iso_fifo;

.ENDSEG;

// ----------------------------------------------------------------------

.SECTION/DM/NO_INIT  seg_vect;

.VAR _iso_prg[SPAZIOXPGR];		// sottoprogrammi
.VAR _reference_io[SPAZIOXREF];	// reference io
.VAR _SqV[10*sizeofvect];		// vettori di esecuzione

.GLOBAL	_iso_prg;
.GLOBAL	_reference_io;
.GLOBAL	_SqV;

.ENDSEG;



