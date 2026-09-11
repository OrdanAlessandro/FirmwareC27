#ifndef EXTERN_H
#define EXTERN_H

#include "Structure.h"
#include "Subprogram.h"
#include "..\Utility\V3.h"
#include "..\Utility\V9.h"
#include "..\Utility\Matrix.h"

//-----------------------------------------------------------------
//
//	Extern.h
//

// [posizioni iniziali] ------------------------------


extern float	xpi;
extern float	ypi;
extern float	zpi;
extern float	api;
extern float	bpi;
extern float	cpi;

extern float	xpi_R;
extern float	ypi_R;
extern float	zpi_R;
extern float	api_R;
extern float	bpi_R;
extern float	cpi_R;


// [Configurazione assi] -------------------------------


extern	CFG_ASSI cfg_ax[];
extern	CFG_ASSI cfg_ax_R[];


// [posizioni iniziali predefinite] ------------------


extern POSG	G54[];
extern	POSG	G54_R[];


// [preset utensile] ---------------------------------


extern int		opp;
extern float	asp;		// altezza sensore di preset
extern float	xsp;		// posizione XY del Sensore di Preset
extern float	ysp;
extern float	zsp;		// limite abbassamento Z in rapido
extern float	zes;		// z escursione
extern float	zpr;		// z profondita'
extern float	zam;		// z spessore materiale
extern float	Ram;		// riferimento spessore materiale
extern float	ppA;		// posizione di preset asse A
extern float	ppB;		// posizione di preset asse B
extern float	tpu;		// tolleranza preset utensile

extern int		opp_R;
extern float	asp_R;
extern float	xsp_R;
extern float	ysp_R;
extern float	zsp_R;
extern float	zes_R;
extern float	zpr_R;
extern float	zam_R;
extern float	Ram_R;
extern float	ppA_R;
extern float	ppB_R;
extern float	tpu_R;


// [velocita'] ---------------------------------------


extern float	vxr;	// velocita' xy in rapido mm/sec
extern float	vxi;	// velocita' xy in incisione mm/sec
extern float	vzr;	// velocita' z in rapido mm/sec
extern float	vzi;	// velocita' z in incisione mm/sec

extern float	vxr_R;
extern float	vxi_R;
extern float	vzr_R;
extern float	vzi_R;


// [fresa] -------------------------------------------


extern int 	raf;	// ritardo avvio fresa sec
extern int 	vcf;	// velocita' corrente fresa rpm
extern int 	vmf;	// velocita' massima fresa rpm
extern int 	neb;	// abilita nebulizzatore

extern int 	raf_R;
extern int 	vcf_R;
extern int 	vmf_R;
extern int 	neb_R;


// [setup] -----------------------------------------


extern int 	opt;	// opzioni
extern int 	lng;	// lingua
extern int 	acs;	// accessori
extern int 	cgm;	// configura gruppo mandrino
extern int	cmu;	// configura magazzino utensile
extern int 	csl;	// configura sistema luxottica
extern int	csl_asm;
extern int 	cgd;	// configura gruppo diamantatrice

extern int 	opt_R;
extern int 	lng_R;
extern int 	acs_R;
extern int 	cgm_R;
extern int	cmu_R;
extern int 	csl_R;
extern int 	cgd_R;


// [multi mandrino] ----------------------------------


extern	MULTI_MANDRINO	MMandrino[];
extern	MULTI_MANDRINO	MMandrino_R[];


// [multi incisione] ---------------------------------


extern int		cma;	// conteggio multi incisioni abilitato
extern int		cmi;	// contatore di incisioni in multi
extern int 		nmi;	// numero totale di incisioni in multi
extern int 		rdp;	// richiesta di pausa

extern float	pxp;	// posizione xyz di pausa
extern float	pyp;
extern float	pzp;

extern int		cma_R;	// conteggio multi incisioni abilitato
extern int		cmi_R;	// contatore di incisioni in multi
extern int 		nmi_R;	// numero totale di incisioni in multi
extern int 		rdp_R;	// richiesta di pausa

extern float	pxp_R;	// posizione xyz di pausa
extern float	pyp_R;
extern float	pzp_R;


// [ripetizioni] -------------------------------------


extern int		rpa;	// ripetizioni sul piano abilitato
extern int 		nrx;	// n.ro ripetizioni in X
extern int 		nry;	// n.ro ripetizioni in Y
extern int 		nrz;	// n.ro ripetizioni in Z

extern float	rdx;	// distanza ripetizioni in X
extern float	rdy;	// distanza ripetizioni in Y
extern float	rdz;	// distanza ripetizioni in Z
extern float	qzs;	// quota Z di sicurezza

extern int		rpa_R;
extern int 		nrx_R;
extern int 		nry_R;
extern int 		nrz_R;

extern float	rdx_R;
extern float	rdy_R;
extern float	rdz_R;
extern float	qzs_R;


// [Cambio Utensile] ---------------------------------


extern int		ntc;	// numero di torretta corrente
extern int		dcl;	// delay on clamp in millisec
extern int		sdc;	// stato del cono
extern int		acu;	// abilita cu

extern float	zdp;	// quota Z di deposito
extern float	zpl;	// quota Z di prelievo
extern float	zsv;	// quota Z di svincolo
extern float	pcA;	// pos asse A x cambio utensile
extern float	pcB;	// pos asse B x cambio utensile

extern TORRETTA Mag_Utensili[];

extern int		ntc_R;
extern int		dcl_R;
extern int		sdc_R;
extern int		acu_R;

extern float	zdp_R;
extern float	zpl_R;
extern float	zsv_R;
extern float	pcA_R;
extern float	pcB_R;

extern TORRETTA Mag_Utensili_R[];


// [Allarmi] -----------------------------------------


extern int		cka;	// controllo allarmi
extern int		saz;	// stato allarmi
extern int		maz;	// maschera allarmi

extern int		cka_R;
extern int		saz_R;
extern int		maz_R;


// [Assi di rotazione] -------------------------------


extern int		aar;	// Abilita Assi di Rotazione
extern int		sABC;	// Assegnazione IV asse=B

extern float	sgA;	// Segno IV Asse=+
extern float	sgB;	// Segno V Asse=+
extern float	sgC;	// Segno VI Asse=+
extern float	p0A;	// posizione 0 del IV asse
extern float	p0B;	// posizione 0 del V asse
extern float	p0C;	// posizione 0 del VI asse

extern float	cxa;	// centro asse A valore x
extern float	cya;	// centro asse A valore y
extern float	cza;	// centro asse A valore Z

extern int		aar_R;
extern int		sABC_R;

extern float	sgA_R;
extern float	sgB_R;
extern float	sgC_R;
extern float	p0A_R;
extern float	p0B_R;
extern float	p0C_R;

extern float	cxa_R;
extern float	cya_R;
extern float	cza_R;


// [Stato out Port] ------------------------------------


extern	int		rout1;
extern	int		rout2;

extern	int		rout1_R;
extern	int		Rout2_R;

extern 	int 	rpl;


// [Tavola rotante] ------------------------------------


extern	int		Dly1;
extern 	int		Dly2;
extern 	int		Dly3;

extern	int		Dly1_R;
extern	int		Dly2_R;
extern	int		Dly3_R;


// [Diamantatrice] -------------------------------------


extern	float	oxd;		// offset xy dia
extern	float	oyd;
extern	float	rgd;		// raggio
extern	float	od1;		// offset utensile dia
extern	float	od2;
extern	float	od3;
extern	float	pd1;		// preset multi utensile
extern	float	pd2;
extern	float	pd3;
extern	float	pdz;
extern	float	psx;		// pos di sgancio xzc
extern	float	psy;
extern	float	psz;
extern	float	psa;
extern	float	psb;
extern	float	psc;
extern	int 	nud;

extern	float	oxd_R;
extern	float	oyd_R;
extern	float	rgd_R;
extern	float	od1_R;
extern	float	od2_R;
extern	float	od3_R;
extern	float	pd1_R;
extern	float	pd2_R;
extern	float	pd3_R;
extern	float	pdz_R;
extern	float	psx_R;
extern	float	psy_R;
extern	float	psz_R;
extern	float	psa_R;
extern	float	psb_R;
extern	float	psc_R;
extern	int	nud_R;


// [Time] ----------------------------------------------


extern	int 	TTM;	// tempo totale macchina
extern	int 	TTM_R;


// [Cambio Utensile] ---------------------------------


extern	int		frA;	// flag rotazione asse A
extern	int		frB;	// flag rotazione asse B

extern int		frA_R;
extern int		frB_R;


// [altri preset utensile] ---------------------------


extern	float	mdz;	// massima discesa Z
extern	float	mdz_R;


// [carica anelli] -------------------------------------


extern	float	CA_poslav_X;
extern	float	CA_poslav_Y;
extern	float	CA_poslav_Z;
extern	float	CA_poslav_A;
extern	float	CA_poslav_C;
extern	float	CA_pospre_X;
extern	float	CA_pospre_Y;
extern	float	CA_pospre_Z;
extern	float	CA_pospre_A;
extern	float	CA_pospre_C;
extern	float	CA_posdep_X;
extern	float	CA_posdep_Y;
extern	float	CA_posdep_Z;
extern	float	CA_posdep_A;
extern	float	CA_posdep_C;

extern	float	CA_poslav_X_R;
extern	float	CA_poslav_Y_R;
extern	float	CA_poslav_Z_R;
extern	float	CA_poslav_A_R;
extern	float	CA_poslav_C_R;
extern	float	CA_pospre_X_R;
extern	float	CA_pospre_Y_R;
extern	float	CA_pospre_Z_R;
extern	float	CA_pospre_A_R;
extern	float	CA_pospre_C_R;
extern	float	CA_posdep_X_R;
extern	float	CA_posdep_Y_R;
extern	float	CA_posdep_Z_R;
extern	float	CA_posdep_A_R;
extern	float	CA_posdep_C_R;


// [tastatore] -------------------------------------


extern	int		probe_flag;
extern	int		probe_addr;
extern	float	probe_X;
extern	float	probe_Y;
extern	float	probe_Z;
extern	float	probe_zrapido;
extern	float	probe_zlimite;
extern	float	probe_zsic;
extern	float	probe_tolleranza_ricerca_centro;
extern 	float 	probe_massima_ricerca;
extern	DAA		daa_data[4];

extern	int		probe_flag_R;
extern	int		probe_addr_R;
extern	float	probe_X_R;
extern	float	probe_Y_R;
extern	float	probe_Z_R;
extern	float	probe_zrapido_R;
extern	float	probe_zlimite_R;
extern	float	probe_zsic_R;
extern	float	probe_tolleranza_ricerca_centro_R;
extern 	float 	probe_massima_ricerca_R;
extern	DAA		daa_data_R[4];


// [Satinatrice] ---------------------------------------


extern	float	satin_X;
extern	float	satin_Y;
extern	float	satin_Z20;
extern	float	satin_Z21;
extern	float	satin_Z22;
extern	float	satin_Z23;

extern	float	satin_X_R;
extern	float	satin_Y_R;
extern	float	satin_Z20_R;
extern	float	satin_Z21_R;
extern	float	satin_Z22_R;
extern	float	satin_Z23_R;


// [mappatura renishaw] -------------------------------


extern	int	Map_enable;		// mappatura abilitata = 0xaa

extern	long double ra;		// Risoluzione esplosione G1,G2,G3 [mm]

extern	long double esx;	// Errore scala X [ppm]
extern	long double esy;	// Errore scala Y [ppm]
extern	long double esz;	// Errore scala Z [ppm]

extern	long double cos_eo_xy;	// Seno e coseno dell'errore di ortogonalità
extern	long double sin_eo_xy;
extern	long double sin_eo_xz;
extern	long double cos_eo_xz;
extern	long double sin_eo_yz;
extern	long double cos_eo_yz;

extern	CIRCLE c_erx_xy;	// Arco di correzione linearità asse X piano XY
extern	CIRCLE c_ery_xy;	// Arco di correzione linearità asse Y piano XY
extern	CIRCLE c_erx_xz;	// Arco di correzione linearità asse X piano XZ
extern	CIRCLE c_erz_xz;	// Arco di correzione linearità asse Z piano XZ
extern	CIRCLE c_ery_yz;	// Arco di correzione linearità asse Y piano YZ
extern	CIRCLE c_erz_yz;	// Arco di correzione linearità asse Z piano YZ

extern	int	Map_enable_R;
extern	long double ra_R;

extern	long double esx_R;
extern	long double esy_R;
extern	long double esz_R;

extern	long double cos_eo_xy_R;
extern	long double sin_eo_xy_R;
extern	long double sin_eo_xz_R;
extern	long double cos_eo_xz_R;
extern	long double sin_eo_yz_R;
extern	long double cos_eo_yz_R;

extern	CIRCLE c_erx_xy_R;
extern	CIRCLE c_ery_xy_R;
extern	CIRCLE c_erx_xz_R;
extern	CIRCLE c_erz_xz_R;
extern	CIRCLE c_ery_yz_R;
extern	CIRCLE c_erz_yz_R;


// [Assi di rotazione] -------------------------------


extern float	sgV;	// segno asse V
extern float	p0V;	// pos asse V
extern float	sgW;	// segno asse W
extern float	p0W;	// pos asse W

extern float	sgV_R;
extern float	p0V_R;
extern float	sgW_R;
extern float	p0W_R;

extern int 		cksumm;
extern int 		cksumm_R;


// [sensore a forcella] -------------------------------


extern float	sf_xpos;	
extern float	sf_ypos;
extern float	sf_apos;
extern float	sf_bpos;
extern float	sf_cpos;
extern float	sf_discesaZ;
extern float	sf_spessore;
extern float	sf_offset;
extern int		sf_dly;


extern float	sf_xpos_R;	
extern float	sf_ypos_R;
extern float	sf_apos_R;
extern float	sf_bpos_R;
extern float	sf_cpos_R;
extern float	sf_discesaZ_R;
extern float	sf_spessore_R;
extern float	sf_offset_R;
extern int		sf_dly_R;

extern int		nmt;			// n.ro massimo torrette
extern int		nmt_R;

extern float	pos_carico_A;
extern float	pos_carico_B;

extern float 	pos_carico_A_R;
extern float 	pos_carico_B_R;

extern CFG_VEL	cfg_vR,cfg_v;

extern	int		cage_axis, cage_axis_R;
extern	float	cage_X, cage_Y, cage_Z, cage_zrapido, cage_zlimite,cage_delay,cage_delay_R;
extern	float	cage_X_R, cage_Y_R, cage_Z_R, cage_zrapido_R, cage_zlimite_R,cage_pos_allarme,cage_pos_allarme_R;

extern	int		probe3d_flag, probe3d_flag_R;
extern	int		probe3d_tool, probe3d_tool_R;
extern 	float	probe3d_preset, probe3d_preset_R;
extern 	float	probe3d_offset_X, probe3d_offset_X_R;
extern 	float	probe3d_offset_Y, probe3d_offset_Y_R;


// [Preset calibro] -----------------------------------

extern int pcal_flag;
extern float pcal_x;
extern float pcal_y;
extern float pcal_a;
extern float pcal_b;
//Z rapido
extern float pcal_zr;
//Z limite
extern float pcal_zl;
//Altezza sensore preset rispetto 0 macchina
extern float pcal_h;
	
extern int pcal_flag_R;
//Posizioni di preset
extern float pcal_x_R;
extern float pcal_y_R;
extern float pcal_z_R;
extern float pcal_a_R;
extern float pcal_b_R;
//Z rapido
extern float pcal_zr_R;
//Z limite
extern float pcal_zl_R;
//Altezza sensore preset rispetto 0 macchina
extern float pcal_h_R;

extern int nio;
extern int 	nio_asm;

extern CUSTOM_TOOL custom_tool[];
extern CUSTOM_TOOL custom_tool_R[];

extern int	upa,upa_R;

extern CUSTOM_PARAMETER custom_par[];
extern CUSTOM_PARAMETER custom_par_R[];

// ---------------------------------------------------------
// A
extern int 		ace;			// abilita controllo encoder
extern int 		asw;			// abilitazione sw
extern int		alarm;			// indice di allarme in corso
extern int		encoders_status;
extern int 		aal;			// abilita allineamento lastra
extern int		attesa_rilascio;
extern	int		AXES_view;
extern float	Angolo_Rotazione;
extern int		addr_flash;		// indirizzo di partenza flash
extern int		addr_prg;
extern char		*addr_init_prg;	// puntatore per locazione fifo iso
extern unsigned char *addr_tmp;
extern unsigned char *addr_FSB;	// indirizzo iniziale struttura PORTA_GSB
extern char 	auchCRCHi[];
extern char 	auchCRCLo[];
extern int 		Alarms;
extern int 		Alarms_old;
extern int 		Alarms2;
extern int 		Alarms2_old;
extern float 	acc_arresto;
extern bool 	arresta_movimento;
extern char *	IntFA2;
// B
extern int		blocco_ricevuto;

// C
extern int		ciu;				// controllo integrità utensile
extern int		cld;				// controllo lastre disabilitato
extern float	cha;				// correzione H in allineamento lastre
extern int 		ccl;				// configura carica lastra
extern int		CheckContattoCalibro;
extern int		CheckContattoTastatore;
extern int 		cks;
extern int		ctrl_sens;
extern int		cmd_fifo_pnt;		// pnt di estrazione da fifo cmd
extern char 	cmd_fifo[];			// vettore caratteri ASCII per comandi da seriale
extern int		cfi;				// apre/chiude fifo iso
extern double	coeff_A;			// coefficienti per piano inclinato
extern double	coeff_B;
extern double	coeff_C;
extern double	coeff_D;
extern int		cm_stato_dx;
extern int		cm_stato_sx;
extern int		cm_fase_dx;
extern int		cm_fase_sx;
extern int		cm_iplc;			// ingressi plc controllo morse
extern int		cm_uplc;			// uscite plc
extern int		Cmd_foratura;
extern float	Coseno;
extern int		cnt_char_str;
extern int		cnt_int;
extern int 		cnt_stringa_cmd;	// numero stringhe in fifo CMD
extern int 		cnt_char_cmd;		// numero caratteri in fifo CMD
extern char 	cmd_fifo[];			// fifo CMD
extern int 		cnt_char_Rd;		// numero caratteri in fifo Rd
extern char		cmd_lcd[];
extern int 		cnt_lcd;
extern int		cnt_Tx, cnt_Rx;
extern char* 	cmd_usb_tot[];
extern int 		cst_timer;
extern int		cage_fifo_in;
extern int		cage_fifo_out;
extern int		consenso_CN;
extern int 		cnt_req_controllo_integrita;	//Contatore richieste controllo interità utensile
extern V3		centro_rotazione;
extern int 		pieces_counter;
// D
extern int 		Df_min;
extern float	dyi;				// variazione della pos iniziale Y
extern float	dzs;				// discesa z sul sensore
extern int		data_entry;
extern int		Df_min, Df_min_cr;
extern char		dati_lcd[];
extern float	delay_lettura_probe;
extern	int 	delayed_goto_counter;
extern	int 	delayed_procedure;

// E
extern int		E_ntc;
extern int		E_sdc;
extern int		E_neb;
extern int		E_nud;
extern int		E_nrx;
extern int		E_nry;
extern int		E_nrz;
extern float	E_xpi;
extern float	E_ypi;
extern float	E_zpi;
extern float	E_api;
extern float	E_bpi;
extern float	E_cpi;
extern float	E_wpi;
extern float	E_vpi;
extern float	E_preset;
extern float	X_xpi;
extern float	X_ypi;
extern float	X_zpi;
extern float	X_api;
extern float	X_bpi;
extern float	X_cpi;
extern float	X_vpi;
extern float	X_wpi;
extern int		X_gmc;
extern int		X_nuc;	// numero utensile corrente
extern int		X_nct;	// numero custom tool corrente

extern int 		E_ucm;			// unità corrente mandrino in eldata iso
extern int 		E_nuc;			// numero utensile corrente
extern int 		E_gmc;			// gruppo mandrino corrente
extern int 		E_ngm;			// nuovo gruppo mandrino
extern int		E_nus;
extern int		erase_blk;
extern int		end_prg;
extern int		error_program;	// flag errore nella verifica programmazione.
extern int		erase_chp;
extern int		erase_ok;
extern char*   	messaggio_esito_contatto[];
extern int		offset_parametri;
// F
extern int 		fal;			// flag allineamento lastra
extern int		flag_fifo_iso;	// opzioni fifo CMD
extern int		old_flag_fifo_iso;	// opzioni fifo CMD
extern int		flag_iso_stop;	// flag blocco ricezione iso
extern int		flash_prg;		// flag ricezione file programmazione flash attiva
extern int		flash_write;	// flag programmazione flash attiva
extern int		flash_error;	// flag di errore in lettura flash
extern int		flag_extr;
extern int		flag_run;		// opzioni stato di run
extern int		fine_elab_iso;	// interrompe elaborazione iso
extern int 		flag_run_int;
extern int		flag_seq;
extern int		flag_map;
extern int		flag_Agg_CU;
extern int		flag_vl;
extern int		flag_FSB;
extern int		flag_move, flag_host;
extern int		flg_Tx, flg_Rx;
extern int		flash_tmp;
extern int		Flag_Rotazione;
extern int		Flag_Scala;
extern int		Flag_Specchiatura;
extern int		Flag_Caa;
extern int		function_iso;
extern int		function_iso_value;
extern int		function_iso_temp;		// funzioni iso contenute nel blocco corrente
extern int		fase_controllo_morse;
extern int		flag_acs;	// flag x lo spegnimento degli accessori
extern int		Fault;
extern int		Fault_s;
extern int		Fault_p;
extern float 	Fxi_velocita_riferimento,Fix_velocita_riferimento;
extern float 	Fxi_spazio_riferimento,Fix_spazio_riferimento;
extern float 	Fxi_accelerazione_riferimento;
extern float 	Fix_accelerazione_riferimento;
extern FILTRO_INGRESSO filtro_Emergenza;
extern FILTRO_INGRESSO filtro_Emergenza_Inerziale;
extern FILTRO_INGRESSO filtro_Selettore;
extern int 		flag_arresto_sequenza;
extern int		flag_M95;			// flag abilitazione sincronismo automatico assi
extern int		flag_velocita_interpolate;
extern int		flag_debug;
extern int 		flag_seq_elab;
extern int		flag_check_preset;
extern int		flag_piano_inclinato;			// valida la correzione Z
extern int    	flash_fifo_char_cnt;

// G
extern int		X_gmc;
extern	char	* Get_pnt;
extern	char	Get_buf[];

// H
extern int		Host_flg_row1;
extern int		Host_flg_row2;
extern int		hw_request;

// I
extern int 		icf, icw, icb, icc, icv;
extern char	*IntFA;
extern char	iso_fifo[];			// vettore caratteri ASCII per comandi ISO da seriale
extern int		isof_blk_in;
extern int		isof_blk_in_test;
extern int		isof_chr_in;
extern int		isof_blk_out;
extern int		isof_chr_out;
extern char	*isof_pnt_in;			// pnt di inserimento in fifo iso
extern char	*isof_pnt_out;			// pnt di estrazione da fifo iso
extern char	*init_addr_iso_flash;	// pnt indirizzo iniziale fifo iso per programmazione flash
extern char	*last_addr_iso_flash;	// pnt indirizzo finale fifo iso per programmazione flash
extern int		ipa;					// invia posizione assi
extern int		init_mask;
extern int		indVt;
extern int		index_lcd;
extern char	*init_addr_iso_flash;	// pnt indirizzo iniziale fifo iso per programmazione flash
extern int 		icf;
extern char		iso_prg[];
extern unsigned char *index_FSB;
extern	int		IAX_port, INA_port, INS_port, SAA_port, IAV_port, OUT1_port, OUTB_port,
				EN_XY_port, EN_ZK_port, EN_HL_port;
extern	bool	IJK_assoluti;

// J
extern float	xjpos, yjpos, zjpos, ajpos, bjpos;
extern float	Jog_Vl;

// K
extern int		K_stato_tmp[];
extern int		kb_stato, kb_last, kb_led;
extern int		kb_funct, kb_lastfunct, ab_terminale;
// L
extern char		Lcd_row1[];
extern char		Lcd_row2[];		// righe display LCD
extern int		Lcd_flg_row1;
extern int		Lcd_flg_row2;	// flag riga da aggiornare

extern int		Lcd_row_cursor;
extern int		Lcd_col_cursor;
extern int		Lcd_flg_cursor;
extern float	lmt;			// limite Z di tastatura
extern int		Lastre[]; 		// indice lastre

extern LASTRA	Lastra[];
extern int 		Lreq;
extern float	last_X_value;
extern float	last_Y_value;
extern float	last_I_value;
extern float	last_J_value;
extern float	L_xpi;
extern float	L_ypi;
extern int		last_vcf;
extern float	last_v;
extern  int 	lettura_parametri;

// M
extern MENU 	menu[15];		// righe dei menu
extern int		menu_corrente;
extern int		menu_precedente;
extern int		menu_fase;
extern int		menu_sel;		// selezione menu
extern int		menu_sel_row;
extern int		menu_last_row;	// numero ultima riga menu
//extern int		menu_edit_attivo;
extern int		msg_numero;		// numero msg
extern int		msg_stato;		// =1 per msg visualizzato
extern int		msg_richiesta;	// richiesta msg a operatore
extern int		msg_dato;		// eventuale dato da inserire nel msg
extern int		msg_vista;		// =1 per vista permanente
extern int		minuti_time;
extern int		micro_time;
extern MAPPATURA_LASTRA	Map_Lastra;
extern MAPPATURA MAP[];
extern TASTATURA *TST;
extern int 		MB_tx[], MB_rx[];
extern int		Mag_dep;
extern float	massima_discesa_cage;
extern float	M_value_f;
extern int 		M_value_x1000;
extern	MATRICE_POSIZIONI matrice_posizioni;		//Matrice posizioni utilizzabili da M200
extern	MATRICE_POSIZIONI E_matrice_posizioni;		//Matrice utilizzata in GetIso per il calcolo posizioni finali
extern int 		msg_send;
extern int		menu_move_axis;
extern int 		max_ricerca;
// N
extern int		nbk;
extern int		nbe;
extern int 		nbe_old;
extern int		nvis;
extern int		nro_riga_iso;	// nro della riga iso corrente
extern int		nts;			// numero di torretta selezionata
extern	int		ntl;			// n.ro trascina lastre
extern	int		npr;			// n.ro prima ripetizione
extern int		ntacche;
extern int		ntacche_old;
extern int		nro_tacche_tmp[];
extern int		Npar;			// n.ro parametri in flash
extern int		nro_blk_init, nro_blk_erase;
extern int 		nroriga_lcd;
extern char		no_it[];
extern char		no_in[];
extern char		no_sp[];
extern char		no_te[];
extern char*	no[];
extern int      nro_min_vettori_seq;
extern int      nro_min_vettori_exe;

// O
extern char	order_id[50];
extern int 		ore_time;
extern int		opt_term;
extern float	E_xpo;
extern float	E_ypo;
extern int 		old_status;
extern int		old_nbk;
extern int		old_nbe;
extern int 		old_cmi;
extern int 		old_abf;
extern int 		old_vcf;
extern int 		old_msg;
extern int 		old_INS;
extern int 		old_INA;
extern int 		old_IAX;
extern int 		old_SAA;
extern int 		old_IAV;
extern int 		old_OUT1;
extern int 		old_OUTB;
extern float 	old_vxi;
extern float 	old_vxr;
extern float 	old_vzi;
extern float 	old_vzr;
extern float 	old_xpi;
extern float 	old_ypi;
extern float 	old_zpi;
extern float 	old_kpi;
extern float 	old_hpi;
extern float 	old_lpi;
extern float 	old_plg;
extern float 	E_offset_X;
extern float 	E_offset_Y;
extern int	 	opt_asm;
extern int  	old_Fault;
extern int  	old_Fault_s;
extern int  	old_Fault_p;

// P
extern PORTA_FSB seq_porte[];	// porte GSB
extern int		Piano_lavoro;
extern int		plc_device;		// plc device
extern int		plc_opcode;		// plc codice operativo
extern int		plc_addr;		// plc address
extern int		plc_data;		// plc data
extern int		plc_ingressi;
extern int		plc_uscite;
extern int		plc_ingressi_old;
extern int		plc_uscite_old;
extern int		plc_ingressi_host;
extern int		plc_uscite_host;
extern int		plc_timeout_error;
extern int 		old_plc_timeout_error;
extern int		plc_crc_error;
extern int 		old_plc_crc_error;
extern int		probe_chk_down;
extern int		Percent;
extern float	posX;
extern float	posY;
extern float	posZ;
extern float	posA;
extern float	posB;
extern float	posC;
extern float	posV;
extern float	posW;
extern float	pos_intermedia_cage;
extern int		probe_flg;
extern int		probe_pnt;
extern int		probe_seq;
extern int		probe_is_down;
extern float	pos_corrente_mm_cage;
extern int	pos_corrente_cage;
extern int		Prog_Attivo;
extern int		Plc_Attivo;
extern PROCEDURA_ISO procedure_iso[NUM_PROCEDURE_ISO];
extern bool		procedure_iso_ok;
// Q
extern float	Q_foratura;

// R
extern int 		request;
extern int		req_agg_flash;
extern int		req_agg_display;
extern int 		req_consenso;
extern int		rx_nchar;		// n.ro byte in ricezione
extern int		rx_nblocco;		// n.ro blocco in ricezione
extern long		rx_cks;			// checksum dei byte in ricezione
extern int		rx_value;
extern int		rx_fase;
extern int 		rid;
extern int		row_menu_cu;
extern int		R_IAX;
extern float	R_foratura;
extern int 		Run_int;
extern char 	Rd_fifo[];// fifo Rd
extern char		row_lcd[];
extern char 	RX_Modbus_buffer[];
extern int		RX_Modbus_pnt;
extern char*	RX_curr_add;
extern char*	RX_base_add;
extern int		RX_Modbus_len;
extern float	rfposx; 
extern float	rfposy;
extern float	rfzrapido; 
extern float	rfzlimite;
extern float	mrulli;
extern REFERENCE *reference;
extern char		reference_io[];
extern int 		request_alm;
extern unsigned int* reg_in[],*reg_out[];
// S
extern int 		status;
extern float	Sv_xpi;
extern float	Sv_ypi;
extern float	Sv_zpi;
extern int		stop_elab_iso;
extern int 		SPD_flag;
extern int 		save_req;
extern int 		save_trq;
extern int 		save_lrq;
extern	int		stato_Spindle;
extern	int		stato_Satinatrice;
extern int		stato_Pressione;
extern int		stato_Vuoto;
extern int		stato_Azionamenti;
extern int		stato_Inverter;
extern int		stato_Flusso;
extern int		stato_Temperatura;
extern int		stato_Spray;
extern int		stato_vl;
extern float	Seno;
extern int		secondi_time;
extern char		si_it[];
extern char		si_in[];
extern char		si_sp[];
extern char		si_te[];
extern char*	si[];
extern int		seq_morse[];
extern int 		scrivi_lcd;
extern int		Sequenza_porte[];
extern int		sat_ic, sat_ivr;
extern unsigned char *save_vect_addr;
extern int		Sp;
extern float	sf_svincoloZ;
extern SOTTOPROGRAMMA *sottoprogrammi;
extern int 		stato_V_spindle;
extern int		stato_W_spindle;
extern	int		satin_flag;
extern	float	satin_offset_x;
extern	float	satin_offset_y;
extern int		probe3d_attivo;
extern int 		SPD_reverse;
extern int		sw_result;
extern int		old_sw_result;
extern int		sw_request;
extern int 		sw_request_param;	//Parametro richiesta da software
extern int		old_sw_request;
extern int 		sw_register[NUM_SW_REGISTER];
extern int 		old_sw_register[NUM_SW_REGISTER];
extern int 		stato_custom_tool[NUM_CUSTOM_TOOL];
extern int		stato_Pedale;
extern StatoCN	stato_cn;

// T
extern	int		time_mandrino_on;
extern int		tacca;
extern int 		testrq;
extern int		torre;
extern int 		timer_init;
extern int		time;
extern int		time1;
extern int		time2;
extern int		timer0;
extern int		timer1;
extern int		timer2;
extern int		time_kb;
extern int		time_alarm;
extern int		time_Spindle;
extern int		time_send;
extern int		time_console;
extern int		time_Selettore;
extern int		time_Pressione;
extern int		time_Vuoto;
extern int		cnt_allarme_azionamenti;
extern int		cnt_allarme_azionamenti_unmasked;
extern int		time_Inverter;
extern int		time_Flusso;
extern int		time_Temperatura;
extern int		time_Spray;
extern int		time_out;
extern long		tx_cks;			// checksum dei byte in trasmissione
extern int		tx_time;
extern int		tx_value;
extern int		time_counter, tx_reset;
extern char 	TX_Modbus_buffer[];
extern int		TX_Modbus_pnt;
extern int 		timeout_pausa;
extern int 		timeout_powerdown;
extern int		time_flag_vl;
extern char** msg_testi[];
extern char* txt_messaggio[];


extern int		time_status;
extern int		tabella_offset_parametri[];

// U
extern char		usb_buf[];
extern float	Unita_misura;
extern int		ucm;			// unità corrente mandrino
extern int 		upa_iso;		//Utensile prelievo accessori modificabile da M200

// V
extern	char 	*V_addr;
extern	int		V_nro;
extern float	vmm;
extern char		valore_char;
extern float	valore_float;
extern char 	variabile[];	// buffer per acq. variabile
extern char 	valore[];		// buffer per acq. valore
extern char 	Value[];
extern int		vrs;			// versione fw
extern float	vcxa;
extern float	vcya;
extern float	vcza;
extern float	vin;			// velocita' in test
extern float	vlh;			// velocita' minima in test e gohome
extern float	vlx;			// velocita' limite xy
extern float	vlz;			// velocita' limite z
extern int		vct_tot;		// nro totale di vettori inseriti
extern int		vct_in;			// nro del primo vettore libero da creare
extern int		vct_out;		// nro del primo vettore da eseguire
extern int		Vtacche[];
extern float	valori_relativi;
extern float	Vel_Z_foratura;
extern VETTORE	Vc;				// vettore corrente
extern VETTORE 	Vp;				// vettore precedente
extern VETTORE	SqV[];			// vettori di esecuzione
extern VETTORE	Vj;				// vettore di posizionamento
extern VETTORE_ASSE Vx[];
extern VETTORE_ASSE_SDRAM Vx2[];	// vettore posizione asse
//extern VETTORE_SERVIZIO Vs[];
extern float	Va, Vr, Ve;
extern unsigned char *vect_addr, *vect_start_addr;
extern unsigned char * vettore_inizio_arresto;
extern float	velocita_diasincro;
extern float	velocita_probe_lineare;
extern bool 	verifica_checksum;

// X
extern float	X_zam;


// Y
extern	float	ycl;			// trascinamento Y nel carica lastra

// Z
extern float	Z_foratura;


// --- MAPPATURA

extern	float foo;


// --------------------------------------------------------------------------------
//	variabili per MC_eldata, MC_elvect, MC_exec_iso
// --------------------------------------------------------------------------------

//extern float	X_abs; 		// posizioni assolute
//extern float	Y_abs;
//extern float	Z_abs;
//extern float	A_abs;
//extern float	B_abs;
//extern float	C_abs;
//extern float	V_abs;
//extern float	W_abs;

//extern float	X_dil; 		// dati di interpolazione lineare
//extern float	Y_dil;
//extern float	Z_dil;
//extern float	A_dil;
//extern float	B_dil;
//extern float	C_dil;
//extern float	V_dil;
//extern float	W_dil;

extern float	value;
extern float	lunghezza;
extern float	inv_lunghezza;

extern float	X_value; 	// valori modali ISO
extern float	Y_value;
extern float	Z_value;
extern float	A_value;
extern float	B_value;
extern float	C_value;
extern float	W_value;
extern float	V_value;
extern float	U_value;
extern float	S_value;
extern float	F_value;
extern float	J_value;
extern float	I_value;
extern float	K_value;
extern float	H_value;
extern float	P_value;
extern float	R_value;
extern float	Q_value;
extern float	D_value;
extern float	L_value;

extern int		G_code;
extern float	G_value_f;
extern float	G_value_f2;
extern int		last_G_code;
extern float	T_value_f;
extern int		T_value;
extern int		M_value;
extern int		other_G_code;


//extern float	X_delta;
//extern float	Y_delta;
//extern float	Z_delta;
//extern float	A_delta;
//extern float	B_delta;
//extern float	C_delta;

//extern float	X_save;
//extern float	Y_save;
//extern float	Z_save;
//extern float	A_save;
//extern float	B_save;
//extern float	C_save;
//extern float	V_save;
//extern float	W_save;

//extern float	X_save_abs;
//extern float	Y_save_abs;
//extern float	Z_save_abs;
//extern float	A_save_abs;
//extern float	B_save_abs;
//extern float	C_save_abs;
//extern float	V_save_abs;
//extern float	W_save_abs;

// ------ LUX


extern	int		Iplc;
extern	int		Uplc;		// I/O plc
extern	int		SC_stato;	// stato servizio di scarico
extern	int		SC_req;		// richiesta	>>
extern	int		SC_fase;	// fase			>>
extern	int		SX_stato;	// stato servizio a sx
extern	int		SX_req;
extern	int		SX_fase;
extern	int		DX_stato;	// stato servizio a dx
extern	int		DX_req;
extern	int		DX_fase;
extern	int		GH_fase;	// fase di gohome

//Sottoprogrammi
extern SUBPROGRAM_DATA HomeProgData;
extern SUBPROGRAM_DATA MagProgData;
extern SUBPROGRAM_DATA CuProgData;
extern SUBPROGRAM_DATA CaProgData;
extern SUBPROGRAM_DATA ClProgData;
extern SUBPROGRAM_DATA DiaCuProgData;
extern SUBPROGRAM_DATA LamaProgData;

extern SUBPROGRAM_DATA M200ProgData[NUM_PROG_M200];
extern SOTTOPROGRAMMA M200Iso;
extern SUBPROGRAM_DATA M200IsoProgData;

// -------------------------------------------------
// funzioni assembler


//extern void T0_start_c(void);
extern int 	GoHome_int, exit_int, Go_Back_int, Jog_int;
extern int 	Map_int_x, Map_int_y;
extern int 	Lastra_int_x, Lastra_int_y;
extern void Ricerca_Sens();
extern void Azz_Encoder();
extern int 	X_move, Y_move, Z_move, A_move, B_move,
			C_move, V_move, W_move;

/*routine assembler per programmazione flash*/
extern void ERASE_BLOCK();
extern void ERASE_CHIP();
extern void Write_flash(char);
extern char Read_flash(void);
extern void End_program_chip();

extern int 		cpos_b,Flag_b;
extern float 	VCL_b,Vmax_b,Acc_b;

extern int 		Flag_c,clivelli_int_c;
extern float 	clivelli_dec_c,cpos_c,VCL_c,Vmax_c,Acc_c;

extern int 		Flag_v,clivelli_int_v;
extern float 	clivelli_dec_v,cpos_v,VCL_v,Vmax_v,Acc_v;

extern int		cpos_w,Flag_w;
extern float 	VCL_w,Vmax_w,Acc_w;
extern int		CountChar;


extern	char iso_prg[];
extern	char reference_io[];
extern	VETTORE SqV[];

extern int fvrs,fvrs_R;
extern int probe_tool,probe_tool_R;

extern float	jog_ox;
extern float	jog_oy;
extern float	jog_preset;
extern int 		nus,nus_R;

extern float 	conversione_in_mm_cage;

extern int flv;
extern int flv_R;

extern int 		fcv;
extern TIMEOUT	time_Vacuum;
extern int 		flag_alm_iso;
extern int		stato_ControlloVuoto;

extern SUBPROGRAM_DATA IdleProgData1;
extern SUBPROGRAM_DATA IdleProgData2;

extern	int 	IdleProgDataValid1;
extern	int 	IdleProgDataValid2;


extern int atp;			//abilitazioni timer produzione e conteggio cicli
extern int atp_R;

extern char 	file_path[]; //Percorso del file CNC
extern int		errore_fuori_mappatura;	//Rileva se l'analisi ha rilevato punti fuori mappatura
// eof

// ------ F25

extern float	Asx, Adx, Bsx, Bdx,	Hsx, Hdx, Apc, Bpc, Ypc, Zpc;
extern float	Asx_R, Adx_R, Bsx_R,Bdx_R, Hsx_R, Hdx_R, Apc_R, Bpc_R, Ypc_R, Zpc_R;
extern int	LST;// stato del sistema
extern float	shift_z_lettura_calibro;

extern bool dati_produzione_inviati;

extern int timeout_attesa_carico; //Timeout attesa carico in secondi
extern int timeout_attesa_carico_R;

//Tempo di inizio stato wait load
extern int time_LoadWait;

//Timer ciclo parziale, azzerato ad ogni M280, M200 di carico, M270, ecc
extern ProductionTimers	pieceTimers;
//Timer ciclo totale, azzerati e trasmessi solo a fine scansione file o interruzzione intermedia
extern ProductionTimers	cycleTimers;

extern int pieces_counter;	//Contatore pezzi incrementale da avvio macchina
extern int cycle_pieces_counter;	//Contatore pezzi prodotti nel ciclo macchina corrente


extern	int		t99_flag;
extern	float	t99_X;
extern	float	t99_Y;
extern	int		t99_flag_R;
extern	float	t99_X_R;
extern	float	t99_Y_R;

extern int	flagAllineaLastre;

extern V9 safety_position,safety_position_R;

//Abilita il controllo della posizione di sicurezza
extern bool checkSafetyPosition;

extern int		Tastatore3DRicercaContatto;
extern int		Tastatore3DUscitaContatto;

extern int runOpt;	//Opzioni di esecuzione Run
extern int	 	E_acs;

extern int		X_probe_flg;

extern ContactSensorReadData calReadData[];
extern unsigned int calReadDataIndex;
extern unsigned int calReadDataSize;
extern int calReadDataTime;
extern void (*calDataFunction)(void);

extern ContactSensorData calData[];
extern unsigned int calDataIndex;
extern unsigned int calDataWritten;
extern ContactSensorMeasure calDataMin;
extern ContactSensorMeasure calDataMax;
extern void CalData_MinMax(void);
extern void CalData_DerivativeMinMax(void);
extern int calDataTSTIndex;
extern int calDataFunctionId;

extern int		X_acs;

extern char	mlc_fmt[];
extern char	gmp_fmt[];

extern float	O_value;
extern float	E_value;

extern int X_executionStatus;
extern bool X_enableaAdditionalLimitsCheck; //Abilitazione controllo collisioni durante esecuzione ISO
extern bool E_enableaAdditionalLimitsCheck;

extern bool		cmd_get;
extern int 		ace_runtime;	//Maschera runtime allarme encoder per singolo asse
extern int		maz_runtime;

extern V9 viso;
extern V9 vabs;
extern V9 vabs0;

extern int		time_emergenza;
extern int		time_azionamenti;
extern int 		menu_param;
extern int		menu_precedente1;
extern float	massima_discesa_z_probe;
extern float	sollevamento_z_probe;
extern float 	velocita_probe_3d;
extern  float	N_value;
extern COLLISION_BOX collision_box[NUM_COLLISION_BOX];
extern COLLISION_BOX collision_box_R[NUM_COLLISION_BOX];
extern char*	riga_corrente;

extern float	ScalaX;		// fattori di scala applicabili da allinea lastra
extern float 	ScalaY;		// fattori di scala applicabili da allinea lastra

//Prima trasformazione ISO
extern Matrix isoTrans1;
extern int		vct_in_prec;
extern int		opz_controllo_curvatura;
extern int		opz_controllo_intersezione;
extern int 		jog_device;
extern int		lim_inf_jog;
extern int		lim_sup_jog;
extern int		lim_jog_flag;
extern bool		blocca_flash;

extern char* cmd_curr_add;
extern char* cmd_base_add;
extern char* Rd_base_add;
extern char* Rd_curr_add;
extern char* Rd_fifo_pnt;

#endif
