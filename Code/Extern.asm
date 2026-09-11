//
// variabili asm

// A -----------------------

.extern	_addr_flash, _encoders_status, _angle_rad;

// B -----------------------

.extern	_blocco_ricevuto;

// C -----------------------

.extern _Ciclo_FSB,_cmd_base_add, _cmd_curr_add, cmd_fifo_len, _cmd_fifo,
		_cnt_char_Rd, _cnt_lcd, _cnt_stringa_cmd, _cnt_char_cmd, _cnt_char_str, _cst_timer;
.extern	_cpos_b,_VCL_b,_Vmax_b,_Flag_b,_Acc_b;		
.extern	_cpos_c,_VCL_c,_Vmax_c,_Flag_c,_Acc_c,_clivelli_int_c,_clivelli_dec_c;	
.extern	_cpos_v,_VCL_v,_Vmax_v,_Flag_v,_Acc_v,_clivelli_int_v,_clivelli_dec_v;	
.extern	_cpos_w,_VCL_w,_Vmax_w,_Flag_w,_Acc_w;
.extern _csl_asm;
.extern	_cage_fifo_in,_cage_fifo_out,_cage_delay,_cage_pos_allarme;

// D -----------------------
.extern _Df_min, _Df_min_cr;
.extern	_DelX, _DelY, _DelZ, _DirX, _DirY, _DirZ;
	
// E -----------------------
.extern _exit_int, _ERASE_CHIP,
		_EN_HL_port, _EN_XY_port, _EN_ZK_port,_arresta_movimento,_acc_arresto,_IntFA2,_exit_aux,_foo;

// F -----------------------
.extern _fb, _flag_extr, _flag_fifo_iso, _flag_move, _flag_host, _flag_run_int, _flash_prg, _flash_write,  _flash_tmp,
		_Fix_velocita_riferimento,_Fxi_velocita_riferimento,_Fix_spazio_riferimento,
		_Fxi_spazio_riferimento,_vettore_inizio_arresto,_Fault,_flag_auxrun_int,
		_flag_arresto_sequenza,_flag_check_preset;
// I -----------------------
.extern _icf,_icv,_icc, _index_lcd, _IAV_port, _IAX_port, _INA_port, _INS_port;

// J -----------------------
.extern _Jog_Vl, _Jog_preset_end, _Jog_int;

// K -----------------------
.extern _kb_cnt, _kb_last, _kb_stato;

// M -----------------------
.extern _main, _memaddx, _memaddy, _savereg;
.extern	map_base_add, _map_curr_add, map_len, map_flag, map_pnt;

// N -----------------------
.extern _nroriga_lcd,_nio_asm;

// O -----------------------
.extern _old_status, _OUT1_port, _OUTB_port,_opt_asm;

// P -----------------------
.extern _Percent, _pos_corrente_mm_cage,_pos_corrente_cage,_pos_intermedia_cage,_plc_uscite,_plc_ingressi,
		Pulse_X, Pulse_Y, Pulse_Z, Pulse_A, Pulse_B, Pulse_C, Pulse_V, Pulse_W;

// R -----------------------
.extern _Rd_base_add, _Rd_curr_add, Rd_fifo_len, _Rd_fifo_pnt, _Rd_fifo,
		Read_Usb_Run, _Run_end;
.extern _request;
.extern _reg_in,_reg_out,_reference_io;
.extern read_io;
// S -----------------------
.extern	_SAA_port, _scrivi_lcd, _status;
.extern	_sat_ic, _sat_ivr, _sat_timer, _sat_sum;
.extern	_probe3d_attivo;
// T -----------------------
.extern	_time_counter, _IntFA, _tx_reset;

// U -----------------------
.extern _usb_buf;

// V -----------------------
.extern _Vs, _Vx, _V_nro, _V_addr, _vmm, _vect_addr, _vect_start_addr,
		_vxi, _vxr, _vzi, _vzr, _vlx, _vlz, _vin, _vlh, _vcf, _vmf;

// X -----------------------		
.extern	_Xvs1, _Xvs2, _Xvs3, _Xvs4, _Xppr;

// Y -----------------------	
.extern	_Yvs1, _Yvs2, _Yvs3, _Yvs4, _Yppr;
		
.extern _SwapData,_VariabileUno,_StatoFiltri,_ConstantiFiltri,_DeltaX,_DeltaY;

.extern _runOpt;	//Opzioni di esecuzione Run

.extern _calReadData,_calReadDataIndex,_calReadDataSize,_calReadDataTime;
.extern _calData,_calDataIndex,_calDataWritten;
.extern _calDataFunction;
.extern UpdateCalReadData;
.extern _calDataMin;
.extern _calDataMax;
.extern _lim_sup_jog,_lim_inf_jog,_lim_jog_flag;

// eof

