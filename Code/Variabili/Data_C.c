// --------------------------------
// MC_data.c

#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "Bolina.h"


// A
segment("dm_sdram") int 	ace=0;			// abilita controllo encoder
segment("dm_sdram") int 	asw;			// abilitazione sw
segment("dm_sdram")	int		alarm;			// indice di allarme in corso
segment("dm_sdram") int 	aal;			// abilita allineamento lastra
segment("dm_sdram") int		attesa_rilascio;

segment("dm_sdram")	int		AXES_view;
segment("dm_sdram") float	Angolo_Rotazione;
segment("dm_sdram") int 	Alarms;
segment("dm_sdram") int 	Alarms_old;
segment("dm_sdram") int 	Alarms2;
segment("dm_sdram") int 	Alarms2_old;

// C
segment("dm_sdram")	int		ciu;				// controllo integrità utensile
segment("dm_sdram")	int		cld;				// controllo lastre disabilitato
segment("dm_sdram")	float	cha;				// correzione H in allineamento lastre
segment("dm_sdram") int 	ccl;				// configura carica lastra
segment("dm_sdram") int 	cks;
segment("dm_sdram") int		ctrl_sens;
segment("dm_sdram") int		cmd_fifo_pnt;		// pnt di estrazione da fifo cmd
segment("dm_sdram") int		cfi;				// apre/chiude fifo iso
segment("dm_sdram")	double	coeff_A;			// coefficienti per piano inclinato
segment("dm_sdram")	double	coeff_B;
segment("dm_sdram")	double	coeff_C;
segment("dm_sdram")	double	coeff_D;
segment("dm_sdram")	int		cm_stato_dx;
segment("dm_sdram")	int		cm_stato_sx;
segment("dm_sdram")	int		cm_fase_dx;
segment("dm_sdram")	int		cm_fase_sx;
segment("dm_sdram") int		cm_iplc;			// ingressi plc controllo morse
segment("dm_sdram") int		cm_uplc;			// uscite plc
segment("dm_sdram") int		Cmd_foratura;
segment("dm_sdram") float	Coseno;

segment("dm_sdram") int		CountChar=0;
segment("dm_sdram") int		consenso_CN = 0;
segment("seg_dmda1") int 	csl_asm;
segment("dm_sdram") int 	cnt_req_controllo_integrita = 0;	//Contatore richieste controllo interità utensile
segment("dm_sdram") V3		centro_rotazione;
segment("dm_sdram") int		pieces_counter;

// D
segment("dm_sdram")	float	dyi;				// variazione della pos iniziale Y
segment("dm_sdram")	float	dzs;				// discesa z sul sensore
segment("dm_sdram") int		data_entry;
segment("dm_sdram") float	delay_lettura_probe;	
segment("dm_sdram")	int 	delayed_goto_counter;
segment("dm_sdram")	int 	delayed_procedure;

// E
segment("dm_sdram") int		E_ntc;				// n.ro torretta corrente
segment("dm_sdram") int		E_sdc;				// stato del cono
segment("dm_sdram") int		E_neb;				// nebulizzatori
segment("dm_sdram") int		E_nud;				// n.ro utensile diamantatrice
segment("dm_sdram") int		E_nrx;
segment("dm_sdram") int		E_nry;
segment("dm_sdram") int		E_nrz;

segment("dm_sdram") float	E_xpi;
segment("dm_sdram") float	E_ypi;
segment("dm_sdram") float	E_zpi;
segment("dm_sdram") float	E_api;
segment("dm_sdram") float	E_bpi;
segment("dm_sdram") float	E_cpi;
segment("dm_sdram") float	E_wpi;
segment("dm_sdram") float	E_vpi;
segment("dm_sdram") float	E_preset;

segment("dm_sdram") float	X_xpi;
segment("dm_sdram") float	X_ypi;
segment("dm_sdram") float	X_zpi;
segment("dm_sdram") float	X_api;
segment("dm_sdram") float	X_bpi;
segment("dm_sdram") float	X_cpi;
segment("dm_sdram") float	X_vpi;
segment("dm_sdram") float	X_wpi;
segment("dm_sdram") int		X_nuc;	// numero utensile corrente
segment("dm_sdram") int		X_nct;	// numero custom tool corrente
segment("dm_sdram")	int		X_gmc;	// gruppo mandrino corrente

segment("dm_sdram") int 	E_ucm;				// unità corrente mandrino
segment("dm_sdram") int 	E_nuc;				// numero utensile corrente
segment("dm_sdram") int 	E_gmc;				// gruppo mandrino corrente
segment("dm_sdram") int 	E_ngm;				// nuovo gruppo mandrino
segment("dm_sdram") int		E_nus;	//Numero utensile satinatrice
segment("dm_sdram") int		erase_blk;

// F
segment("dm_sdram") int 	fal;				// flag allineamento lastra
segment("seg_dmda1") int	flag_run;			// opzioni stato di run
segment("dm_sdram") int		flag_seq;
segment("dm_sdram") int		flag_map;
segment("dm_sdram") int		flag_Agg_CU;
segment("dm_sdram") int		flag_vl=0;
segment("dm_sdram") int		Flag_Rotazione;
segment("dm_sdram") int		Flag_Scala;
segment("dm_sdram") int		Flag_Specchiatura;
segment("dm_sdram") int		Flag_Caa;
segment("dm_sdram") int		function_iso;
segment("dm_sdram") int		function_iso_value;	// flag della variabili ISO presenti nella riga a cui è assegnato un valore
segment("dm_sdram") int		function_iso_temp;	// funzioni iso contenute nel blocco corrente
segment("dm_sdram")	int		fase_controllo_morse;
segment("dm_sdram")	int		flag_acs;			// flag x lo spegnimento degli accessori
segment("dm_sdram")	int		Fault;
segment("dm_sdram")	int		Fault_s;
segment("dm_sdram")	int		Fault_p;
segment("dm_sdram") float   Fix_velocita_riferimento;
segment("seg_dmda1") float   Fxi_velocita_riferimento;
segment("seg_dmda1") float   Fxi_spazio_riferimento;
segment("dm_sdram") float   Fix_spazio_riferimento;
segment("dm_sdram") float   Fxi_accelerazione_riferimento;
segment("dm_sdram") float   Fix_accelerazione_riferimento;
segment("dm_sdram") FILTRO_INGRESSO filtro_Emergenza;
segment("dm_sdram") FILTRO_INGRESSO filtro_Emergenza_Inerziale;
segment("dm_sdram") FILTRO_INGRESSO filtro_Selettore;
segment("seg_dmda1")int		flag_arresto_sequenza;
segment("dm_sdram")	int		flag_M95;			// flag abilitazione sincronismo automatico assi
segment("dm_sdram")	int		flag_velocita_interpolate;	//Flag velocità interpolate, settato con M30/M31
segment("dm_sdram")	int		flag_debug = 0;
segment("dm_sdram") int		flag_seq_elab;
segment("dm_sdram")	int		flag_piano_inclinato;			// valida la correzione Z
segment("dm_sdram") int    	flash_fifo_char_cnt;
segment("dm_sdram") int		flag_fifo_iso;	// opzioni fifo CMD
segment("dm_sdram") int		old_flag_fifo_iso;	// opzioni fifo CMD
segment("dm_sdram") int		fine_elab_iso;
segment("dm_sdram") int 	fcv = 0; //Flag controllo vuoto, memorizza lo stato di apertura/chiusura dei canali
segment("dm_sdram") int		flag_alm_iso = 0; //flag verifica allarmi abilitato da elaborazione ISO
// G
segment("dm_sdram")	char  	* Get_pnt;
segment("dm_sdram")	char	Get_buf[50];


// H
segment("dm_sdram") int		Host_flg_row1;
segment("dm_sdram") int		Host_flg_row2;
segment("dm_sdram") int		hw_request=0;		//Flag richieste hardware. Memorizza lo stato dei segnali (e delle relative richieste) per riconoscere il cambio di stato


// I
segment("dm_sdram") int		isof_blk_in;
segment("dm_sdram") int		isof_blk_in_test;
segment("dm_sdram") int		isof_chr_in;
segment("dm_sdram") int		isof_blk_out;
segment("dm_sdram") int		isof_chr_out;
segment("dm_sdram")	bool	IJK_assoluti;
segment("seg_dmda1") char   *isof_pnt_in;			// pnt di inserimento in fifo iso
segment("seg_dmda1") char   *isof_pnt_out;			// pnt di estrazione da fifo iso
segment("dm_sdram") char   *init_addr_iso_flash;	// pnt indirizzo iniziale fifo iso per programmazione flash
segment("dm_sdram") char   *last_addr_iso_flash;	// pnt indirizzo finale fifo iso per programmazione flash
segment("dm_sdram") int 	ipa=0;			// invia posizione assi
segment("dm_sdram") int 	init_mask;
segment("dm_sdram") int		indVt;

// J
segment("dm_sdram")	float	xjpos;
segment("dm_sdram")	float	yjpos;
segment("dm_sdram")	float	zjpos;
segment("dm_sdram")	float	ajpos;
segment("dm_sdram")	float	bjpos;
segment("dm_sdram")	float	jog_ox;		//offset e preset usati per visualizzare le coordinate corrette in jog
segment("dm_sdram")	float	jog_oy;
segment("dm_sdram")	float	jog_preset;

// L
segment("dm_sdram") char	Lcd_row1[16];
segment("dm_sdram") char	Lcd_row2[16];	// righe display LCD
segment("dm_sdram") int		Lcd_flg_row1;
segment("dm_sdram") int		Lcd_flg_row2;	// flag riga da aggiornare

segment("dm_sdram") int		Lcd_row_cursor;
segment("dm_sdram") int		Lcd_col_cursor;
segment("dm_sdram") int		Lcd_flg_cursor;
segment("dm_sdram")	float	lmt;		// limite Z di tastatura
segment("dm_sdram")	int		Lastre[10]; // indice lastre

segment("dm_sdram")	LASTRA	Lastra[4];
segment("dm_sdram") int 	Lreq;
segment("dm_sdram") float	last_X_value;
segment("dm_sdram") float	last_Y_value;
segment("dm_sdram") float	last_I_value;
segment("dm_sdram") float	last_J_value;
segment("dm_sdram") float	L_xpi;
segment("dm_sdram") float	L_ypi;
segment("dm_sdram")	int		last_vcf;
segment("dm_sdram")	float	last_v;
segment("dm_sdram")	int		lettura_parametri;

// M
segment("dm_sdram") int		msg_numero;			// numero msg
segment("dm_sdram") int		msg_stato;			// =1 per msg visualizzato
segment("dm_sdram") int		msg_richiesta;		// richiesta msg a operatore
segment("dm_sdram") int		msg_dato;			// eventuale dato da inserire nel msg
segment("dm_sdram") int		msg_vista;			// =1 per vista permanente
segment("dm_sdram") int 	msg_send;
segment("dm_sdram") int 	max_ricerca = 50;
segment("seg_msg")	MENU 	menu[NUM_MAX_MENU];		// righe dei menu
segment("dm_sdram") int		menu_corrente;
segment("dm_sdram") int		menu_precedente;
segment("dm_sdram") int		menu_fase;
segment("dm_sdram") int		menu_sel;		// selezione menu
segment("dm_sdram")	int		menu_sel_row;
segment("dm_sdram") int		menu_last_row;	// numero ultima riga menu
//segment("dm_sdram") int		menu_edit_attivo;
segment("dm_sdram") int		minuti_time;
segment("dm_sdram") int		micro_time;
segment("dm_sdram")	MAPPATURA_LASTRA	Map_Lastra;
segment("dm_sdram")	MAPPATURA MAP[MAX_MAP_PUNTI];
segment("dm_sdram")	TASTATURA *TST = (TASTATURA *)MAP;
segment("dm_sdram") int 	Mag_dep;
segment("dm_sdram") float	massima_discesa_cage;	// quota di massima discesa probe M264
segment("seg_dmda") float	M_value_f;
segment("seg_dmda") int 	M_value_x1000;
segment("dm_sdram")	MATRICE_POSIZIONI matrice_posizioni;		//Matrice posizioni utilizzabili da M200
segment("dm_sdram")	MATRICE_POSIZIONI E_matrice_posizioni;		//Matrice utilizzata in GetIso per il calcolo posizioni finali
segment("dm_sdram") int		menu_move_axis;		// =1 se il menu prevede il mov. assi con volantino

// N
segment("dm_sdram") int		nbk;
segment("dm_sdram") int		nbe;
segment("dm_sdram") int		nvis;
segment("dm_sdram") int		nro_riga_iso;	// nro della riga iso corrente
segment("dm_sdram") int		nts;			// numero di torretta selezionata
segment("dm_sdram")	int		ntl;			// n.ro trascina lastre
segment("dm_sdram")	int		npr;			// n.ro prima ripetizione
segment("dm_sdram") int		ntacche;
segment("dm_sdram") int		ntacche_old;
segment("dm_sdram") int		Npar;			// n.ro parametri in flash
segment("dm_sdram") int		nro_min_vettori_seq=900;	// n.ro max di vettori in sequenza
segment("dm_sdram") int		nro_min_vettori_exe=1000;	// n.ro min di vettori per l'esecuzione
segment("dm_sdram") char	no_it[]="N";
segment("dm_sdram") char	no_in[]="N";
segment("dm_sdram") char	no_sp[]="N";
segment("dm_sdram") char	no_te[]="N";
segment("dm_sdram") char*   no[]={no_it,no_in,no_sp,no_te};
segment("seg_dmda1") int 	nio_asm;

// O
segment("dm_sdram") int 	ore_time;
segment("dm_sdram") int		opt_term=0;
segment("dm_sdram") float	E_xpo;
segment("dm_sdram") float	E_ypo;
segment("dm_sdram") int		old_nbk;
segment("dm_sdram") int		old_nbe;
segment("dm_sdram") int 	old_cmi;
segment("dm_sdram") int 	old_vcf;
segment("dm_sdram") int 	old_INS;
segment("dm_sdram") int 	old_INA;
segment("dm_sdram") int 	old_IAX;
segment("dm_sdram") int 	old_SAA;
segment("dm_sdram") int 	old_IAV;
segment("dm_sdram") int 	old_OUT1;
segment("dm_sdram") int 	old_OUTB;
segment("dm_sdram") int		offset_parametri;
segment("dm_sdram") float 	old_vxi;
segment("dm_sdram") float 	old_vxr;
segment("dm_sdram") float 	old_vzi;
segment("dm_sdram") float 	old_vzr;
segment("dm_sdram") float 	old_xpi;
segment("dm_sdram") float 	old_ypi;
segment("dm_sdram") float 	old_zpi;
segment("dm_sdram") float 	old_kpi;
segment("dm_sdram") float 	old_hpi;
segment("dm_sdram") float 	old_lpi;
segment("dm_sdram") float 	old_plg;
segment("dm_sdram") float 	E_offset_X;
segment("dm_sdram") float 	E_offset_Y;
segment("seg_dmda1") int 	opt_asm;
segment("dm_sdram") char	order_id[50];
segment("dm_sdram") int  	old_Fault;
segment("dm_sdram") int  	old_Fault_s;
segment("dm_sdram") int  	old_Fault_p;
// P

segment("seg_dmda1") PORTA_FSB seq_porte[7];	// porte GSB
segment("dm_sdram") int		Piano_lavoro;
segment("dm_sdram")	int		plc_device;		// plc device
segment("dm_sdram")	int		plc_opcode;		// plc codice operativo
segment("dm_sdram")	int		plc_data;		// plc data
segment("dm_sdram") int		plc_ingressi;
segment("dm_sdram") int		plc_uscite;
segment("dm_sdram") int		plc_ingressi_old;
segment("dm_sdram") int		plc_uscite_old;
segment("dm_sdram") int		plc_ingressi_host;
segment("dm_sdram") int		plc_uscite_host;
segment("dm_sdram") int		plc_timeout_error;
segment("dm_sdram") int		old_plc_timeout_error;
segment("dm_sdram") int		plc_crc_error;
segment("dm_sdram") int		old_plc_crc_error;
segment("dm_sdram")	float 	pos_intermedia_cage;		//Posizione media del probe (discesa dal punto di contatto)
segment("dm_sdram")	float	posX;
segment("dm_sdram")	float	posY;
segment("dm_sdram")	float	posZ;
segment("dm_sdram")	float	posA;
segment("dm_sdram")	float	posB;
segment("dm_sdram")	float	posC;
segment("dm_sdram")	float	posV;
segment("dm_sdram")	float	posW;
segment("dm_sdram")	int		probe_chk_down;
segment("dm_sdram")	int		probe_flg;
segment("dm_sdram")	int		probe_pnt;
segment("dm_sdram")	int		probe_seq;
segment("dm_sdram")	int		probe_is_down;
segment("dm_sdram")	int		Prog_Attivo;		// sottopregramma in corso
segment("dm_sdram")	int		Plc_Attivo;			// è richiesto il plc
segment("dm_sdram") PROCEDURA_ISO procedure_iso[NUM_PROCEDURE_ISO];
segment("dm_sdram") bool	procedure_iso_ok;	//Riporta in Exec ISO lo stato procedure ISO

// Q
segment("dm_sdram") float	Q_foratura;

// R
segment("dm_sdram") int 	request;
segment("dm_sdram") int		req_agg_flash;
segment("dm_sdram") int		req_agg_display;
segment("dm_sdram") int 	req_consenso;
segment("dm_sdram") int		rx_nchar;		// n.ro byte in ricezione
segment("dm_sdram") int		rx_nblocco;		// n.ro blocco in ricezione
segment("dm_sdram") long	rx_cks;			// checksum dei byte in ricezione
segment("dm_sdram") int		rx_value;
segment("dm_sdram") int		rx_fase;
segment("dm_sdram") int 	rid;
segment("dm_sdram")	int		row_menu_cu;
segment("dm_sdram") int    	R_IAX;
segment("dm_sdram") float	R_foratura;
segment("dm_sdram") float	rfposx; 
segment("dm_sdram") float	rfposy;
segment("dm_sdram") float	rfzrapido; 
segment("dm_sdram") float	rfzlimite;
segment("dm_sdram") float	mrulli;
segment("dm_sdram") int 	request_alm;		//Richiesta proveniente da Check_Allarmi
segment("dm_sdram")	REFERENCE *reference;

// S
segment("dm_sdram")	int		stato_Pedale;
segment("dm_sdram") float	Sv_xpi;
segment("dm_sdram") float	Sv_ypi;
segment("dm_sdram") float	Sv_zpi;
segment("dm_sdram") int		stop_elab_iso;
segment("dm_sdram") int 	SPD_flag;
segment("dm_sdram") int 	save_req;
segment("dm_sdram") int 	save_trq;
segment("dm_sdram") int 	save_lrq;
segment("dm_sdram")	int		stato_Spindle;
segment("dm_sdram")	int		stato_Satinatrice;
segment("dm_sdram")	int		stato_Pressione;
segment("dm_sdram")	int		stato_Vuoto;
segment("dm_sdram")	int		stato_Azionamenti;
segment("dm_sdram")	int		stato_Inverter;
segment("dm_sdram")	int		stato_Flusso;
segment("dm_sdram")	int		stato_Temperatura;
segment("dm_sdram")	int		stato_Spray;
segment("dm_sdram") int		stato_vl;
segment("dm_sdram") float	Seno;
segment("dm_sdram") int		secondi_time;
segment("dm_sdram") char	si_it[]="S";
segment("dm_sdram") char	si_in[]="Y";
segment("dm_sdram") char	si_sp[]="S";
segment("dm_sdram") char	si_te[]="J";
segment("dm_sdram") char*   si[]={si_it,si_in,si_sp,si_te};
segment("dm_sdram") int		seq_morse[16]={1,2,3,4,4,1,2,3,3,4,1,2,2,3,4,1};
segment("dm_sdram") float	sf_svincoloZ;
segment("dm_sdram")	SOTTOPROGRAMMA *sottoprogrammi;
segment("dm_sdram") int 	stato_V_spindle;
segment("dm_sdram") int		stato_W_spindle;
segment("seg_dmda1") int	probe3d_attivo;	// presenza sensore ir acceso
segment("dm_sdram") int 	SPD_reverse;
segment("dm_sdram") int 	sw_request;			//Richiesta da software
segment("dm_sdram") int 	sw_request_param=0;	//Parametro richiesta da software
segment("dm_sdram") int 	old_sw_request;
segment("dm_sdram") int 	sw_result;
segment("dm_sdram") int 	old_sw_result;
segment("dm_sdram") int 	sw_register[NUM_SW_REGISTER];
segment("dm_sdram") int 	old_sw_register[NUM_SW_REGISTER];
segment("dm_sdram") int 	stato_custom_tool[NUM_CUSTOM_TOOL];
segment("dm_sdram") StatoCN	stato_cn = STATO_NDEF;
segment("dm_sdram") int		stato_ControlloVuoto = SCV_RIPRISTINO;

// T
segment("dm_sdram")	int		time_mandrino_on;
segment("dm_sdram") int		time_status = 0;			//Contatore tempo ultimo cambio di stato (in 20us)
segment("dm_sdram") int		tacca;
segment("dm_sdram") int 	testrq;
segment("dm_sdram") int		torre;
segment("dm_sdram") int 	timer_init;
segment("dm_sdram") int		time;
segment("dm_sdram") int		time1;
segment("dm_sdram") int		time2;
segment("dm_sdram") int		timer0;
segment("dm_sdram") int		timer1;
segment("dm_sdram") int		timer2;
segment("dm_sdram") int		time_kb;
segment("dm_sdram") int		time_alarm;
segment("dm_sdram") int		time_Spindle;
segment("dm_sdram") int		time_send;
segment("dm_sdram") int		time_console;
segment("dm_sdram") int		time_Selettore;
segment("dm_sdram") int		time_Pressione;
segment("dm_sdram") int		cnt_allarme_azionamenti;
segment("dm_sdram") int		cnt_allarme_azionamenti_unmasked;
segment("dm_sdram")	int		time_Inverter;
segment("dm_sdram")	int		time_Flusso;
segment("dm_sdram")	int		time_Temperatura;
segment("dm_sdram")	int		time_Spray;
segment("dm_sdram") int		time_Vuoto;
segment("dm_sdram") int		time_out;
segment("dm_sdram") long	tx_cks;			// checksum dei byte in trasmissione
segment("dm_sdram") int		tx_time;
segment("dm_sdram") int		tx_value;
segment("dm_sdram") int 	timeout_pausa;
segment("dm_sdram") int 	timeout_powerdown = 0;
segment("dm_sdram") int		time_flag_vl;
segment("dm_sdram") TIMEOUT	time_Vacuum;
segment("dm_sdram") int		tabella_offset_parametri[SIZE_TABELLA_OFFSET_PARAMETRI];

// U
segment("dm_sdram") float	Unita_misura;
segment("dm_sdram") int		ucm;			// unità corrente mandrino
segment("dm_sdram") int 	upa_iso;		//Utensile prelievo accessori modificabile da M200

// V
segment("dm_sdram") char	valore_char;
segment("dm_sdram") float	valore_float;
segment("dm_sdram") char 	variabile[SIZEOF_BUFFER]={0};	// buffer per acq. variabile
segment("dm_sdram") char 	valore[SIZEOF_BUFFER]={0};		// buffer per acq. valore
segment("dm_sdram") char 	Value[SIZEOF_BUFFER]={0};
segment("dm_sdram") int		vrs;			// versione fw
segment("dm_sdram") float	vcxa;
segment("dm_sdram") float	vcya;
segment("dm_sdram") float	vcza;
segment("dm_sdram") float	vin;			// velocita' in test
segment("dm_sdram") float	vlh;			// velocita' minima in test e gohome
segment("dm_sdram") float	vlx;			// velocita' limite xy
segment("dm_sdram") float	vlz;			// velocita' limite z
segment("dm_sdram") int		vct_tot;		// nro totale di vettori inseriti
segment("dm_sdram") int		vct_in;			// nro del primo vettore libero da creare
segment("dm_sdram") int		vct_in_prec;
segment("dm_sdram") int		vct_out;		// nro del primo vettore da eseguire
segment("dm_sdram") int		Vtacche[SIZE_VTACCHE];
segment("dm_sdram") float	valori_relativi;
segment("dm_sdram") float	Vel_Z_foratura;
segment("dm_sdram") VETTORE	Vc;				// vettore corrente
segment("dm_sdram") VETTORE Vp;				// vettore precedente
segment("dm_sdram") VETTORE	Vj;				// vettore di posizionamento
segment("seg_dmda1") VETTORE_ASSE Vx[HMA];	// vettore asse
segment("dm_sdram") VETTORE_ASSE_SDRAM Vx2[HMA];	// vettore posizione asse
segment("seg_dmda1")	unsigned char *	vettore_inizio_arresto;
segment("dm_sdram") float	velocita_diasincro;
segment("dm_sdram") float	velocita_probe_lineare;

segment("dm_sdram")  bool 	verifica_checksum;	//flag che abilita la verifica del checksum delle righe iso
												//in arrivo. Abilitato solamente nel caso di comandi \\iso
												//disabilitato nel caso di MDI o comandi ISO inviati singolarmente
	
												
// X
segment("dm_sdram")	float	X_zam;
											
// Y
segment("dm_sdram")	float	ycl;			// trascinamento Y nel carica lastra

// Z
segment("dm_sdram") float	Z_foratura;

segment("dm_sdram")	float foo;


// --------------------------------------------------------------------------------
//	variabili per MC_eldata, MC_elvect, MC_exec_iso
// --------------------------------------------------------------------------------
segment("dm_sdram") float	value;
segment("dm_sdram") float	lunghezza;
segment("dm_sdram") float	inv_lunghezza;

segment("dm_sdram") float	X_value; 	// valori modali ISO
segment("dm_sdram") float	Y_value;
segment("dm_sdram") float	Z_value;
segment("dm_sdram") float	A_value;
segment("dm_sdram") float	B_value;
segment("dm_sdram") float	C_value;
segment("dm_sdram") float	V_value;
segment("dm_sdram") float	W_value;
segment("dm_sdram") float	U_value;
segment("dm_sdram") float	S_value;
segment("dm_sdram") float	F_value;
segment("dm_sdram") float	J_value;
segment("dm_sdram") float	I_value;
segment("dm_sdram") float	K_value;
segment("dm_sdram") float	H_value;
segment("dm_sdram") float	P_value;
segment("dm_sdram") float	R_value;
segment("dm_sdram") float	Q_value;
segment("dm_sdram") float	D_value;
segment("dm_sdram") float	L_value;

segment("dm_sdram") int		G_code;
segment("dm_sdram") float	G_value_f;
segment("dm_sdram") float	G_value_f2;
segment("dm_sdram") int		last_G_code;
segment("dm_sdram") int		T_value;
segment("dm_sdram") float	T_value_f;
segment("dm_sdram") int		M_value;
segment("dm_sdram") int		other_G_code;

segment("dm_sdram") int		nro_suddivisioni;

// ------ LUX

segment("dm_sdram")	int		Iplc;
segment("dm_sdram")	int		Uplc;		// I/O plc
segment("dm_sdram")	int		SC_stato;	// stato servizio di scarico
segment("dm_sdram")	int		SC_req;		// richiesta	>>
segment("dm_sdram")	int		SC_fase;	// fase			>>
segment("dm_sdram")	int		SX_stato;	// stato servizio a sx
segment("dm_sdram")	int		SX_req;
segment("dm_sdram")	int		SX_fase;
segment("dm_sdram")	int		DX_stato;	// stato servizio a dx
segment("dm_sdram")	int		DX_req;
segment("dm_sdram")	int		DX_fase;
segment("dm_sdram")	int		GH_fase;	// fase di gohome

segment("dm_sdram")	int 	IdleProgDataValid1;
segment("dm_sdram")	int 	IdleProgDataValid2;
segment("dm_sdram") char 	file_path[FILE_PATH_SIZE]; //Percorso del file CNC
segment("dm_sdram") int		errore_fuori_mappatura;	//Rileva se l'analisi ha rilevato punti fuori mappatura

segment("dm_sdram") float	shift_z_lettura_calibro = 0;	//modifica impostata da iso del valore di lettura del calibro

//Memorizza se dall'avvio del file sono stati inviati i dati produzione, usato se è abilitata la gestione automatica		
segment("dm_sdram") bool dati_produzione_inviati=false;

//Tempo di inizio stato wait load
segment("dm_sdram") int time_LoadWait=0;


//Timer ciclo parziale, azzerato ad ogni M280, M200 di carico, M270, ecc
segment("dm_sdram") ProductionTimers	pieceTimers = {0};
//Timer ciclo totale, azzerati e trasmessi solo a fine scansione file o interruzzione intermedia
segment("dm_sdram") ProductionTimers	cycleTimers = {0};

segment("dm_sdram") int		pieces_counter;	//Contatore pezzi incrementale da avvio macchina
segment("dm_sdram") int		cycle_pieces_counter;	//Contatore pezzi prodotti nel ciclo macchina corrente

segment("dm_sdram") int		flagAllineaLastre;

//Abilita il controllo della posizione di sicurezza
segment("dm_sdram") bool checkSafetyPosition = false;

segment("dm_sdram") int 	E_acs;	// accessorio corrente in elaborazione


segment("dm_sdram")	int		X_probe_flg = 0; //funzione di tastatura corrente


//Dati di acquisizione realtime dei dati calibro***********************************

//Vettore di CAL_DATA_SIZE posizioni, ogni posizione è riservata per un campionamento di 1ms
segment("seg_dmda1") ContactSensorReadData calReadData[CAL_READ_DATA_SIZE] = {0};
//Indice corrente di lettura
segment("seg_dmda1") unsigned int calReadDataIndex = 0;
//Dimensione del buffer in uso, corrispondente al ritardo di lettura del calibro
segment("seg_dmda1") unsigned int calReadDataSize = 0;
//Tempo dell'ultima lettura, usato per determinare la frequenza di campionamento di 1000Hz
segment("seg_dmda1") int calReadDataTime = 0;
//Puntatore alla funzione attiva
segment("seg_dmda1") void (*calDataFunction)(void) = 0;


//Buffer con ricircolo delle misure effettuate
segment("dm_sdram") ContactSensorData calData[CAL_DATA_SIZE] = {0};
//Indice corrente di calData misurato
segment("dm_sdram") unsigned int calDataIndex = 0;
//Numero di campioni catturati
segment("dm_sdram") unsigned int calDataWritten = 0;

//Variabili globali di appoggio per il calcolo del parametro di interesse
segment("dm_sdram") ContactSensorMeasure calDataMin = {0};
segment("dm_sdram") ContactSensorMeasure calDataMax = {0};
//Indice di tastatura destinazione della funzione in corso
segment("dm_sdram") int calDataTSTIndex = 0;
segment("dm_sdram") int calDataFunctionId = 0;

segment("dm_sdram")	int		X_acs;	// accessorio corrente

segment("dm_sdram") float 	O_value;
segment("dm_sdram") float	E_value;

segment("dm_sdram")	int 	X_executionStatus;	//Mantiene l'esito di comandi ISO, utilizzabile in funzioni IF

segment("dm_sdram")	bool 	X_enableaAdditionalLimitsCheck; //Abilitazione controllo collisioni durante esecuzione ISO
segment("dm_sdram")	bool 	E_enableaAdditionalLimitsCheck;
segment("dm_sdram") bool	cmd_get;
segment("dm_sdram") int 	ace_runtime;	//Maschera runtime allarme encoder per singolo asse

segment("dm_sdram") int 	maz_runtime;

//Posizione ISO corrente in elaborazione ISO
segment("dm_sdram") V9 viso;
//Posizione MACCHINA corrente in elaborazione ISO (comprensivo di offset,correzioni, preset, ecc)
segment("seg_dmda1") V9 vabs;
//Posizione MACCHINA precedente in elaborazione ISO (privo di correzioni e compensazioni applicate in InterpolazioneLineareAbs)
segment("seg_dmda1") V9 vabs0;

segment("dm_sdram") int		time_emergenza = 0;
segment("dm_sdram") int		time_azionamenti;
segment("dm_sdram") int		menu_param;
segment("dm_sdram") int		menu_precedente1 = -1;	// utilizzato per ripristinare il menu precente ad un cambio di visualizzazione
segment("dm_sdram") float	massima_discesa_z_probe;
segment("dm_sdram") float	sollevamento_z_probe;
segment("dm_sdram") float	velocita_probe_3d;
segment("dm_sdram") float	N_value;
segment("dm_sdram")	char*	riga_corrente=0;

segment("dm_sdram") float	ScalaX = 1;		// fattori di scala applicabili da allinea lastra
segment("dm_sdram") float 	ScalaY = 1;		// fattori di scala applicabili da allinea lastra

//Prima trasformazione ISO
segment("dm_sdram") Matrix isoTrans1 = {0};
segment("dm_sdram") int		opz_controllo_curvatura = 1;
segment("dm_sdram") int		opz_controllo_intersezione = 1;
segment("dm_sdram") int 	jog_device;
segment("dm_sdram") bool	blocca_flash = false;
segment("dm_sdram") float 	old_Percent = -1;
segment("dm_sdram") int cnt_resync_usb = 0;
segment("dm_sdram") int usb_bus_dummy = 0;	// solo asm: scrittura fittizia in SDRAM per portare a 0 il bus dati prima di leggere USBRD
// eof


