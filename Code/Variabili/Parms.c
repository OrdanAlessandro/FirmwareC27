// 

#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "Bolina.h"


// [posizioni iniziali] ------------------------------


segment("seg_par")	float	xpi;
segment("seg_par")	float	ypi;
segment("seg_par")	float	zpi;
segment("seg_par")	float	api;
segment("seg_par")	float	bpi;
segment("seg_par")	float	cpi;

segment("dm_sdram") float	xpi_R;
segment("dm_sdram") float	ypi_R;
segment("dm_sdram") float	zpi_R;
segment("dm_sdram") float	api_R;
segment("dm_sdram") float	bpi_R;
segment("dm_sdram")	float	cpi_R;


// [Configurazione assi] -------------------------------


segment("seg_par")	CFG_ASSI cfg_ax[MAX_CFA];

segment("dm_sdram") CFG_ASSI cfg_ax_R[MAX_CFA];


// [posizioni iniziali predefinite] ------------------


segment("seg_par")	POSG	G54[MAX_G54];

segment("dm_sdram") POSG	G54_R[MAX_G54];


// [preset utensile] ---------------------------------


segment("seg_par") int		opp;	// opzioni preset
segment("seg_par") float	asp;	// altezza sensore di preset
segment("seg_par") float	xsp;	// posizione XY del Sensore di Preset
segment("seg_par") float	ysp;
segment("seg_par") float	zsp;	// limite abbassamento Z in rapido
segment("seg_par") float	mdz;	// massima discesa Z
segment("seg_par") float	zes;	// z escursione
segment("seg_par") float	zpr;	// z profondita'
segment("seg_par") float	zam;	// z spessore materiale
segment("seg_par") float	Ram;	// riferimento spessore materiale
segment("seg_par") float	ppA;	// posizione di preset asse A
segment("seg_par") float	ppB;	// posizione di preset asse B

segment("dm_sdram") int		opp_R;
segment("dm_sdram") float	asp_R;
segment("dm_sdram") float	xsp_R;
segment("dm_sdram") float	ysp_R;
segment("dm_sdram") float	zsp_R;
segment("dm_sdram") float	mdz_R;
segment("dm_sdram") float	zes_R;
segment("dm_sdram") float	zpr_R;
segment("dm_sdram") float	zam_R;
segment("dm_sdram") float	Ram_R;
segment("dm_sdram") float	ppA_R;
segment("dm_sdram") float	ppB_R;


// [velocita'] ---------------------------------------


segment("seg_par") float	vxr;	// velocita' xy in rapido mm/sec
segment("seg_par") float	vxi;	// velocita' xy in incisione mm/sec
segment("seg_par") float	vzr;	// velocita' z in rapido mm/sec
segment("seg_par") float	vzi;	// velocita' z in incisione mm/sec

segment("dm_sdram") float	vxr_R;
segment("dm_sdram") float	vxi_R;
segment("dm_sdram") float	vzr_R;
segment("dm_sdram") float	vzi_R;


// [fresa] -------------------------------------------


segment("seg_par") int 		raf;	// ritardo avvio fresa sec
segment("seg_par") int 		vcf;	// velocita' corrente fresa rpm
segment("seg_par") int 		vmf;	// velocita' massima fresa rpm
segment("seg_par") int 		neb;	// abilita nebulizzatore

segment("dm_sdram") int 	raf_R;
segment("dm_sdram") int 	vcf_R;
segment("dm_sdram") int 	vmf_R;
segment("dm_sdram") int 	neb_R;


// [setup] -----------------------------------------


segment("seg_par") int 		opt;	// opzioni
segment("seg_par") int 		lng;	// lingua
segment("seg_par") int 		acs;	// accessori
segment("seg_par") int 		cgm;	// configura gruppo mandrino
segment("seg_par") int		cmu;	// configura magazzino utensile
segment("seg_par") int 		csl;	// configura sistema luxottica
segment("seg_par") int 		cgd;	// configura gruppo diamantatrice

segment("dm_sdram") int 	opt_R;
segment("dm_sdram") int 	lng_R;
segment("dm_sdram") int 	acs_R;
segment("dm_sdram") int 	cgm_R;
segment("dm_sdram") int		cmu_R;
segment("dm_sdram") int 	csl_R;
segment("dm_sdram") int 	cgd_R;


// [multi mandrino] ----------------------------------


segment("seg_par")	MULTI_MANDRINO	MMandrino[MAX_MULTIMANDRINO];

segment("dm_sdram") MULTI_MANDRINO	MMandrino_R[MAX_MULTIMANDRINO];


// [multi incisione] ---------------------------------


segment("seg_par") int		cma;	// conteggio multi incisioni abilitato
segment("seg_par") int		cmi;	// contatore di incisioni in multi
segment("seg_par") int 		nmi;	// numero totale di incisioni in multi
segment("seg_par") int 		rdp;	// richiesta di pausa

segment("seg_par") float	pxp;	// posizione xyz di pausa
segment("seg_par") float	pyp;
segment("seg_par") float	pzp;

segment("dm_sdram") int		cma_R;
segment("dm_sdram") int		cmi_R;
segment("dm_sdram") int 	nmi_R;
segment("dm_sdram") int 	rdp_R;

segment("dm_sdram") float	pxp_R;
segment("dm_sdram") float	pyp_R;
segment("dm_sdram") float	pzp_R;


// [ripetizioni] -------------------------------------


segment("seg_par") int		rpa;	// ripetizioni sul piano abilitato
segment("seg_par") int 		nrx;	// n.ro ripetizioni in X
segment("seg_par") int 		nry;	// n.ro ripetizioni in Y
segment("seg_par") int 		nrz;	// n.ro ripetizioni in Z

segment("seg_par") float	rdx;	// distanza ripetizioni in X
segment("seg_par") float	rdy;	// distanza ripetizioni in Y
segment("seg_par") float	rdz;	// distanza ripetizioni in Z
segment("seg_par") float	qzs;	// quota Z di sicurezza

segment("dm_sdram") int		rpa_R;
segment("dm_sdram") int 	nrx_R;
segment("dm_sdram") int 	nry_R;
segment("dm_sdram") int 	nrz_R;

segment("dm_sdram") float	rdx_R;
segment("dm_sdram") float	rdy_R;
segment("dm_sdram") float	rdz_R;
segment("dm_sdram") float	qzs_R;


// [Cambio Utensile] ---------------------------------


segment("seg_par") int		nmt;	// n.ro massimo torrette
segment("seg_par") int		ntc;	// numero di torretta corrente
segment("seg_par") int		dcl;	// delay on clamp in millisec
segment("seg_par") int		sdc;	// stato del cono
segment("seg_par") int		acu;	// abilita cu

segment("seg_par") float	zdp;	// quota Z di deposito
segment("seg_par") float	zpl;	// quota Z di prelievo
segment("seg_par") float	zsv;	// quota Z di svincolo
segment("seg_par") float	pcA;	// pos asse A x cambio utensile
segment("seg_par") float	pcB;	// pos asse B x cambio utensile
segment("seg_par") int		frA;	// flag rotazione asse A
segment("seg_par") int 		frB;	// flag rotazione asse B

segment("seg_par") TORRETTA Mag_Utensili[MAX_UTENSILI];

segment("dm_sdram") int		nmt_R;
segment("dm_sdram") int		ntc_R;
segment("dm_sdram") int		dcl_R;
segment("dm_sdram") int		sdc_R;
segment("dm_sdram") int		acu_R;

segment("dm_sdram") float	zdp_R;
segment("dm_sdram") float	zpl_R;
segment("dm_sdram") float	zsv_R;
segment("dm_sdram") float	pcA_R;
segment("dm_sdram") float	pcB_R;
segment("dm_sdram") int		frA_R;
segment("dm_sdram") int		frB_R;

segment("dm_sdram") TORRETTA Mag_Utensili_R[MAX_UTENSILI];


// [Allarmi] -----------------------------------------


segment("seg_par") int		cka;	// controllo allarmi
segment("seg_par") int		saz;	// stato allarmi
segment("seg_par") int		maz;	// maschera allarmi

segment("dm_sdram") int		cka_R;
segment("dm_sdram") int		saz_R;
segment("dm_sdram") int		maz_R;


// [Assi di rotazione] -------------------------------


segment("seg_par") int		aar;	// Abilita Assi di Rotazione
segment("seg_par") int		sABC;	// Assegnazione IV asse=B

segment("seg_par") float	sgA;	// Segno IV Asse=+
segment("seg_par") float	sgB;	// Segno V Asse=+
segment("seg_par") float	sgC;	// Segno VI Asse=+
segment("seg_par") float	sgV;	// segno asse V
segment("seg_par") float	sgW;	// segno asse W

segment("seg_par") float	p0A;	// pos asse A
segment("seg_par") float	p0B;	// pos asse B
segment("seg_par") float	p0C;	// pos asse C
segment("seg_par") float	p0V;	// pos asse V
segment("seg_par") float	p0W;	// pos asse W

segment("seg_par") float	cxa;	// centro asse A valore x
segment("seg_par") float	cya;	// centro asse A valore y
segment("seg_par") float	cza;	// centro asse A valore Z

segment("dm_sdram") int		aar_R;
segment("dm_sdram") int		sABC_R;

segment("dm_sdram") float	sgA_R;
segment("dm_sdram") float	sgB_R;
segment("dm_sdram") float	sgC_R;
segment("dm_sdram") float	sgV_R;
segment("dm_sdram") float	sgW_R;
segment("dm_sdram") float	p0A_R;
segment("dm_sdram") float	p0B_R;
segment("dm_sdram") float	p0C_R;
segment("dm_sdram") float	p0V_R;
segment("dm_sdram") float	p0W_R;

segment("dm_sdram") float	cxa_R;
segment("dm_sdram") float	cya_R;
segment("dm_sdram") float	cza_R;


// [Stato out Port] ------------------------------------


segment("seg_par")	int		rout1;
segment("seg_par") 	int		rout2;

segment("dm_sdram")	int		rout1_R;
segment("dm_sdram")	int		Rout2_R;


// [Tavola rotante] ------------------------------------


segment("seg_par")	int		Dly1;
segment("seg_par") 	int		Dly2;
segment("seg_par") 	int		Dly3;

segment("dm_sdram")	int		Dly1_R;
segment("dm_sdram")	int		Dly2_R;
segment("dm_sdram")	int		Dly3_R;


// [Diamantatrice] -------------------------------------


segment("seg_par")	float	oxd; 		// offset xy dia
segment("seg_par")	float	oyd;
segment("seg_par")	float	rgd;		// raggio
segment("seg_par")	float	od1; 		// offset utensile dia
segment("seg_par")	float	od2;
segment("seg_par")	float	od3;
segment("seg_par")	float	pd1; 		// preset multi utensile
segment("seg_par")	float	pd2;
segment("seg_par")	float	pd3;
segment("seg_par")	float	pdz;
segment("seg_par")	float	psx; 		// pos di sgancio xzc
segment("seg_par")	float	psy;
segment("seg_par")	float	psz;
segment("seg_par")	float	psa;
segment("seg_par")	float	psb;
segment("seg_par")	float	psc;

segment("seg_par")	int 	nud;

segment("dm_sdram")	float	oxd_R;
segment("dm_sdram")	float	oyd_R;
segment("dm_sdram")	float	rgd_R;
segment("dm_sdram")	float	od1_R;
segment("dm_sdram")	float	od2_R;
segment("dm_sdram")	float	od3_R;
segment("dm_sdram")	float	pd1_R;
segment("dm_sdram")	float	pd2_R;
segment("dm_sdram")	float	pd3_R;
segment("dm_sdram")	float	pdz_R;
segment("dm_sdram")	float	psx_R;
segment("dm_sdram")	float	psy_R;
segment("dm_sdram")	float	psz_R;
segment("dm_sdram")	float	psa_R;
segment("dm_sdram")	float	psb_R;
segment("dm_sdram")	float	psc_R;
segment("dm_sdram") int 	nud_R;


// [Time] ----------------------------------------------


segment("seg_par")	int 	TTM;		// tempo totale macchina
segment("dm_sdram") int 	TTM_R;


// [carica anelli] -------------------------------------


segment("seg_par")	float	CA_poslav_X;
segment("seg_par")	float	CA_poslav_Y;
segment("seg_par")	float	CA_poslav_Z;
segment("seg_par")	float	CA_poslav_A;
segment("seg_par")	float	CA_poslav_C;
segment("seg_par")	float	CA_pospre_X;
segment("seg_par")	float	CA_pospre_Y;
segment("seg_par")	float	CA_pospre_Z;
segment("seg_par")	float	CA_pospre_A;
segment("seg_par")	float	CA_pospre_C;
segment("seg_par")	float	CA_posdep_X;
segment("seg_par")	float	CA_posdep_Y;
segment("seg_par")	float	CA_posdep_Z;
segment("seg_par")	float	CA_posdep_A;
segment("seg_par")	float	CA_posdep_C;

segment("dm_sdram")	float	CA_poslav_X_R;
segment("dm_sdram")	float	CA_poslav_Y_R;
segment("dm_sdram")	float	CA_poslav_Z_R;
segment("dm_sdram")	float	CA_poslav_A_R;
segment("dm_sdram")	float	CA_poslav_C_R;
segment("dm_sdram")	float	CA_pospre_X_R;
segment("dm_sdram")	float	CA_pospre_Y_R;
segment("dm_sdram")	float	CA_pospre_Z_R;
segment("dm_sdram")	float	CA_pospre_A_R;
segment("dm_sdram")	float	CA_pospre_C_R;
segment("dm_sdram")	float	CA_posdep_X_R;
segment("dm_sdram")	float	CA_posdep_Y_R;
segment("dm_sdram")	float	CA_posdep_Z_R;
segment("dm_sdram")	float	CA_posdep_A_R;
segment("dm_sdram")	float	CA_posdep_C_R;


// [tastatore] -------------------------------------


segment("seg_par")	int		probe_flag;
segment("seg_par")	int		probe_addr;
segment("seg_par")	float	probe_X;
segment("seg_par")	float	probe_Y;
segment("seg_par")	float	probe_Z;
segment("seg_par")	float	probe_zrapido;
segment("seg_par")	float	probe_zlimite;
segment("seg_par")	float	probe_zsic;
segment("seg_par")	float	probe_tolleranza_ricerca_centro;
segment("seg_par")	DAA		daa_data[MAX_DAA];

segment("dm_sdram")	int		probe_flag_R;
segment("dm_sdram")	int		probe_addr_R;
segment("dm_sdram")	float	probe_X_R;
segment("dm_sdram")	float	probe_Y_R;
segment("dm_sdram")	float	probe_Z_R;
segment("dm_sdram")	float	probe_zrapido_R;
segment("dm_sdram")	float	probe_zlimite_R;
segment("dm_sdram")	float	probe_zsic_R;
segment("dm_sdram")	float	probe_tolleranza_ricerca_centro_R;
segment("dm_sdram")	DAA		daa_data_R[MAX_DAA];


// [Satinatrice] ---------------------------------------


segment("seg_par")	float	satin_X;
segment("seg_par")	float	satin_Y;
segment("seg_par")	float	satin_Z20;
segment("seg_par")	float	satin_Z21;
segment("seg_par")	float	satin_Z22;
segment("seg_par")	float	satin_Z23;

segment("dm_sdram")	float	satin_X_R;
segment("dm_sdram")	float	satin_Y_R;
segment("dm_sdram")	float	satin_Z20_R;
segment("dm_sdram")	float	satin_Z21_R;
segment("dm_sdram")	float	satin_Z22_R;
segment("dm_sdram")	float	satin_Z23_R;


// [mappatura renishaw] -------------------------------


segment("seg_par")	int	Map_enable;		// mappatura abilitata = 0xaa

segment("seg_par")	long double ra;		// Risoluzione esplosione G1,G2,G3 [mm]

segment("seg_par")	long double esx;	// Errore scala X [ppm]
segment("seg_par")	long double esy;	// Errore scala Y [ppm]
segment("seg_par")	long double esz;	// Errore scala Z [ppm]

segment("seg_par")	long double cos_eo_xy;	// Seno e coseno dell'errore di ortogonalità
segment("seg_par")	long double sin_eo_xy;
segment("seg_par")	long double sin_eo_xz;
segment("seg_par")	long double cos_eo_xz;
segment("seg_par")	long double sin_eo_yz;
segment("seg_par")	long double cos_eo_yz;

segment("seg_par")	CIRCLE c_erx_xy;	// Arco di correzione linearità asse X piano XY
segment("seg_par")	CIRCLE c_ery_xy;	// Arco di correzione linearità asse Y piano XY
segment("seg_par")	CIRCLE c_erx_xz;	// Arco di correzione linearità asse X piano XZ
segment("seg_par")	CIRCLE c_erz_xz;	// Arco di correzione linearità asse Z piano XZ
segment("seg_par")	CIRCLE c_ery_yz;	// Arco di correzione linearità asse Y piano YZ
segment("seg_par")	CIRCLE c_erz_yz;	// Arco di correzione linearità asse Z piano YZ

segment("dm_sdram")	int	Map_enable_R;
segment("dm_sdram")	long double ra_R;

segment("dm_sdram")	long double esx_R;
segment("dm_sdram")	long double esy_R;
segment("dm_sdram")	long double esz_R;

segment("dm_sdram")	long double cos_eo_xy_R;
segment("dm_sdram")	long double sin_eo_xy_R;
segment("dm_sdram")	long double sin_eo_xz_R;
segment("dm_sdram")	long double cos_eo_xz_R;
segment("dm_sdram")	long double sin_eo_yz_R;
segment("dm_sdram")	long double cos_eo_yz_R;

segment("dm_sdram")	CIRCLE c_erx_xy_R;
segment("dm_sdram")	CIRCLE c_ery_xy_R;
segment("dm_sdram")	CIRCLE c_erx_xz_R;
segment("dm_sdram")	CIRCLE c_erz_xz_R;
segment("dm_sdram")	CIRCLE c_ery_yz_R;
segment("dm_sdram")	CIRCLE c_erz_yz_R;


// [sensore a forcella] -------------------------------


segment("seg_par") float	sf_xpos;	
segment("seg_par") float	sf_ypos;
segment("seg_par") float	sf_apos;
segment("seg_par") float	sf_bpos;
segment("seg_par") float	sf_cpos;
segment("seg_par") float	sf_discesaZ;
segment("seg_par") float	sf_spessore;
segment("seg_par") float	sf_offset;
segment("seg_par") int		sf_dly;

segment("dm_sdram") float	sf_xpos_R;	
segment("dm_sdram") float	sf_ypos_R;
segment("dm_sdram") float	sf_apos_R;
segment("dm_sdram") float	sf_bpos_R;
segment("dm_sdram") float	sf_cpos_R;
segment("dm_sdram") float	sf_discesaZ_R;
segment("dm_sdram") float	sf_spessore_R;
segment("dm_sdram") float	sf_offset_R;
segment("dm_sdram") int		sf_dly_R;


// --- F29 ---------------------------------------------


segment("seg_par")	float	pos_carico_A;
segment("seg_par")	float	pos_carico_B;

segment("dm_sdram") float 	pos_carico_A_R;
segment("dm_sdram") float 	pos_carico_B_R;


// [sequenza di home sw] -------------------------------


segment("seg_par")	char	SQS[20];	// sequenza di home sw

segment("dm_sdram")	char	SQS_R[20];


// -----------------------------------------------------
segment("seg_par")	float	tpu;

segment("dm_sdram") float 	tpu_R;

segment("seg_par")	CFG_VEL cfg_v;
segment("dm_sdram")	CFG_VEL cfg_vR;


// [offset IML/guilloche] -------------------------------------

segment("seg_par")	int		satin_flag;
segment("seg_par")	float	satin_offset_x;
segment("seg_par")	float	satin_offset_y;

segment("dm_sdram")	int		satin_flag_R;
segment("dm_sdram")	float	satin_offset_x_R;
segment("dm_sdram")	float	satin_offset_y_R;

// [calibro lineare] -------------------------------------


segment("seg_par")	int		cage_axis;
segment("seg_par")	float	cage_X;
segment("seg_par")	float	cage_Y;
segment("seg_par")	float	cage_Z;
segment("seg_par")	float	cage_zrapido;
segment("seg_par")	float	cage_zlimite;
segment("seg_par")	float 	cage_pos_allarme=9;

segment("dm_sdram")	int		cage_axis_R;
segment("dm_sdram")	float	cage_X_R;
segment("dm_sdram")	float	cage_Y_R;
segment("dm_sdram")	float	cage_Z_R;
segment("dm_sdram")	float	cage_zrapido_R;
segment("dm_sdram")	float	cage_zlimite_R;
segment("dm_sdram")	float 	cage_pos_allarme_R;


// [probe 3d] -------------------------------------
segment("seg_par")	int		probe3d_flag;
segment("seg_par")	int		probe3d_tool;
segment("seg_par")	float	probe3d_preset;
segment("seg_par")	float	probe3d_offset_X;
segment("seg_par")	float	probe3d_offset_Y;

segment("dm_sdram")	int		probe3d_flag_R;
segment("dm_sdram")	int		probe3d_tool_R;
segment("dm_sdram")	float	probe3d_preset_R;
segment("dm_sdram")	float	probe3d_offset_X_R;
segment("dm_sdram")	float	probe3d_offset_Y_R;

// [Preset calibro] --------------------------------------


//Abilitazione
segment("seg_par") 	int pcal_flag;
//Posizioni preset
segment("seg_par")	float pcal_x;
segment("seg_par")	float pcal_y;
segment("seg_par")	float pcal_a;
segment("seg_par")	float pcal_b;
//Z rapido
segment("seg_par")	float pcal_zr;
//Z limite
segment("seg_par")	float pcal_zl;
//Altezza sensore preset rispetto 0 macchina
segment("seg_par")	float pcal_h;
	
segment("dm_sdram") int	  pcal_flag_R;
//Posizioni di preset
segment("dm_sdram")	float pcal_x_R;
segment("dm_sdram")	float pcal_y_R;
segment("dm_sdram")	float pcal_a_R;
segment("dm_sdram")	float pcal_b_R;
//Z rapido
segment("dm_sdram")	float pcal_zr_R;
//Z limite
segment("dm_sdram")	float pcal_zl_R;
//Altezza sensore preset rispetto 0 macchina
segment("dm_sdram")	float pcal_h_R;

//Numero schede di IO
segment("seg_par") 	int nio;
segment("dm_sdram") int nio_R;

//Ritardo lettura calibro
segment("seg_par") float cage_delay = 0;
segment("dm_sdram") float cage_delay_R;

//Utensili personalizzati
segment("seg_par") CUSTOM_TOOL custom_tool[NUM_CUSTOM_TOOL];
segment("dm_sdram") CUSTOM_TOOL custom_tool_R[NUM_CUSTOM_TOOL];

//Uscite reset PLC
segment("seg_par") 	int rpl;
segment("dm_sdram") int rpl_R;

//Utensile da prelevare per utilizzo accessori: minidia, lama, diamantatrice, satinatrice, martellatore
segment ("seg_par")  int	upa;
segment ("dm_sdram")  int	upa_R;

//vrs 20190409 Parametri personalizzati
segment("seg_par") CUSTOM_PARAMETER custom_par[NUM_CUSTOM_PAR];
segment("dm_sdram") CUSTOM_PARAMETER custom_par_R[NUM_CUSTOM_PAR];

//vrs 20220513 Data versione del firmware: salvato per individuare la condizione di aggiornamento firmware!
segment("seg_par")  int fvrs;
segment("dm_sdram")  int fvrs_R;

//tool associato al tastatore
segment("seg_par")	int		probe_tool; //0=default(T7),>0 indica l'utensile da usare,<0 nessun utensile
segment("dm_sdram")	int		probe_tool_R;

//Numero utensile satinatrice (utilizzato nella visualizzazione del preset in JOG)
segment("seg_par")  int nus;
segment("dm_sdram")  int nus_R;

segment ("seg_par") int	flv;	// flag configurazione pompa a vuoto
segment ("dm_sdram") int	flv_R;

segment("seg_par") int atp;			//abilitazioni timer produzione e conteggio cicli
segment("dm_sdram") int atp_R;

// [IF25] ----------------------------------------------
					
segment("seg_par")	float	Asx;	// pos asse A asta SX
segment("seg_par")	float	Adx;	// pos asse A asta DX
segment("seg_par")	float	Bsx;	// pos asse B asta SX
segment("seg_par")	float	Bdx;	// pos asse B asta DX
segment("seg_par")	float	Hsx;	// spessore materiale asta SX
segment("seg_par")	float	Hdx;	// spessore materiale asta DX
segment("seg_par")	float	Apc;	// pos di carico A
segment("seg_par")	float	Bpc;	// pos di carico B
segment("seg_par")	float	Ypc;	// pos di carico Y
segment("seg_par")	float	Zpc;	// pos di carico Z

segment("dm_sdram")	float	Asx_R;
segment("dm_sdram")	float	Adx_R;
segment("dm_sdram")	float	Bsx_R;
segment("dm_sdram")	float	Bdx_R;
segment("dm_sdram")	float	Hsx_R;
segment("dm_sdram")	float	Hdx_R;
segment("dm_sdram")	float	Apc_R;
segment("dm_sdram")	float	Bpc_R;
segment("dm_sdram")	float	Ypc_R;
segment("dm_sdram")	float	Zpc_R;

//20241212
segment("seg_par") int timeout_attesa_carico; //Timeout attesa carico in secondi
segment("dm_sdram") int timeout_attesa_carico_R;

//04/06/2025 Parametri offset dia lama
segment("seg_par")	int		t99_flag;
segment("seg_par")	float	t99_X;
segment("seg_par")	float	t99_Y;

segment("dm_sdram")	int		t99_flag_R;
segment("dm_sdram")	float	t99_X_R;
segment("dm_sdram")	float	t99_Y_R;


//Tastatore, continua
segment("seg_par")	float	probe_massima_ricerca;
segment("dm_sdram")	float	probe_massima_ricerca_R;

//20260302
//Safety position
segment("seg_par") V9 safety_position;
segment("dm_sdram") V9 safety_position_R;

//20260807 Limiti aggintivi movimento assi
segment("seg_par") COLLISION_BOX collision_box[NUM_COLLISION_BOX];
segment("dm_sdram") COLLISION_BOX collision_box_R[NUM_COLLISION_BOX];

//^^^^^^^^^^^^^^ Aggiungere nuovi parametri qui sopra ^^^^^^^^^^^^^^^^^^^

segment("seg_par")	int		cksumm;
segment("dm_sdram") int 	cksumm_R;

segment("seg_par") int 	fill[10];	// riempitivo


// [FINE]

