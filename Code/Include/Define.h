#ifndef DEFINE_H
#define DEFINE_H

// ----------------------------------------------------------------
//
//					CONFIGURAZIONE HW
//
// ----------------------------------------------------------------

#define DATA_LOADER			20261215

//Definito in data 20250228 per ridurre la dimensione della flash!
#define COMPACT_MEMORY

#define PLC_MODBUS_ADDRESS	1

// configura gruppo mandrino (cgm)

#define TGM_MONO			14
#define TGM_ATC				24
#define TGM_MULTI			34
#define TGM_MULTI_PNEU		44

// usate in Gruppo_Mandrino(int flag)

#define	GM_ARRESTO			65			// arresto tutti i gruppi
#define	GM_ARRESTO_ACS		66			// arressto di tutti i gruppi e accessori, solleva tastatori, ecc
#define	GM_START			75			// avvio gruppo mandrino in uso
#define	GM_PAUSA			85			// arresto gruppo mandrino in pausa
#define	GM_ALLARME			95			// arresto tutti i gruppi per allarme

// configura magazzino utensili (cmu)

#define TMU_STD				11
#define TMU_GS				22
#define TMU_DS				33
#define TMU_VPE				44

// configura diamantatrice (cgd)

#define	GD_DIASTD_C			100			// diamantatrice standard asse CV non CU
#define	GD_DIASTD_A			123			// diamantatrice standard asse A
#define	GD_DIASTD_B			132			// diamantatrice standard asse B
#define	GD_DIACU			321			// diamantatrice cu
#define	GD_DIALAMA			231			// diamantatrice lama

// configura accessori (acs)

#define Tastatore			0x00001
#define Satinatrice			0x00002
#define Guillocher			0x00004
#define Rototavola			0x00008
#define	Cambio_anelli		0x00010
#define Giratubo			0x00020
#define Controllo_morse		0x00040
#define	Pompa_vuoto			0x00080
#define Carica_lastra		0x00100
#define Carica_lastra2		0x00200
#define Carica_lastra3		0x00400
#define Morse_pneumatiche	0x00800
#define Sensore_Forcella	0x01000
#define Laser				0x02000
#define Caricatore_Yumi		0x04000

// configura carica lastra (ccl)

#define CL_PORTELLO			56
#define CL_NO_PORTELLO		67
#define CL_RULLI			78

// configura macchine speciali (csl)

#define CSL_F25			25
#define CSL_F29			29
#define CSL_CL			35
#define CSL_F1TRS		45	//F1 TRS
#define CSL_F1TRM		46	//F1 TRS bascule motorizzate: shifta V su Y, W su Z

// gruppo mandrino in uso

#define UC_DIASTD_C		4
#define UC_SPINDLE		33
#define UC_MSPINDLE		34
#define UC_MPNEUSPINDLE	35
#define UC_DIASTD_A		36
#define UC_DIASTD_B		37
#define UC_DIACU		38
#define UC_DIALAMA		39
#define UC_SATINATRICE	40
#define UC_GUILLOCHER	41
#define UC_CUSTOM_TOOL	42


//Flag ipa
#define ipa_enable			0x01
#define ipa_send_pos_assi	0x02
#define ipa_send_IO			0x04
#define ipa_send_caliper	0x08
#define	ipa_send_dist		0x10
#define ipa_send_subp		0x20
#define ipa_send_status		0x40

//-----------------------------------------------
//- 			SOTTOPROGRAMMI 					-
//-----------------------------------------------
#define	SPAZIOXPGR				30*1024	//Dimensione della memoria flash dedicata ai sottoprogrammi
#define SIZE_BLOCCO_SOTTOPROGRAMMA	500	//Dimensione del blocco sottoprogramma (informazioni sul blocco + comandi sottoprogramma)
#define SIZE_INFO_SOTTOPROGRAMMA (sizeof(char)+sizeof(short)+sizeof(int))//Dimensione delle informazioni aggiungive al sottoprogramma (numero sottoprogarmma, numero byte, checksum)
#define SIZE_COMANDI_SOTTOPROGRAMMA	(SIZE_BLOCCO_SOTTOPROGRAMMA-SIZE_INFO_SOTTOPROGRAMMA)	//Dimensione della sola area comandi
#define MAX_SOTTOPROGRAMMI		((int)(SPAZIOXPGR/SIZE_BLOCCO_SOTTOPROGRAMMA))	//61: Numero massimo di sottoprogrammi memorizzabili

#define	SPAZIOXREF				2048	//Dimensione della memoria flash dedicata ai reference io
#define	SPAZIORES				SPAZIOXPGR+SPAZIOXREF	//Dimensione della memoria flash dedicata ai residenti

#define SIZE_BLOCCO_REFERENCE	(4*sizeof(int))
#define MAX_REFERENCE			((int)(SPAZIOXREF/SIZE_BLOCCO_REFERENCE))	//Numero massimo di sottoprogrammi memorizzabili = 512

#define	SIZE_TABELLA_OFFSET_PARAMETRI	32 	//In data 02/01/2023 c'erano npar = 1077 parametri
											//In data 24/08/2026 c'erano npar = 1292 parametri ==> Mamtenendo la tabella a 32 entry, posso comunque fare circa 25 salvataggi prima di riciclare
											//l'area A flash parametri ha dimensione (END_ADDR_DATA=0x020eFFFF)-(START_ADDR_DATA=0x020d0000)+1 = 131072 Byte	// dati
											//==> spazio parametri + tabella indici = 30*1077*4+30*4 = 129360. Imposto a 32 per memorizzare il marcatore "FARO"
											//e avere margine
											
											
//Dimensione effettivamente occupata in flash dai residenti:
//sottoprogrammi = MAX_SOTTOPROGRAMMI * (1+2+4 + 497*(1)) = 61 * (7 + 497) = 30744 (usato al 50%)
//reference = MAX_REFERENCE * (2+1+2+1) = 512 * 6 = 3072 (usato al 50%)
//TOT = 33816 byte su una memoria disponibile di 65.535 ==> almeno 30000 byte disponibili

//Al 24/08/2026 sarebbe possibile recuperare il 50% dell'area parametri e il 50% dell'area residenti per un totale di 98302 byte
				
#define M_FIRST_SUBPROGRAM		9001
#define	M_HOMING				9001
#define	M_FINE_JOG				9002
#define	M_APRE_MAGUT			9003
#define	M_CHIUDE_MAGUT			9004

#define	M_DEPOSITO_UT			9005
#define	M_PRELIEVO_UT			9006
#define	M_CAMBIO_UT				9007
#define	M_PRESET_UT				9008

#define	M_AVVIO_LASTRA			9009
#define	M_CARICA_LASTRA_Y		9010
#define	M_CARICA_LASTRA_RULLI	9011

#define	M_AVVIO_ANELLO			9012
#define	M_SCARICO_ANELLO		9013
#define	M_DEPOSITO_ANELLO		9014
#define	M_PRELIEVO_ANELLO		9015
#define	M_CARICO_ANELLO			9016

#define	M_DIA_CAMBIO_UT			9017
#define	M_HOMING_ASSE_B			9018
#define	M_HOMING_ASSE_C			9019
#define	M_POS_ASSI_JOG			9020
#define	M_ARRESTO_LAMA			9021
#define	M_AVVIO_LAMA			9022

#define	M_ISO_M200				9023
#define	M_ISO_M201				9024
#define	M_ISO_M202				9025
#define	M_ISO_M203				9026
#define	M_ISO_M204				9027
#define	M_ISO_M205				9028
#define	M_ISO_M206				9029
#define	M_ISO_M207				9030
#define	M_ISO_M208				9031
#define	M_ISO_M209				9032
#define	M_IDLE_1				9033
#define	M_IDLE_2				9034

//Aggiornare l'indice dell'ultimo sottoprogramma!!!!
#define M_LAST_SUBPROGRAM		9034



//Spazio Vettori ISO


#define SPAZIO_SEG_VECT	(0x00820000-0x00478b74) //Da LDF					
#define SPAZIO_VETTORI_ISO (SPAZIO_SEG_VECT-SPAZIOXPGR-SPAZIOXREF)
	
// area vettori. 3830924 word 32bit, utilizzati dai reference, dai sottoprogrammi e dalla memoria vettori:
// reference+sottoprogrammi = 31744 word da 32bit
// ==> nro_max_vettori = floor((3830924-31744)/sizeofvect) = 77534

#define	nro_max_vettori		(SPAZIO_VETTORI_ISO/sizeofvect) //77500				
#define	limite_max_vettori	(nro_max_vettori-100)	// limite max n.ro di vettori in fifo


//-----------------------------------------------
//- 		define.h 							-
//-----------------------------------------------

#define	HMA	8		// how many axes
#define	SFA	8		// space for axes


#define	Ax	0		// indici x il vettore asse
#define	Ay	1
#define	Az	2
#define	Aa	3
#define	Ab	4
#define	Ac	5
#define	Av	6
#define	Aw	7

#define	bAx	(1<<(Ax))		// indici x il vettore asse
#define	bAy	(1<<(Ay))
#define	bAz	(1<<(Az))
#define bAa	(1<<(Aa))
#define bAb	(1<<(Ab))
#define	bAc	(1<<(Ac))
#define	bAv	(1<<(Av))
#define	bAw	(1<<(Aw))

// ------------------------------------------- STATUS FLAGS


#define pos_home				0x0001	// posizione di home conosciuta
#define stato_inattivo			0x0002
#define stato_run				0x0004
#define	stato_pausa				0x0008
#define	stato_test				0x0010
#define	stato_gohome			0x0020
#define	stato_emergenza			0x0040
#define	stato_ciclo				0x0080	// stato ciclo: rimane alto anche nel passaggio tra ripetizioni o multilavorazione
#define	ex_stato_setting		0x0100	// Non usato più
#define	stato_load				0x0200	// stato di carico attivabile in M200, attivo in M217
#define	stato_inerziali_attivi	0x0400

#define	clear_stato_test		(~stato_test)
#define	clear_stato_run			((~stato_run) & (~stato_load))
#define	clear_stato_gohome		(~stato_gohome)
#define	clear_stato_inattivo	(~stato_inattivo)
#define	clear_stato_pausa		(~stato_pausa)
#define ex_clear_stato_setting		(~ex_stato_setting)

// ------------------------------------------- REQUEST FLAGS


#define	rqhome				1			// riporta gli assi in Home
#define	rqstop				2			// arresto immediato
#define	rqrun				3			// avvia incisione
#define	rqtest				4			// attiva/termina jog
#define	rq_pause			5			// attiva/termina lo stato di pausa
#define	rq_restore_xy		6			// ripristino posizione xy [in jog]
#define	rq_update			7			// aggiorna la posizione iniziale [in jog]

#define	rq_preset_all		12
#define	rq_set_pneu_spindle	13
#define	rq_preset			14			// preset utensile [in jog]
#define	rq_preset_cu		15			// preset utensile cu
#define	rq_preset_cu_all	16			// preset di tutti gli utensili
#define	rq_load				17			// prelievo utensile
#define	rq_unload			18			// deposito utensile
#define	rq_change			19			// deposito & prelievo
#define	rq_clamp			20			// toggle clamp
#define	rq_move_mag			21			// movimento magazzino
#define	rq_vfresa			22			// variazione vel. fresa
#define	rq_fresa			23			// on/off fresa
#define	rq_aggiorna_dati	24			// aggiornamento dati a video
#define	rq_emergenza		25			// attiva lo stato di emergenza
#define	rq_gohome			26
#define	rq_move_xy			27			// muove assi xy in posizione iniziale
#define	rq_restore_parm		28			// ripristina parametri da flash
#define	rq_save_parm		29			// salva parametri su flash
#define	rq_ruota_tavola		30			// ruota tavola rotante
#define	rq_home_tavola		31			// muovi tavola in home
#define	rq_aziona_morsa		32			// aziona morsa
#define	rq_aziona_scarico	33			// aziona scarico
#define	rq_stop_run			34			// interrompi lo stato di run
#define	rq_cambio_ut_dia_96	35			// cambio utensile diamantatrice
#define	rq_cambio_ut_dia_97	36
#define	rq_cambio_ut_dia_98	37
#define	rq_allinea_lastra1	38			// allineamento lastra
#define	rq_allinea_lastra2	39
#define	rq_allinea_lastra3	40
#define	rq_mappa_lastra		41			// mappatura lastra
#define rq_mappa_lastra_cage 42			// mappatura lastra con calibro
#define	rq_jma				43			// richiesta movimento assi in jog
#define	rq_jpreset			44			// richiesta preset in jog
#define	rq_jxmeno			45
#define	rq_jxpiu			46
#define	rq_jymeno			47
#define	rq_jypiu			48
#define	rq_agg_pos			49

// rq da terminale video
#define	rq_term_on			51			// terminale aperto
#define	rq_term_off			52			// terminale chiuso
#define	rq_term_M			53			// M
#define	rq_term_UP			54			// ^
#define	rq_term_E			55			// E
#define	rq_term_J			56			// J
#define	rq_term_A			57			// A
#define	rq_term_mm			58			// >||<
#define	rq_term_V			59			// V
#define	rq_term_Cu			60			// Cu
#define	rq_term_Put			61			// Put
#define	rq_term_Pc			62			// Pc
#define	rq_term_S			63			// S

// rq tastatore pneumatico
#define	rq_preset_calibro	64
#define	rq_ricerca_foro		65
#define	rq_calcolo_h		66
#define rq_ricerca_cilindro	67
#define	rq_contatto_calibro	68
#define rq_prelievo_tastatore3d 69

// rq cambio anello
#define	rq_can_manuale		70
#define	rq_can_scarico		71
#define	rq_can_carico		72
#define	rq_can_deposito		73
#define	rq_can_prelievo		74

// rq giratubo
#define	rq_gtubo_manuale	80
#define	rq_gtubo_libera		81
#define	rq_gtubo_blocca		82
#define	rq_gtubo_avanti		83
#define	rq_gtubo_indietro	84

// rq carica_lastra
#define	rq_carica_lastra	85

//Richiesta di pausa proveniente da Check_Allarmi
#define  	rq_pause_alarm		86

// rq_controllo_morse
#define rq_carrodx_carico	89
#define rq_carrodx_lavoro	90
#define rq_carrosx_carico	91
#define rq_carrosx_lavoro	92

#define rq_get_sequenza_vettori	96
#define rq_get_mappatura_lastra	97
#define rq_get_mappatura		98
#define rq_get_iso				99

// rq sensore a forcella
#define	rq_sensf_assi		100
#define	rq_sensf_offset		101
#define	rq_sensf_fine		102

#define rq_home_confermato	103

// rq custom tool
#define rq_custom_tool_on_off	104
#define rq_custom_tool_preset	105

#define rq_agg_h				106

#define rq_ricerca_foro_tastatore3d 107
#define rq_ricerca_cilindro_tastatore3d 108
#define rq_contatto_Z_tastatore3d 109



// ------------------------------------------- PLC ADDRESS


#define	cl_plc_addr		1				// plc carica lastra
#define	cm_plc_addr		2				// plc controllo morse
#define	ca_plc_addr		3				// plc cambio anelli



//Richieste operazioni da software
#define srq_first				0
#define srq_null				0
#define srq_cmd_stop			1
#define srq_cmd_gohome			2
#define srq_cmd_start			3
#define srq_cmd_check_tool		4
#define srq_cmd_preset_tool		5
#define	srq_cmd_pause			6
#define	srq_cmd_continue		7
#define	srq_cmd_load_iso		8
#define	srq_cmd_start_procedure	9
#define	srq_cmd_null_status		10		//Implementato in F16 per settare stato nullo
#define srq_cmd_jog				11
#define srq_cmd_idle_status		12	//Porta in attesa senza passare per forza per home
#define srq_cmd_stop_as_is		13	//Ferma senza disattivare pneumatismi, alzare Z, ecc
#define srq_last				13

// ------------------------------------------- CMD FLAGS


#define cmd_agg_par_motori		1		// aggiorna parametri motori
#define cmd_pos_assi			2		// richiesta pos assi
#define cmd_pos_assi_ok			3		// pos assi inviata
#define	cmd_req_io				4		// richiesta io
#define	cmd_stop_tx_file		5		// arresta tx file


// ------------------------------------------- opzioni

#define	opt_dvl						0x00000001			// disabilita volantino
#define	opt_vis						0x00000002			// velocita' in mm/sec
#define	opt_ssp						0x00000004			// salva sempre pos iniziali
#define	opt_wmap					0x00000008			// disabilita warm-up
#define	opt_rpe						0x00000010			// ripristino da emergenza
#define	opt_dTv						0x00000020			// disabilita selezione T da volantino
#define	opt_Map						0x00000040			// abilita mappatura
#define	opt_SpF						0x00000080			// salva parametri in flash
#define	opt_mop						0x00000100			// modalità operatore
#define	opt_GB						0x00000200			// abilita filtro GB
//#define opt_laser_ex				0x00000400			(ex opt_laser_ex FDC)
#define opt_conferma				0x00000800			// richiesta conferma messaggi di errore
//#define opt_start_home			0x00001000			// lo start fa solo stop da operatore e home, non avvia lavorazione
#define opt_no_pause_alarm 			0x00002000			// disabilita la modalità di allarme in pausa (livello liquido, vuoto, ecc)
#define opt_no_svp					0x00008000			// disabilita lo svincolo da pausa
#define	opt_abil_timer_produzione 	0x00010000	// abilita invio timer produzione
#define	ex_opt_timer_cumulativi 	0x00020000	// i timer sono cumulativi, altimenti azzerati ad ogni ciclo
#define opt_autoclear_iso			0x00040000	// cancella automaticamente il file iso al termine del run
#define opt_collision_box			0x00080000	// abilita controllo collisioni
//#define opt_g54_ext				0x00100000	// abilita estensione G54
#define opt_next					0x00200000

// ------------------------------------------- allarmi

#define cka_inverter	0x0001
#define cka_flusso		0x0002
#define cka_temperatura	0x0004
#define cka_pressione	0x0008
#define cka_spray		0x0010
#define cka_emergenza	0x0020
#define cka_vuoto		0x0040
#define cka_azionamenti	0x0080
#define cka_encoder		0x0100
#define cka_lastra		0x0200
#define cka_rulli		0x0400
#define cka_mappatura	0x2000
#define cka_iso			0x04000		//Maschera allarme comandi iso non riconosciuti
#define cka_plc			0x08000		//Maschera allarme comunicazione PLC
#define cka_rpm			0x10000		//Maschera allarme condizione mandrino spento

// ------------------------------------------- ALARM FLAGS

#define	Alm_emergenza			0x00000001
#define	Alm_24V					0x00000002
#define	Alm_5V					0x00000004
#define	Alm_selettore			0x00000008
#define	Alm_drive				0x00000010	//Allarme azionamento mascherato da selettore modale
#define	Alm_pressione			0x00000020
#define	Alm_inverter			0x00000040
#define	Alm_flusso				0x00000080
#define	Alm_temperatura			0x00000100
#define	Alm_spray				0x00000200
#define	Alm_velocita			0x00000400
#define	Alm_vuoto				0x00000800
#define	Alm_encoder				0x00001000
#define Alm_drive_unmasked		0x00002000	//Allarme azionamenti non mascherato da selettore modale (da usare per attesa uscita allarme azionamenti)

#define Alm_robot				0x00100000
#define Alm_batt_probe3d		0x00200000
#define	Alm_comunicazione_plc 	0x00400000	//Problemi comunicazione con plc
#define	Alm_mandrino_on	 		0x00800000	//Discrepanza di stato mandrino tra comando e rpm0
#define	Alm_errore_plc			0x01000000	//Errore generico da PLC
#define Alm_check_tastatura		0x02000000	//Verifica tastatura fallita
#define	Alm_lama				0x04000000	//Allarme lama, usato con lama ethercat controllata da PLC
#define	Alm_livello_grasso		0x08000000	//Allarme livello grasso
#define	Alm_fine_vita_lama		0x10000000	//Allarme fine vita lama
#define	Alm_custom_tool			0x20000000	//Allarme accessorio custom tool
#define	Alm_pulsante_emergenza	0x40000000	//Allarme pulsante di emergenza

// ------------------------------------------- ALARM FLAGS 2 (variabile Alarms2)
#define		Alm2_robot_timeout		0x00000001	//Allarme robot timeout carico
#define		Alm2_robot_missing_op	0x00000002	//Allarme robot mancato intervento operatore
#define		Alm2_load_timeout		0x00000004	//Allarme timeout carico macchina (generico, operatore, robot, ecc) gestito da stato attesa carico attivo e scadenza timeout


// ------------------------------------------- CHECK ALARM FLAGS

#define		chk_emergenza		0x00000001
#define 	chk_selettore		0x00000002
#define		chk_drive			0x00000004
#define		chk_encoder			0x00000008
#define		chk_user			0x00000010
#define 	chk_pressione		0x00000020
#define		chk_vuoto			0x00000040
#define		chk_spindle			0x00000080
#define		chk_sensore			0x00000100
#define 	chk_inverter		0x00000200
#define 	chk_rpm0			0x00000400	//Check mandrino fermo (genera allarme se !CHK_RPM0 o Stato_Spindle==1)
#define 	chk_pos_home		0x00000800
#define 	chk_rpm				0x00001000	//Check mandrino in rotazione se pilotato ON (genera allarme se !CHK_RPM0 con Stato_Spindle==1)
#define 	chk_all 			0x000FFFFF
//----------------------------------------
#define		skip_set_fault		0x08000000
#define		skip_arresto		0x10000000
#define		skip_fault			0x20000000
#define		chk_sw_request		0x40000000
#define		skip_polling		0x80000000

// ------------------------------------------- tastatore

#define probe_std			0x0001
#define probe_pneumatico	0x0002
#define probe_lineare		0x0004
#define probe_no_zero		0x0008	//identifica se il calibro lineare deve essere azzerato su up-down

#define bit_probe_std			0	//presenza tastatore a contatto elettrico
#define bit_probe_pneumatico	1	//-identifica se il probe_std è pneumatico
#define bit_probe_lineare		2	//presenza calibro lineare

// ------------------------------------------- sensore infrarosso

#define probe3d_flg_exist		0x0001	//presenza tastatore 3d
#define probe3d_flg_pneumatico	0x0002
#define probe3d_flg_integ_always_on	0x0004	//mantiene attivo il controllo integrità

#define probe3d_chk_attivo		0x0001	//tastatore 3D attivo
#define probe3d_chk_contatto	0x0002	//tastatore 3D attivo


// ------------------------------------------- KB FLAGS in JOB_control

#define		move_rq				0			// richiesta di movimento
#define		move_rqdir			1			// richiesta direzione indietro
#define		move_rqacc			2			// richiesta movimento veloce

#define		set_move_rq			1			// set richiesta di movimento
#define		set_move_rqdir		2			// set richiesta direzione indietro
#define		set_move_rqacc		4			// set richiesta movimento veloce

// ------------------------------------------- FLAGS in JOB_int

#define		move_in				0			// asse in movimento
#define		move_dir			1			// direzione movimento
#define		move_acc			2			// movimento veloce
#define		move_alt			3			// asse in fermata
#define		preset_ok			4			// preset completato
#define		move_continuo		5			// asse in movimento continuo
#define		altxalm				8			// alt x allarme

#define		c_move_in  			0x01		// asse in movimento
#define		c_move_dir			0x02		// direzione movimento
#define		c_move_acc			0x04		// movimento veloce

#define		c_preset_ok			0x10		// preset completato


// ------------------------------------------- opzioni in flag_fifo_iso
#define 	iso_from_host		0x01
#define 	iso_from_usb		0x02
#define 	iso_in_progress		0x04
#define 	iso_data_read		0x08	
#define 	iso_recycled		0x10
#define 	iso_present			0x20

// ------------------------------------------- FUNCTION_ISO

#define	X_funct				0x00000001
#define	Y_funct				0x00000002
#define	Z_funct				0x00000004
#define	A_funct				0x00000008
#define	B_funct				0x00000010
#define	C_funct				0x00000020
#define	V_funct				0x00000040 
#define	W_funct				0x00000080 
#define	U_funct				0x00000100 
#define	G_funct				0x00000200
#define	S_funct				0x00000400
#define	F_funct				0x00000800
#define	M_funct				0x00001000
#define	T_funct				0x00002000
#define	I_funct				0x00004000
#define	J_funct				0x00008000
#define	K_funct				0x00010000
#define	D_funct				0x00020000
#define	H_funct				0x00040000
#define	P_funct				0x00080000
#define	R_funct				0x00100000
#define	Q_funct				0x00200000

#define MASK_flag_assi(a) (0x003fffff & (a))

//ATTENZIONE! Questi flag qui sotto NON POSSONO ESSERE SALVATI IN flag_assi della struttura VETTORE in quanto 
//potenzialmente collidono con i flag di movimento!
#define	other_G_funct		0x00400000
#define	N_funct				0x00800000
#define	STR_funct			0x01000000
#define	O_funct				0x02000000
#define	E_funct				0x04000000
#define	AT_funct			0x08000000
#define	L_funct				0x10000000

//FLAG speciali usati per definire il tipo di movimento del vettore. Attenzione non devono collidere con altri flag qui sopra se
//salvati in VETTORE.flag_assi in alternativa va aggiunta una variabile dedicata!!

//Flag per interpolazioni circolari
#define xmove_circolare_c	0x01000000
#define ymove_circolare_c	0x02000000
#define zmove_circolare_c	0x04000000
#define	int_circolare_c		0x08000000		// interpolazione circolare
#define	int_oraria_c		0x10000000		// interpolazione circolare oraria


//Flag per calibro lineare
#define	gage_on_c			0x20000000		// tastatura con linear gage attiva
#define	gage_req_c			0x40000000		// req. aggiustamento linear gage 

//Bit per interpolazioni circolari
#define xmove_circolare		24			// asse x da muovere in interpolazione circolare
#define ymove_circolare		25			// asse y da muovere in interpolazione circolare
#define zmove_circolare		26			// asse z da muovere in interpolazione circolare

#define	int_circolare		27			// interpolazione circolare
#define	int_oraria			28			// interpolazione circolare oraria


//Bit per calibro lineare
#define	gage_on				29			// tastatura con linear gage attiva
#define gage_req			30			// req. aggiustamento linear gage 


//Flag per interpolazioni lineari: NB devono essere uguali ai corrispondenti valori X_funct,Y_funct, ecc
#define	xmove_c				X_funct
#define	ymove_c				Y_funct
#define	zmove_c				Z_funct
#define	amove_c				A_funct
#define	bmove_c				B_funct
#define	cmove_c				C_funct
#define	vmove_c				V_funct
#define	wmove_c				W_funct
#define	umove_c				U_funct


#define		XYZABC_funct		(X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct)
#define		XYZABCW_funct		(X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct|W_funct)
#define		XYZABCVW_funct		(X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct|W_funct|V_funct)

#define		X_funct_clear		(~X_funct)
#define		Y_funct_clear		(~Y_funct)
#define		Z_funct_clear		(~Z_funct)
#define		A_funct_clear		(~A_funct)
#define		B_funct_clear		(~B_funct)
#define		C_funct_clear		(~C_funct)
#define		V_funct_clear		(~V_funct)
#define		W_funct_clear		(~W_funct)
#define		U_funct_clear		(~U_funct)
#define		G_funct_clear		(~G_funct)
#define		S_funct_clear		(~S_funct)
#define		F_funct_clear		(~F_funct)
#define		M_funct_clear		(~M_funct)
#define		T_funct_clear		(~T_funct)
#define		I_funct_clear		(~I_funct)
#define		J_funct_clear		(~J_funct)
#define		K_funct_clear		(~K_funct)
#define		D_funct_clear		(~D_funct)
#define		H_funct_clear		(~H_funct)
#define		P_funct_clear		(~P_funct)
#define		R_funct_clear		(~R_funct)
#define		Q_funct_clear		(~Q_funct)
#define		other_G_funct_clear	(~other_G_funct)
#define		L_funct_clear		(~L_funct)
#define		STR_funct_clear		(~STR_funct)
#define		O_funct_clear		(~O_funct)
#define		E_funct_clear		(~E_funct)

// --------------------------------------- descrizione di flag_assi
//Bit per interpolazioni lineari
#define	xmove				0			// asse x da muovere
#define	ymove				1			// asse y da muovere
#define	zmove				2			// asse z da muovere
#define	amove				3			// asse a da muovere
#define	bmove				4			// asse b da muovere
#define	cmove				5			// asse c da muovere
#define	vmove				6			// asse v da muovere
#define	wmove				7			// asse w da muovere


// -----------------------------------------------------------------------------

#define		fq_timer			50000.0				// frequenza timer
#define		cst_brush			1320				// costante timer brushless


#define		dmsec				5					// decimi di millisecondo
#define		msec				50					// millisecondi
#define		msecf				50.0				// millisecondi
#define		sec					50000				// secondi
#define		kfresa				255.0				// costante calcolo vel. fresa


// ----------------------------------------------------------------
//
//			VETTORI DI ESECUZIONE
//
// ----------------------------------------------------------------

// --------------------------------------- indici per accedere al vettore
#define	idx_nro_blk_iso		0
#define	idx_cmd				1
#define	idx_flag_assi		2
#define	idx_cosx			3
#define	idx_cosy			4
#define	idx_cosz			5
#define	idx_cosa			6
#define	idx_cosb			7
#define	idx_cosc			8
#define	idx_cosv			9
#define	idx_cosw			10
#define	idx_xid				11
#define	idx_yid				12
#define	idx_zid				13
#define	idx_aid				14
#define	idx_bid				15
#define	idx_cid				16
#define	idx_vid				17
#define	idx_wid				18
#define	idx_len				19
#define	idx_Vim				20
#define	idx_Vfm				21
#define	idx_Vmt				22
#define	idx_Kinterp_max		23
#define	idx_Kinterp_fin		24
#define	idx_Acc				25
#define	idx_Acc_inv			26
#define	idx_agiri			27
#define	idx_bgiri			28
#define	idx_cgiri			29
#define	idx_vgiri			30
#define	idx_wgiri			31
#define	idx_auxint			32
#define	idx_auxfloat		33
#define	idx_s_auxint		34
#define	idx_s_auxfloat		35

//Inizio parametri specifici per tipologia di VETTORE

//VETTORE (con movimento ARCO)
#define	idx_posxi			36
#define	idx_posyi			37
#define	idx_poszi			38
#define	idx_posxf			39
#define	idx_posyf			40
#define	idx_poszf			41
#define	idx_centrox			42
#define	idx_centroy			43
#define	idx_centroz			44
#define	idx_raggio			45		// raggio dell'arco in mm
#define	idx_invradius		46		// 1/raggio dell'arco in livelli
#define	idx_angoloi			47		// angolo iniziale
#define	idx_nLine			48		// valore del parametro N
#define sizeofvect			49		// dimensione del vettore

//VETTORE_RICERCA_CONTATTO
#define	idx_AccArresto		36
#define	idx_AccArresto_inv	37
#define idx_SpContatto		38		// ascissa vettore al contatto su movimento ricerca contatto probe3D


// --------------------------------------- indici per accedere alle porte GSB

#define idx_disp			0
#define idx_porta			1
#define	idx_R_W				2
#define	idx_Addr_cmd		3
#define	idx_dato			4


// --------------------------------------- define indici porte Fsb
#define	FSB_end				7

#define	key_1				0
#define	key_2				1
#define	speed_jog			2
#define	out_led				3
#define	out_lcd				4

// --------------------------------------- valori assunti da cmd

#define	null_vect				00			// vettore nullo
#define	linear_jump				90			// trasferimento G0
#define	linear_move				91			// interpolazione lineare G1
#define	linear_move_seq			92			// interpolazione lineare G1 in sequenza
#define	linear_move_end			93			// fine sequenza
#define	linear_jump_seq			94			// interpolazione lineare G0 in sequenza
#define	linear_move_Z			95			// interpolazione lineare G1 in Z
#define G52						96			// G52 eseguita come PosAssi
#define G11_screwing_move		99			// movimento in avvitatura con pre-arresto se coppia raggiunta
#define	F_feed_rate				100			// velocita' assi	F
#define	S_spindle_speed			101			// velocita' fresa	S
#define	T_turret				102			// torretta T
#define	M00_pause				103			// pausa M0
#define	M02_program_end			104			// fine programma
#define	M03_avvio_fresa_cw		105			// avvio fresa oraria
#define	M04_avvio_fresa_ccw		106			// avvio fresa antioraria
#define	M05_arresto_fresa		107			// arresto fresa
#define	M06_change_tool			108			// cambio utensile
#define	M06_deposit_tool		1108		// deposito utensile
#define M06_custom_tool			2108		// selezione custom tool
#define	M07_cooling1_on			109			// nebulizzatore 1 on
#define	M08_cooling2_on			110			// nebulizzatore 2 on
#define	M09_cooling1_off		111			// nebulizzatore 1 off
#define	M10_cooling2_off		112			// nebulizzatore 2 off

#define	cmd_M50					113			// spegne accessori
#define	M60	 					118			// on/off UA1
#define	M61						119
#define	M70	 					120			// on/off UA2
#define	M71						121
#define	M80	 					122			// on/off UA3
#define	M81						123
#define	M90_in_on_auxiliary     124			// attesa cambiamento di stato logico da "1" a "0" segnale input HOMEEXT (bit3) porta IAX.
#define	M91_in_off_auxiliary    125			// attesa cambiamento di stato logico da "0" a "1" segnale input HOMEEXT (bit3) porta IAX.
#define	M62					126
#define	M63						127
#define	M64						128
#define	M65						129
#define M199					1199			// M199 D<int> segnalazione esecuzione funzione a software
#define M200					1200
#define M201					1201
#define M202					1202
#define M203					1203
#define M204					1204
#define M205					1205
#define M206					1206
#define M207					1207
#define M208					1208
#define M209					1209


#define	M212_ruota_tavola		132			// rototavola
#define M213_chk_ruota_tavola	133
#define	M214_apri_morsa			134
#define	M215_attesa_pedale		138
#define	M216_chiudi_morsa		135
#define	M218_preset				136
#define	M223_execha				137			// esegue altezza automatica
#define	M231_limite_tastatura	140
#define	M232_tastatura			141
#define	M233_mappatura			142

#define	M300_rst_funct			143			// rst function
#define	M302_Lux_listelli		144

#define	M400_Allinea_Lastra		145
#define	M401_Allinea_Lastra		146
#define	M402_Allinea_Lastra		147
#define	M403_Allinea_Lastra		148

#define	M500_Mappatura_Lastra	149
#define	M501_Mappatura_Lastra	150

#define	M951_conta_pezzi		151			// incrementa conteggio pezzi
#define	M217_Rotazione_Tavola	152			// nuova tavola rotante
#define	M205_Cambio_anelli		153
#define	M206_Giratubo			154			// avanti
#define	M207_Giratubo			155			// indietro

#define	M208_Carica_Lastra		2208		// carica lastra in Y
#define	M209_Carica_Lastra		2209		// carica lastra a rulli
#define M219_preset_calibro		2210

#define M503_Mappatura_Lastra	157			// Mappatura lastra con calibro lineare

#define	M311_Carico_dx			158			// Carro dx in carico
#define	M312_Lavoro_dx			159			// Carro dx in lavoro
#define	M313_Carico_sx			160			// Carro sx in carico
#define	M314_Lavoro_sx			161			// Carro sx in lavoro


#define	M210_Sat_off			163			// satinatrice on/off
#define	M211_Sat_on				164

#define	sinc_A					200			// sincronismo asse A
#define	update_Epi				201			// aggiorna Epi pos. iniziali in esecuzione
#define	spray_set				202			// set abilitazione nebulizzatori
#define	sinc_B					204			// sincronismo asse B
#define	sinc_C					205			// sincronismo asse C
#define	sinc_W					210			// sincronismo asse W
#define sinc_V					211			// sincronismo asse V
#define M95_AutoSinc			212

#define	change_tool_dia			206			// cambio utensile	dia
#define	change_tool_sat			207			// cambio utensile	satinatrice
//#define	UCM_SET				208			// set unità corrente mandrino
#define	UCM_OFF					209			// arresta gruppo mandrino

#define	M601_contatto			251			// ricerca contatto
#define G124_ricerca_contatto_calibro	256	// vettore di ricerca contatto calibro lineare
#define G125_ricerca_contatto_calibro	257
#define	M250_Probe_up			1250		// muove tastatore
#define	M251_Probe_dw			1251		
#define	M250_Cage_up			2250		// muove calibro
#define	M251_Cage_dw			2251
#define	M250_Probe3D_up			3250
#define	M251_Probe3D_dw			3251
#define	M252_Esegue_Tastatura	1252
#define	M253_Usa_Tastatura		1253
#define	M254_Esegue_Tastatura	1254
#define	LetturaQuotaCalibro			1255
#define	M256_Cage_UP			1256
#define	M257_Cage_DW			1257
#define	M264_Esegue_Tastatura	1264


#define	M260					264			// sensore a forcella up
#define	M261					265			// sensore a forcella dw
#define	M262					266			// ricerca sensore a forcella

// Gestione F25

#define	M2500_iF25_carico		267
#define	M2503_iF25_pneu_spindle	268

// Nella nuova versione della F9 con carri a movimento pneumatico sono previsti i seguenti comandi:

#define	M2500					270			// muove carro dx e sx in posizione di carico
#define	M2501					271			// muove carro dx in posizione di lavoro
#define	M2502					272			// muove carro dx in posizione di carico
#define	M2503					273			// muove carro sx in posizione di lavoro
#define	M2504					274			// muove carro sx in posizione di carico
#define M4000					275
#define M4001					276
#define	M201_caricatore_lorenzo 277			// caricatore lorenzo
#define G214_Tastatura_Punto	278			// esegue tastatura punto con Z rapido indicato da Z iso
#define M202_caricatore_SARI	279
#define	M66_off					280
#define	M67_on					281

//#define	M123					282			// sensore a infrarossi
//#define	M124					283			

#define M3000_io_ctrl			284
#define M240_consenso_cn_OFF	285
#define M241_consenso_cn_ON		286


#define M270_Start_Probing		290
#define M271_End_Probing		291
#define M273_End_Probing		293
#define M274_Start_Probing		294
#define M275_End_Probing		295

#define M1000_set_sw_register	296
#define M1000_wait_sw_register	297
#define M1000_mutex_sw_register	298
#define M1000_goto_procedure	299
#define M1000_wait_goto_procedure 300
#define	M265_Cage_jump			301
#define	ControlloContattoCalibro 302
#define M180_controllo_integrita 303
#define G121_ricerca_foro		304
#define	G120_ricerca_contatto_tastatore	305	// vettore di ricerca contatto tastatore
#define G122_ricerca_cilindro	306
#define	M123_2					307
#define M124_2					308
#define M280_IncrementCyleCounter					309
#define cmd_iso_m200			310 //Programma M200 da file iso
#define cmd_iso_usb				311	//Comando USB eseguito in esecuzione ISO

#define G52_non_azzera_giri		312	// G52 eseguita come PosAssi senza azzerare giri
#define	T_time					313	//Parametro T usato per tempo di esecuzione in secondi del comando
#define	M252_1_Esegue_Tastatura	314
#define RicercaContattoZProbe3D	315	//Esegue discesa in Z con ricerca contatto tastatore 3D e invio a Skipper mcl (generalizzabile in una versione più generica che coinvolge altri assi)
#define	G123_ricerca_contatto_probe3d	316	// vettore di ricerca tastatore 3D
#define M252_2_Start_Probing			317	//Effettua abbassamento e attivazione del probe 3D
#define M124_1							318 //Verifica angolo da due punti di tastatura
#define StartProbing_ACS_PROBE			319
#define EndProbing_ACS_PROBE			320
#define M251_LegacyProbe_dw				321
#define M30_1							322
#define M31_1							323
#define M1000_1_set_sw_register			324	//Set/reset software register sulla base dell'esito di operazioni precedenti
#define M252_2_Esegue_Tastatura			325	//Tastatura G1 Z con tastatore 3D e invio a SKipper. Esegue le G0, tasta le G1 Z.
#define M1000_cond_set_sw_register		326

// --------------------------------------- descrizione di SPD_flag


#define	SPD_dly				1			// richiesta ritardo per avvio fresa
#define	SPD_wup				2			// warm up eseguito


// ----------------------------------------------------------------
//
//				IDENTIFICATORI DI MESSAGGI
//
// ----------------------------------------------------------------
#define		msg_stop_operatore		1
#define		msg_pos_iniz_agg		2
#define		msg_fine_multi			3
#define		msg_alm_azionamenti		4
#define		msg_pos_prelievo_agg	5
#define		msg_collisione			6
#define		msg_parm_saved			7
#define		msg_parm_restored		8
#define		msg_alm_sicurezza		9
#define		msg_free				10
#define		msg_h_updated			11
#define		msg_arresto_mandrino	12
#define		msg_dati_assenti		13
#define		msg_dati_incompleti		14
#define		msg_err_lettura_parm	15
#define		msg_err_pos_cu			16
#define		msg_alm_vuoto			17
#define		msg_non_consentito		18
#define		msg_rientrare_mag_ut	19
#define		msg_alm_fuori_limite	20
#define		msg_problemi_mag_ut		21
#define		msg_problemi_tavola_rot	22
#define		msg_premere_start		23
#define		msg_cono_non_inserito	24
#define		msg_cono_gia_inserito	25
#define		msg_nro_torretta_errato	26
#define		msg_torretta_vuota		27
#define		msg_torretta_occupata	28
#define		msg_problemi_aria_com	29
#define		msg_alm_pneu_dia		30
#define		msg_allarme_plc			31		// M200
#define		msg_alm_riga_iso		32
#define		msg_alm_inverter		33
#define		msg_alm_flusso			34
#define		msg_alm_temperatura		35
#define		msg_fine_ripetizioni	36
#define		msg_alm_sensori			37
#define		msg_mandrino_acceso		38
#define		msg_check_velocita		39
#define		msg_check_tool			40
#define		msg_barriera			41
#define		msg_agg_fw_incorso		42
#define		msg_fine_agg_fw			43
#define		msg_problemi_plc		44
#define		msg_alm_encoder			45
#define		msg_alm_limite_pos		46
#define		msg_porta_aperta		47
#define		msg_list_esauriti		48
#define		msg_alm_blocco			49
#define		msg_alm_morsa			50
#define		msg_alm_carico			51
#define		msg_op_non_completata	52
#define		msg_err_rx_dati			53
#define		msg_err_zero_encoder	54
#define		msg_errore_parametri	55
#define		msg_mov_minimo			57
#define		msg_funz_indisponibile	58
#define	msg_selettore_settings 		59	//#define		msg_alm_rip_disattivo	59
#define	msg_selettore_normal		60	//#define		msg_alm_rip_attivo		60
#define		msg_alm_24v				62
#define		msg_alm_5v				63
#define		msg_alm_pressione		64
#define		msg_alm_liquido_spray	65
#define		msg_alm_pneu_mandrini	66
#define		msg_alm_posYZ			67
//#define		msg_selettore_attivo	68
//#define		msg_gdia_indefinito		69
#define		msg_cksum_flash_err		70
#define		msg_erase_flash_err		71
#define		msg_write_flash_err		72
#define		msg_err_lastra			73
#define		msg_err_ricerca_foro	74
#define		msg_err_dati_lastra		75
#define		msg_can_mano_di_presa	76
#define		msg_can_non_completato	77
#define		msg_can_deposito		78
#define		msg_can_deposito_pieno	79
#define		msg_can_prelievo		80
#define		msg_can_prelievo_vuoto	81
#define		msg_err_giratubo		82
#define		msg_err_carro_dx		83
#define		msg_err_carro_sx		84
#define		msg_timeout				85
#define		msg_err_ab_mandrino		86
#define		msg_conferma			87
#define		msg_can_carrello		88
#define		msg_no_dispositivo		89
#define		msg_probe_attivo		90
#define		msg_err_max_discesa		91
#define		msg_err_op_sospesa		92
#define		msg_err_sensore_preset	93
#define		msg_alm_pneu_satinatrice 94
#define		msg_cl_pressa			95
#define		msg_cl_vuoto			96
#define		msg_cl_rulli			97
#define		msg_cl_lastra			98
#define		msg_apri_porte			99
#define		msg_chiudi_porte		100
#define		msg_premi_start			101
#define		msg_verifica_porte		102
#define		msg_problemi_caricatore	103
#define		msg_fuori_mappatura		104
#define		msg_punti_mappatura		105
#define 	msg_timeout_pausa		106
#define 	msg_problemi_probe3d	107
#define 	msg_integrita_probe3d	108
#define		msg_allarme_cage		109
#define 	msg_alm_robot			110
#define 	msg_alm_contatto_probe	111
#define		msg_verifica_utensili	112
#define		msg_dati_mappatura		113
#define 	msg_manca_timeout		114	
#define 	msg_prg_corrotto		115
#define		msg_alm_pos_trs			116
#define		msg_alm_pneu_lama		117
#define msg_errore_sequenza_subp	118
#define msg_allarme_zero_encoder	119
#define msg_velc_oltre_limite		120
#define msg_alm_recupero_encoder	121
#define msg_errore_timeout_M200		122
#define msg_errore_reference		123
#define msg_allarme_accessorio_M200	124
#define msg_allarme_fine_matrice_M200 125
#define msg_allarme_generico		126
#define msg_caricare_t7				127
#define msg_batteria_sensore_ir		128
#define msg_procedura_non_definita	129
#define msg_timeout_avvitatura		130
#define	msg_alm_file_non_trovato	131
#define	msg_ricircolo_matrice		132
#define msg_posizione_non_definita	133
#define msg_err_ricerca_cilindro	134
#define msg_errore_timeout			135
#define msg_errore_esecuzione_iso	136
#define msg_cmd_iso_sconosciuto		137
#define msg_verifica_tastatura		138
#define msg_errore_sottoprogramma_format	139
#define msg_uninitialized_subp		140
#define	msg_errore_contatto_imprevisto 141
#define msg_scalatura_non_possible	142
#define	msg_errore_stato_mandrino	143
#define msg_errore_timeout_movimento 144
#define msg_agg_fw_annullato		145
#define msg_alm_lama				146
#define msg_alm_timeout_carico		147
#define	msg_non_implementato		148
#define msg_errore_dimensione_flash 149
#define msg_allarme_pneumatica_probe 150
#define msg_mancato_contatto		151
#define msg_errore_calcolo_centro	152
#define msg_errore_distanza_zero_encoder 153
#define msg_errore_timeout_chiusura_porta 154
#define msg_errore_timeout_apertura_porta 155
#define msg_cmd_non_supportato_tastatura 156
#define msg_alm_collision			157
#define msg_asse_non_presente		158
#define msg_errore_timeout_allarme_azionamenti 159
#define msg_errore_timeout_emergenza 160
#define msg_errore_timeout_inerziali 161
#define msg_errore_timeout_inverter 162
#define msg_errore_timeout_carico 163
#define msg_errore_timeout_start 164
#define msg_alm_collision_check	165
#define msg_nessun_asse 166
#define msg_errore_area_flash		167
#define msg_errore_flash_bloccata	168

//^^^^^^^^^^^ INSERIRE NUOVI COMANDI QUI SOPRA ^^^^^^^^^^^^^^^^^^^^
#define	msg_ultimo					168	//Impostare uguale all'ultimo valore!

// ----------------------------------------------------------------
//
//					LOCAL KEYBOARD
//
// ----------------------------------------------------------------

#define led_home			0x08		// led tastiera
#define led_fresa			0x04
#define led_pausa			0x02
#define led_num_lock		0x01
#define off_led_home		0x07
#define off_led_fresa		0x0b
#define off_led_pausa		0x0d
#define off_led_num_lock	0x0e

#define	STOP_key			0x0010
#define	PAUSE_key			0x8000
#define	JOG_key				0x0200
#define	UP_key				0x1000
#define	ENTER_key			0x0001
#define	MINMOVE_key			0x0002
#define	PRESET_key			0x0004
#define	SPINDLE_key			0x0008
#define	MENU_key			0x0100
#define	UPDATE_key			0x2000
#define	VEL_key				0x0400
#define	CU_key				0x4000
#define	POS_key				0x0800
#define	HOME_key			0x2001

#define	MAIN_view			1			// indicatore di menu corrente
#define	POS_view			2
#define	VEL_view			3
#define	JOG_view			4
#define	SETTINGS_view		5
#define	CU_view				6
#define	HOME_view			7
#define	CONFERMA_view		8
#define	PRESET_view			9
#define ATTESA_LOAD_ISO_view 10
#define MESSAGGIO_view		11

// ----------------------------------------------------------------
//
//					MC_eldata
//
// ----------------------------------------------------------------
#define PI  				3.1415926535897
#define PI2 				(3.1415926535897*2.0)
#define PI3					0.0174532925199
#define seq_on				1		// sequenza vettori attiva
#define clear_seq_on		0xfe
#define k1					(0.5 / (50000.0 * 50000.0))
#define k2					(1.0 / 50000.0)
#define	radianti			(2 * PI/360)

// ----------------------------------------------------------------
//
//					MACRO
//
// ----------------------------------------------------------------


// --- Rid: richiesta invio dati
#define RID_BEGIN		0
#define Rid_pi			1	// pos iniziali
#define Rid_pp			2	// pos predefinite
#define Rid_sp			3	// spindle
#define Rid_vel			4	// velocità
#define Rid_multi		5	// multi
#define Rid_preset		6	// preset
#define Rid_msp			7	// multi mandrino
#define Rid_pcu			8	// parametri cu
#define Rid_rp			9	// ripetizioni
#define Rid_ar			10	// assi di rotazione
#define Rid_tr			11	// tavola rotante
#define Rid_alm			12	// allarmi
#define Rid_daa			13	// tastatore
#define Rid_cfa			14	// cfg assi
#define Rid_dia			15	// diamantatrice
#define Rid_diacu		16	// diamantatrice cu
#define Rid_seq			17	// sequenze
#define Rid_lastre		18	// allinea lastre
#define Rid_mappalastre	19	// mappatura lastre
#define Rid_setup		20	// setup
#define Rid_can			21	// carica anelli
#define Rid_mmc			22	// mappatura meccanica
#define Rid_sat			23	// satinatrice
#define Rid_setup_fw	24	// setup fw
#define Rid_snf			25	// sensore a forcella
#define Rid_F29			26
#define Rid_F25			27
#define Rid_par_vel		28	// parametri velocita
#define	Rid_conf_IO		29	// parametri configurazione IO
#define Rid_ct			34	// utensile personalizzato
#define Rid_drm			35	// parametri dati rotazione mandrino
#define	Rid_procedure	36	// procedure iso
#define Rid_cp			37	// parametri personalizzati
#define Rid_rpp			38	// richiesta parametri produzione

// ^^^^^^ inserire nuovi RID qui sopra ^^^^^^^																
#define RID_END			99

// --- Rrd: richiesta registrazione dati

#define RRD_BEGIN		100
#define Rrd_pi			101	// pos iniziali
#define Rrd_pp			102	// pos predefinite
#define Rrd_sp			103	// spindle
#define Rrd_vel			104	// velocità
#define Rrd_multi		105	// multi
#define Rrd_preset		106	// preset
#define Rrd_msp			107	// multi mandrino
#define Rrd_pcu			108	// parametri cu
#define Rrd_rp			109	// ripetizioni
#define Rrd_ar			110	// assi di rotazione
#define Rrd_tr			111	// tavola rotante
#define Rrd_alm			112	// allarmi
#define Rrd_daa			113	// tastatore
#define Rrd_cfa			114	// cfg assi
#define Rrd_dia			115	// diamantatrice
#define Rrd_diacu		116	// diamantatrice cu
#define Rrd_lastre		118	// allinea lastre
#define Rrd_mappalastre	119	// mappatura lastre
#define Rrd_setup		120	// setup
#define Rrd_can			121	// carica anelli
#define Rrd_mmc			122	// mappatura meccanica
#define Rrd_sat			123	// satinatrice
#define Rrd_setup_fw	124	// setup fw
#define Rrd_snf			125	// sensore a forcella
#define Rrd_io			126 // io FDC
#define Rrd_F29			127
#define	Rrd_par_vel		128	// parametri velocita
#define Rrd_ct			131	// utensile personalizzato
#define	Rrd_drm			132 // parametri dati rotazione mandrino
#define	Rrd_cp			133	// parametri personalizzati

// ^^^^^^ inserire nuove RRD qui sopra ^^^^^^^																
#define RRD_END			200

// --- DAA: Dispositivo Altezza automatica

#define daa_enable		0x0001
#define	MAXDAAPOS		4

#define v_Sa		0	// suffisso asse (X,Y,Z,K,H,L)
#define v_Pa		1	// presenza asse (1 si, 0 no)
#define v_Fm		2	// flag motore
#define v_impulsi_giro_encoder		3	// Numero di impulsi encoder per giro
#define v_Ni		4	// Numero impulsi giro motore sistema brushless con azionamenti impulsati
#define v_Pv		5	// Passo vite (al limite per assi rotanti 360)
#define v_Qr		6	// Rapporto di riduzione asse
#define v_Dr		7	// Direzione asse (1) o (-1)

// fattori di conversione

#define v_Fxi		8	// Fattore di conversione gradi o mm - impulsi motore
#define v_Fix		9	// Fattore di conversione impulsi motore - gradi o mm
#define v_Nl		10
#define v_inv_Nl	11
#define v_livelli_giro	12	//Numero di livelli per giro dell'asse (non del motore)
#define v_Ift			13	// Impulsi su frequenza di timer = v_Fxi/dtp_timer

// limiti al movimento

#define v_Cfq		14	// coefficiente quadrante lavoro
#define v_lim		15	// presenza limiti movimento asse
#define v_Li		16	// Limite inferiore corsa asse (mm)
#define v_Ls		17	// Limite superiore corsa asse (mm)
#define v_lim_inf_i	18	// limite inferiore in impulsi
#define v_lim_sup_i	19	// limite superiore in impulsi

// encoder

#define v_Pe		20	// Presenza encoder
#define v_De		21	// Parametro direzione encoder (1) o (-1)
#define v_Ne		22	// Numero inpulsi giro encoder
#define v_Ei		23	// Errore massimo di inseguimento posizione (micron)
#define v_Fei		24	// Fattore di conversione gradi o mm - impulsi encoder
#define v_Fie		25	// Fattore di conversione impulsi encoder - gradi o mm
#define v_Rem		26	// Rapporto impulsi encoder / impulsi motore
#define v_Epos		27	// encoder pos corrente
#define v_Elp		28	// encoder lettura precedente
#define v_Einp		29	// encoder linput porta

// accelerazioni

#define v_mx_Acc	30	// Accelerazione max asse (mm/sec^2 o grad/sec^2)
#define v_mx_Vel	31	// Velocità max asse (mm/sec o grad/sec)
#define v_op_Vel	32	// velocità operativa
#define v_jAcc		33	// accelerazione su fq_timer
#define v_jDec		34	// decelerazione su fq_timer
#define v_jmDec		35	// decelerazione media


// esecuzione

#define v_Iflag		36	// interrupt flag
#define v_Fmove		37	// function addr MOVE
#define v_Fdir		38	// function addr CHKDIR
#define v_Fadd		39	// function addr in GoHome


// gohome

#define v_Sinp		40	// sensore input porta
#define v_Smsk		41	// sensore mask
#define v_Sius		42	// sensore impulsi in uscita
#define v_Scnt		43	// sensore cnt impulsi in uscita

// posizione

#define v_Cpos		44	// pos corrente asse
#define v_Ngiri		45	// n.ro giri x asse di rotazione
#define v_Err		46	// errore asse
#define v_Vc		47	// velocità corrente
#define	v_Ve		48	// velocità esecuzione
#define v_Sr		49	// spazio rimanente
#define v_impulsi_giro_asse	50
#define v_X_pt		51	// numero impulsi già effettuati
#define	v_Eport		52	// porta encoder
#define v_Emsk		53	// zero encoder mask
#define	v_Ez		54	// distanza azzeramento su encoder
#define	v_Ezpos		55	// distanza calcolata azzeramento su encoder
#define	v_DiffGB	56
#define	v_Aux		57
#define	AVL			58	// axis vector lenght

// vettore servizio

#define	s_flag		0
#define	s_Spr		1
#define	s_Nliv		2
#define	s_Vc		3
#define	s_Vmax		4
#define	s_acc		5
#define	s_dec		6
#define	s_Kdec		7
#define	s_Vaddr		8

#define	Vs_len	9


// --- ASSI di SERVIZIO -----------------------------------------------
// assegnazione del vettore asse

#define	sxB_va		3	// asse K = bascula sx
#define	dxB_va		4	// asse H = bascula dx
#define	axP_va		5	// asse C = porter
#define	sxT_va		7	// asse W = transfer sx
#define	dxT_va		6	// asse V = transfer dx

// assegnazione del vettore di servizio

#define	sxB_vs		0	// asse K = bascula sx
#define	dxB_vs		1	// asse H = bascula dx
#define	axP_vs		2	// asse C = porter
#define	sxT_vs		3	// asse W = transfer sx
#define	dxT_vs		4	// asse V = transfer dx


//---------------------------------------------------------------------

// LST stato
#define	L_init			0x0001	// =1 sistema inizializzato
#define	L_manuale		0x0002	// =1 sistema in manuale
#define	L_lama			0x0004	// =1 lama in rotazione
#define	L_nebula		0x0008	// =1 nebula in funzione
#define	fotoelettrica	0x0080	// =1 fotoelettrica attiva

// LSX stato a sx
#define	pedale_sx_down	0x0001	// =1 pedale sx giù
#define	barriera_sxf	0x0002	// =1 barriera sx front chiusa
#define	barriera_sxr	0x0004	// =1 barriera sx rear chiusa
#define	morsa_sx		0x0010	// =1 morsa sx aperta
#define	sxBon			0x0020	// =1 asse B sx in moovimento
#define	sxTon			0x0040	// =1 asse T sx in moovimento
#define	axPon			0x0080	// =1 asse P in moovimento

// LDX stato a dx
#define	pedale_dx_down	0x0001	// =1 pedale dx giù
#define	barriera_dxf	0x0002	// =1 barriera dx front chiusa
#define	barriera_dxr	0x0004	// =1 barriera dx rear chiusa
#define	morsa_dx		0x0010	// =1 morsa dx aperta
#define	dxBon			0x0020	// =1 asse B dx in moovimento
#define	dxTon			0x0040	// =1 asse T dx in moovimento
#define	slitta_dx		0x0080	// =1 slitta dx aperta

//Lreq
#define rq_init				11	// init sistema
#define rq_manuale			12	// manuale
#define rq_lama				13	// on/off lama
#define rq_nebula			14	// on/off nebula

#define rq_morsa_sx			20	// on/off morsa sx
#define rq_apre_morsa_sx	21	// apre morsa sx
#define rq_chiude_morsa_sx	22	// chiude morsa sx
#define rq_Bsx0				23	// bascula sx in pos di carico
#define rq_Bsx1				24	// bascula sx in pos di lavoro
#define rq_Bsx2				25	// bascula sx in pos di scarico
#define rq_Tsx0				26	// transfer sx in pos di carico
#define rq_Tsx1				27	// transfer sx in pos di lavoro
#define rq_Tsx2				28	// transfer sx in pos di scarico

#define rq_morsa_dx			30	// on/off morsa dx
#define rq_apre_morsa_dx	31	// apre morsa dx
#define rq_chiude_morsa_dx	32	// chiude morsa dx
#define rq_slitta_dx		33	// on/off slitta dx
#define rq_apre_slitta_dx	34	// apre slitta dx
#define rq_chiude_slitta_dx	35	// apre slitta dx
#define rq_Bdx0				36	// bascula dx in pos di carico
#define rq_Bdx1				37	// bascula dx in pos di lavoro
#define rq_Bdx2				38	// bascula dx in pos di scarico
#define rq_Tdx0				39	// transfer dx in pos di carico
#define rq_Tdx1				40	// transfer dx in pos di lavoro
#define rq_Tdx2				41	// transfer dx in pos di scarico
#define rq_Tucsx			42	// pos T di uscita da carico per azionamento bascula sx
#define rq_Tucdx			43	// pos T di uscita da carico per azionamento bascula dx

#define rq_Psx				50	// porter in pos sx
#define rq_Pdx				51	// porter in pos dx
#define rq_Psc				52	// porter in pos di scarico
#define rq_Pon				53	// porter carica
#define rq_Poff				54	// porter scarica

#define	rq_cil_montatura	60	// on/off cilindro montatura
#define	rq_cil_montatura_dw	61	// cilindro montatura giù
#define	rq_cil_montatura_up	62	// cilindro montatura su
#define	rq_cil_aste			63	// on/off cilindro aste
#define	rq_cil_aste_dw		64	// cilindro aste giù
#define	rq_cil_aste_up		65	// cilindro aste su
#define	rq_cil_pinza		66	// on/off cilindro pinza
#define	rq_cil_pinza_fuori	67	// cilindro pinza fuori
#define	rq_cil_pinza_dentro	68	// cilindro pinza dentro
#define	rq_pinza			69	// on/off pinza
#define	rq_pinza_aperta		70	// pinza aperta
#define	rq_pinza_chiusa		71	// pinza chiusa
#define	rq_vuoto			72	// on/off vuoto
#define	rq_vuoto_on			73	// attiva vuoto
#define	rq_vuoto_off		74	// disattiva vuoto

#define	rq_barriera_sxf		80	// on/off barriera sx front
#define	rq_apre_bar_sxf		81	// apre barriera sx front
#define	rq_chiude_bar_sxf	82	// chiude barriera sx front

#define	rq_barriera_sxr		83	// on/off barriera sx rear
#define	rq_apre_bar_sxr		84	// apre barriera sx rear
#define	rq_chiude_bar_sxr	85	// chiude barriera sx rear

#define	rq_barriera_dxf		86	// on/off barriera dx front
#define	rq_apre_bar_dxf		87	// apre barriera dx front
#define	rq_chiude_bar_dxf	88	// chiude barriera dx front

#define	rq_barriera_dxr		89	// on/off barriera dx rear
#define	rq_apre_bar_dxr		90	// apre barriera dx rear
#define	rq_chiude_bar_dxr	91	// chiude barriera dx rear


// il main può richiedere:
// a inizio lavorazione, il pos in lavoro del pezzo
// a fine lavorazione, lo scarico del pezzo

// lo stato del servizio a sx

//	=0	indefinito
#define	sx_plavoro		0x01	// in pos di lavoro
#define	sx_pcarico		0x02	// in pos di carico
#define	sx_lavorato		0x08	// lavorato

// lo stato del servizio a dx

//	=0	indefinito
#define	dx_plavoro		0x01	// in pos di lavoro
#define	dx_pcarico		0x02	// in pos di carico
#define	dx_lavorato		0x08	// lavorato


// lo stato del servizio di scarico

//	0	libero
#define	sc_attivo			0x01	// scarico in azione
#define	sc_scarico_sx_end	0x02	// scarico a sx completato
#define	sc_scarico_dx_end	0x04	// scarico a dx completato

#define MAX_MAP_PUNTI 	5500		// max n.ro punti di mappatura
#define MAX_TST_PUNTI   ((MAX_MAP_PUNTI*sizeof(MAPPATURA))/sizeof(TASTATURA))

//Limiti quote tastature
#define QUOTA_MINIMA 	1.0
#define QUOTA_MASSIMA 	8.0
#define QUOTA_ALLARME_CONTATTO	0.2
#define TEMPO_ATTESA_CALIBRO 100

#define NUM_MULTI_MANDRINO 5

//Funzione che calcola il fattore di conversione della velocita
//espressa in unita/sec per un generico asse, nella velocità
//in mm/s rispetto all'asse X da impostare per il movimento
//affinchè l'asse si muova effettivamente alla velocità desiderata
 #define AdjFeed(ax) (Vx[(ax)].Fxi/Fxi_spazio_riferimento)

 #define SIZEOF_USB_BUF 1000	//Dimensione buffer invio dati
 
#ifndef M_PI
#define M_PI (3.1415926535897932384626433832795)
#endif

#define set_reg(reg,val) ((*(unsigned int*)(reg))=(val))
#define get_reg(reg) (*(unsigned int*)(reg))

#define BitTest(flag,bit_num) (((flag)&(1<<(bit_num)))!=0)

#define FlagTest(flag,mask,value) (((flag)&(mask))==(value))

#define VxAbi(asse) (FlagTest(Vx[asse].Pa,pa_presenza|pa_disabilitato,pa_presenza))

//Flag motore per parametro Fm configurazione asse
#define fm_inv_sensore	0	//Inversione livello logico attivazione sensore di home
#define	fm_inerziale	1	//Asse inerziale (lama, diamantatrice, ecc)
#define fm_delay_inv	2	//Abilitazione delay su cambio direzione

//Macro per gestione di timeout
#define TimeoutValid(timeout) ((timeout).duration!=0)
 
#define ClearTimeout(timeout){\
	(timeout).time_start = 0;\
	(timeout).duration = 0;}	
	
#define SetTimeout(timeout,durata){\
	(timeout).time_start = (time_counter);\
	(timeout).duration = (durata);}	
										
#define TimeoutExpired(timeout) ((time_counter-((timeout).time_start))>((timeout).duration))
#define ValidTimeoutExpired(timeout) (((timeout).duration!=0) && (time_counter-((timeout).time_start))>((timeout).duration))
#define TimeoutExpired2(timeout,additional_time) ((time_counter-((timeout).time_start))>((timeout).duration+(additional_time)))

#define	SIZE_VTACCHE			20

#define NUM_IN_REG		6	//SAA_port,INS_port,IAX_port,IAV_port,INA_port,plc_ingressi
#define NUM_OUT_REG		3	//OUT1_port,OUTB_port,plc_uscite


#define r_codice 	0
#define r_scheda	1
#define r_bit		2
#define r_stato		3
#define r_size		4

//Indice reference chiamati da assembly
#define REF_CHK_PROBE3D_READY	148
#define REF_GET_CONTATTO_PROBE3D	150

#define CheckNAN(a,b) if((a)!=(a)) a=b
#define IsNAN(a) ((a)!=(a))

#define NUM_SW_REGISTER 4

//---------------- CUSTOM TOOLS ------------------
#define NUM_CUSTOM_TOOL 5
#define flag_ct_enabled	0x00000001

//------------------------------------------------

#define NUM_MAX_MENU 15

#define NUM_PROCEDURE_ISO 20

#define isof_end (iso_fifo+L_ISO)

//Flag attivabili su registro "neb"
#define FLAG_SPRAY_LIQUIDO_AUTO		0x001	//Liquido automatico sull'accessorio corrente
#define FLAG_SPRAY_ARIA_AUTO		0x002	//Aria automatico sull'accessorio corrente

#define FLAG_SPRAY1_ARIA	 	0x004	//Aria 1
#define FLAG_SPRAY1_LIQUIDO		0x008	//Liquido 1

#define FLAG_SPRAY2_ARIA	 	0x010	//Aria 2
#define FLAG_SPRAY2_LIQUIDO		0x020	//Liquido 2

#define FLAG_SPRAY3_ARIA	 	0x040	//Aria 3
#define FLAG_SPRAY3_LIQUIDO		0x400	//Liquido 3

#define FLAG_SPRAY4_ARIA	 	0x100	//Aria 4
#define FLAG_SPRAY4_LIQUIDO		0x200	//Liquido 4

#define FLAG_SPRAY_SEMPRE_ATTIVI 	0x080	//Spray sempre attivi durante i movimenti in rapido

#define MODBUS_BUFFER_SIZE 100

//Condizioni di uscita da PosAssi
#define POS_ASSI_EXIT_NORMAL		1
#define POS_ASSI_EXIT_ALARM			2
#define POS_ASSI_EXIT_C_ROUTINE		3
#define POS_ASSI_EXIT_TIMEOUT		4

//------------------------------------------------
#define SET_BIT(reg,ibit) reg|=(1<<(ibit))
#define CLR_BIT(reg,ibit) reg&=~(1<<(ibit))
#define CHK_BIT(reg,ibit) ((reg & (1<<(ibit)))!=0)


//Flag Pa
#define pa_presenza		0x01	//Presenza asse
#define pa_disabilitato	0x02	//Asse disabilitato

//Flage Pe
#define pef_presenza_enc	0x01	//Presenza encoder
#define pef_azz_enc			0x02	//Azzeramento su encoder
#define pef_azz_solo_enc	0x04	//Azzeramento solo su encoder
#define	pef_inv_zero_enc	0x08	//Inversione livello logico attivazione zero encoder
#define	pef_azz_enc_esc		0x10	//Inversione livello logico attivazione zero encoder
#define	pef_chk_zero_enc	0x20	//Verifica zero encoder

//Indice flag encoder
#define pe_presenza_enc	0	//Presenza encoder
#define pe_azz_enc		1	//Azzeramento su encoder
#define pe_azz_solo_enc	2	//Azzeramento solo su encoder (NON USATO)
#define	pe_inv_zero_enc	3	//Inversione livello logico attivazione zero encoder (USATO SU SCNC)
#define	pe_azz_enc_esc 4	//Uscita da zero encoder
#define	pe_chk_zero_enc 5	//Verifica zero encoder

//Flag aar (assi di rotazione)
#define aar_abilitazione			0x01
#define aar_velocita_interpolate	0x02
#define aar_offset_5assi			0x04

//Flag E_abilita_o5assi
#define o5assi_iso	0x1
#define o5assi_cn	0x2


#define Sgn(a) ((a>=0)?1:-1)

#define NUM_PROG_M200 (10)

#define NUM_CUSTOM_PAR 10

//Flag multimandrino
#define	fmm_abilitazione		0x01
#define	fmm_no_riduzione_vel	0x02
#define fmm_abiltazione_preset	0x10

//Possibili valori tipo di fault
#define FLT_FAULT 	0
#define FLT_PAUSE	1
#define FLT_WARNING	2

//Custom tool
#define ct_enabled 0x01


#define MSG(name,txt_it,txt_in,txt_sp)\
segment("seg_msg") char  name##_it[]=txt_it;\
segment("seg_msg") char  name##_in[]=txt_in;\
segment("seg_msg") char  name##_sp[]=txt_sp;\
segment("seg_msg") char  name##_te[]="";\
segment("seg_msg") char* name##[]={name##_it,name##_in,name##_sp,name##_te}

//Scambio etichette assi rotazione
#define sABC_A2B	0x00001
#define sABC_B2A	0x00002
#define sABC_A2C	0x00004
#define sABC_C2A	0x00008
#define sABC_B2C	0x00010
#define sABC_C2B	0x00020
#define sABC_U2V	0x00040
#define sABC_W2V	0x00080
#define sABC_U2W	0x00100


#define Deg2Rad(a)			((a)*M_PI/180.)
#define Rad2Deg(a)			((a)*180./M_PI)

//Flag configurazione pompa a vuoto (parametro flv)
#define flv_doppio_canale	0x0001	//La pompa è a doppio canale
#define flv_abil_ch1			0x0002	//Abilita il controllo del canale 1 tramite pedale
#define flv_abil_ch2			0x0004	//Abilita il controllo del canale 2 tramite pedale
#define flv_no_valvola		0x0008	//Imposta modalità di funzionamento senza valvole (comanda direttamente accensione e spegnimento pompa)
#define flv_pressione_ch1		0x0010	//Imposta il canale 1 a controllo pressione (altrimenti controllo a vuoto)
#define flv_pressione_ch2		0x0020	//Imposta il canale 2 a controllo pressione (altrimenti controllo a vuoto)
#define	flv_spegni_pompa_su_off 0x0040	//Imposta spegnimento della pompa quando i canali sono chiusi (utilizzabile nelle pompe senza serbatoio per evitare accensione pompa inutile con valvole chiuse che perdono)
#define flv_controllo_esterno	0x0080	//Abilita o disabilita il controllo del vuoto tramite segnali esterni (CHK_ATTIVA_VUOTO1 ...)
#define flv_no_allarme_su_off	0x0100	//Imposta di non andare in allarme quando il vuoto viene spento volontariamente	
#define flv_mod_morsa		0x0200	//La pompa è in modalità controllo morsa quando configurata non presente
#define flv_pompa_automatica 0x0400	//Configura la pompa come automatica: nessun segnale fisico di ripristino, allarme vuoto diretto da pompa, unica uscita di comando ripristino x il trascinalastra

#define flv_mask 0xFFFF

//Flag apertura canali vuoto (variabile fcv)
#define fcv_canale1_aperto	0x0001	//Il canale 1 è aperto (vuoto o pressione)
#define fcv_canale2_aperto	0x0002	//Il canale 2 è aperto (vuoto o pressione)
	
//Stati del controllo pompa a vuoto (variabile stato_ControlloVuoto)
#define SCV_RIPRISTINO			-1
#define SCV_DISATTIVO			0
#define SCV_ATTIVO		 		1
#define SCV_INIT_ALLARME	 	2
#define SCV_ALLARME				3


//Map_Lastra.flag
#define flg_mappa_abilitato	0x01
#define	flg_mappa_eseguito	0x80


//Bit del flag Lastra[].flag
#define flg_lastra_valido	0x01
#define	flg_lastra_scala	0x02
#define	flg_lastra_svincolo_z0	0x04
#define	flg_lastra_eseguito	0x80


//Abilitazioni timer produzioni (attive a 0)
#define ATP_NO_FINE_CICLO	0x1
#define ATP_NO_M217			0x2
#define ATP_NO_RIPETIZIONI	0x4
#define ATP_ENABLE_AUTOMATION 0x8	//Attiva automazione incremento: maschera l'incremento su fine file e ripetizioni se effettuato incremento durante elaborazione iso
//Abilitazione incremento contapezzi su M1000 (bit area completata), attivo a 1
#define ATP_M1000_AREA_COMPLETED 0x10


#define FILE_PATH_SIZE 500

#define MAX_VEL_DIALAMA 6000

//Possibili valori del flag TST[].flag
#define FLG_TST_ESEGUITA	0x01
#define FLG_TST_POS_ISO_X	0x02
#define FLG_TST_POS_ISO_Y	0x04
#define FLG_TST_POS_ISO_Z	0x08
#define FLG_TST_POS_ISO_XYZ (FLG_TST_POS_ISO_X|FLG_TST_POS_ISO_Y|FLG_TST_POS_ISO_Z)


//Flag utensili diamantatrice
#define FlgDiaT_eccentricita 0x0001	//Abiltia correzione eccentricità dia tool


//Flag parametro acu abilitazione cambio utensile
#define acu_abilita_cu 					0x01
#define acu_disabilita_check_sgancio 	0x02


//Flag della variabile flagAllineaLastre 
#define FLG_ALLINEA_LASTRE_ENABLED			0x1
#define FLG_ALLINEA_LASTRE_DISABLE_LOAD		0x2


//Flag di configurazione posizione di sicurezza
#define flag_safety_position_valid_x X_funct
#define flag_safety_position_valid_y Y_funct
#define flag_safety_position_valid_z Z_funct
#define flag_safety_position_valid_a A_funct
#define flag_safety_position_valid_b B_funct
#define flag_safety_position_valid_c C_funct
#define flag_safety_position_valid_v V_funct
#define flag_safety_position_valid_w W_funct
#define flag_safety_position_valid_u U_funct
#define flag_safety_position_enabled 0x00000200

//Opzioni Run assegnabili a runOpt
#define bit_runOpt_disabilita_perc	0

#define runOpt_disabilita_perc	(1<<bit_runOpt_disabilita_perc)

//Dimensione del buffer lettura runtime calibro con ritardo (ritardo solitamente 12ms, imposto 24 posizioni per un periodo di campionamento di 0.5ms)
#define CAL_READ_DATA_SIZE	24
//Periodo di campionamento 0.5ms
#define CAL_READ_PERIOD	(5*dmsec)
//Dimensione del buffer lettura runtime calibro con ritardo già compensato
#define CAL_DATA_SIZE	10

// Indici per accesso al vettore calReadData
#define crd_time 0
#define crd_x 	1
#define crd_y 	2
#define crd_z 	3
//Dimensione della struttura
#define crd_size 4


// Indici per accesso al vettore calData
#define cd_time 0
#define cd_x 	1
#define cd_y 	2
#define cd_net_z 3
//Dimensione della struttura
#define cd_size 4

// Indici per accesso alla struttura ContactSensorMeasure
#define cm_time 0
#define cm_x 	1
#define cm_y 	2
#define cm_z 	3
#define cm_data	4

//Valori assomibili da E_acs e X_acs per discriminare l'accessorio in uso
#define ACS_NULL		-1
#define ACS_PROBE 		1
#define ACS_PROBE_3D 	2
#define ACS_CAGE		3
#define ACS_VISION		4

#define SIZEOF_BUFFER 50

#define NUM_COLLISION_BOX 10

#define MAX_UTENSILI 15

#define MAX_MULTIMANDRINO 5
#define MAX_DAA 4
#define MAX_G54 20
#define MAX_CFA 12

#endif
