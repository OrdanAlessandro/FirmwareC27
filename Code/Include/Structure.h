#ifndef STRUCTURE_H
#define STRUCTURE_H

#include "define.h"
#include "..\Utility\V3.h"
#include "..\Utility\V9.h"
#include "..\Utility\Plane.h"
#include "..\Utility\Quaternion.h"
//-------------------------------------------------------------------
//
//	structure.h
//
//-------------------------------------------------------------------

typedef struct {
	int		nro_blocco_iso;		// numero blocco iso
	int 	cmd;				// tipo di comando
	int 	flag_assi;			// flag validità variabili
	//----------------------------------------------------
	float	cosx;			// coseno direttore asse X/coseno della lunghezza arco se arco XY o XZ
	float	cosy;			// coseno direttore asse Y/coseno della lunghezza arco se arco YZ
	float	cosz;			// coseno direttore asse Z
	float	cosa;			// coseno direttore asse A
	float	cosb;			// coseno direttore asse B
	float	cosc;			// coseno direttore asse C
	float   cosv;			// coseno direttore asse V
	float	cosw;			// coseno direttore asse W
	
	float	xid;			// pos iniziale	asse X in livelli - centro x dell'arco XY/XZ in livelli
	float	yid;			// pos iniziale	asse Y in livelli - centro y dell'arco XY/YZ in livelli
	float	zid;			// pos iniziale	asse Z in livelli - centro z dell'arco XZ/YZ in livelli
	float	aid;			// pos iniziale	asse A in livelli
	float	bid;			// pos iniziale	asse B in livelli
	float	cid;			// pos iniziale	asse C in livelli
	float	vid;			// pos iniziale	asse V in livelli
	float	wid;			// pos iniziale	asse W in livelli
	
	int		len;			// lunghezza vettore in impulsi motore
	float	Vim;			// velocità iniziale vettore in impulsi motore / sec.
	float	Vfm;			// velocità finale vettore in impulsi motore / sec.
	float	Vmt;			// velocità massima vettore in impulsi motore / sec.
	float	Kinterp_max;	// fattore correzione massimo velocità interpolate assi rotazione
	float	Kinterp_fin;	// fattore correzione finale (da raggiungere a fine movimento) velocità interpolate assi rotazione
	
	float	Acc;			// accelerazione movimento in mm/(sec*ciclo)
	float	Acc_inv;		//1/(2*Acc) con Acc espressa in livelli/ciclo^2
	
	int		agiri;			// numero giri della coordinata	iniziale asse A
	int		bgiri;			// numero giri della coordinata	iniziale asse B
	int		cgiri;			// numero giri della coordinata	iniziale asse C
	int		vgiri;			// numero giri della coordinata	iniziale asse V
	int		wgiri;			// numero giri della coordinata	iniziale asse W
	
	int		auxint;			// codice operativo aggiuntivo nella riga iso (di solito di tipo F)
	float	auxfloat;		// valore associato al codice operativo	aggiuntivo nella riga iso
	int		s_auxint;		// codice operativo aggiuntivo di tipo S nella riga iso
	float	s_auxfloat;		// valore associato al codice operativo	S nella	riga iso
	
	float	posx_i;			// pos. iniziale x in mm
	float	posy_i;			// pos. iniziale y in mm
	float	posz_i;			// pos. iniziale z in mm
	
	float	posx_f;			// pos. finale x in mm
	float	posy_f;			// pos. finale y in mm
	float	posz_f;			// pos. finale z in mm
	
	float	centrox;		// centro x in mm
	float	centroy;		// centro y in mm
	float	centroz;		// centro z in mm
	
	float	raggio;			// raggio in mm
	float	inv_radius;		// 1/radius
	float	angolo_i;		// angolo iniziale arco
	//---------------------------------------------------
	int		nLine;			// indice N di blocco della linea
	
} VETTORE;

//Dati specifici G123 inseriti nella struttura vettore a partire dall'indirizzo posx_i
typedef	struct {
	//Attesa tra la prima ricerca contatto e la seconda
	int attesa_ripetizione_ms;
	//Velocità di ricerca secondo contatto in mm/s
	float velocita_fine;
	//Ripetizizioni
	int ripetizioni;
	
}G123_DATA;

typedef struct{
	int		nro_blocco_iso;		// numero blocco iso
	int 	cmd;				// tipo di comando
	int 	flag_assi;			// flag validità variabili
	//----------------------------------------------------
	int 	function_iso;		// function iso
	int		torretta;			// se abilitato specifica la torretta di cui fare il controllo integrità
}VETTORE_M180;



typedef	struct {
	int		nro_blocco_iso;	// numero blocco iso
	int		cmd;			// tipo	di comando
	int		flag_assi;		// flag	esecuzione vettore
	//----------------------------------------------------
	
	float	cosx;			// coseno direttore asse X/coseno della lunghezza arco se arco XY o XZ
	float	cosy;			// coseno direttore asse Y/coseno della lunghezza arco se arco YZ
	float	cosz;			// coseno direttore asse Z
	float	cosa;			// coseno direttore asse A
	float	cosb;			// coseno direttore asse B
	float	cosc;			// coseno direttore asse C
	float   cosv;			// coseno direttore asse V
	float   cosw;			// coseno direttore asse W
	
	float	xid;			// pos iniziale	asse X in livelli - centro x dell'arco XY/XZ in livelli
	float	yid;			// pos iniziale	asse Y in livelli - centro y dell'arco XY/YZ in livelli
	float	zid;			// pos iniziale	asse Z in livelli - centro z dell'arco XZ/YZ in livelli
	float	aid;			// pos iniziale	asse A in livelli
	float	bid;			// pos iniziale	asse B in livelli
	float	cid;			// pos iniziale	asse C in livelli
	float	vid;			// pos iniziale	asse V in livelli
	float	wid;			// pos iniziale	asse W in livelli

	int		len;			// lunghezza vettore in	livelli
	
	float	Vim;			// velocità iniziale vettore in	mm/s
	float	Vfm;			// velocità finale vettore in mm/s
	float	Vmt;			// velocità massima vettore in mm/s
	float	Kinterp_max;	// fattore correzione massimo velocità interpolate assi rotazione
	float	Kinterp_fin;	// fattore correzione finale (da raggiungere a fine movimento) velocità interpolate assi rotazione
	
	float	Acc;			// accelerazione movimento in mm/(sec*ciclo)
	float	Acc_inv;		//1/(2*Acc) con Acc espressa in livelli/ciclo^2
	//---------------------------------------------------
	int		agiri;			// numero giri della coordinata	iniziale asse A
	int		bgiri;			// numero giri della coordinata	iniziale asse B
	int		cgiri;			// numero giri della coordinata	iniziale asse C
	int		vgiri;			// numero giri della coordinata	iniziale asse V
	int		wgiri;			// numero giri della coordinata	iniziale asse W

	int		auxint;			// codice operativo aggiuntivo nella riga iso (di solito di tipo F)
	float	auxfloat;		// valore associato al codice operativo	aggiuntivo nella riga iso
	int		s_auxint;		// codice operativo aggiuntivo di tipo S nella riga iso
	float	s_auxfloat;		// valore associato al codice operativo	S nella	riga iso
	
	//----------------------------------------------------
	//PArametri specifici VETTORE_RICERCA_CONTATTO
	float	AccArresto;		// accelerazione movimento in mm/(sec*ciclo)
	float	AccArresto_inv;	// 1/(2*Acc) con Acc espressa in livelli/ciclo^2
	int		SpContatto;		// ascissa posizione contatto effettuato
	
} VETTORE_RICERCA_CONTATTO;




typedef struct{
	//48 locazioni disponibili	
	int 	function;
	float	X_value;
	float	Y_value;
	float 	Z_value;
	float	A_value;
	float 	B_value;
	float 	C_value;
	float 	V_value;
	float	W_value;
	float 	U_value;
	float 	S_value;
	float 	F_value;
	float 	M_value;
	float 	T_value;
	float 	I_value;
	float 	J_value;
	float 	K_value;
	float 	D_value;
	float 	H_value;
	float 	P_value;
	float 	R_value;
	float 	Q_value;
	float	L_value;
	float 	O_value;
	float	E_value;
	//25 occupate/48
}SUBP_AUX_DATA;

typedef	struct {
	int		nro_blocco_iso;	// numero blocco iso
	int		cmd;			// tipo	di comando
	int 	flag_assi;			// flag validità variabili
	//----------------------------------------------------
	SUBP_AUX_DATA data;
	bool	stop_elab_iso;
} VETTORE_M200;


typedef struct{
	int		nro_blocco_iso;		// numero blocco iso
	int 	cmd;				// tipo di comando
	int 	flag_assi;			// flag validità variabili
	//----------------------------------------------------
	SUBP_AUX_DATA data;
}VETTORE_M1000;


//Vettore per il passaggio a exec iso di un comando USB #\...
typedef	struct {
	int		nro_blocco_iso;	// numero blocco iso
	int		cmd;			// tipo	di comando
	int 	flag_assi;		// flag validità variabili
	//----------------------------------------------------
	char	cmd_string[sizeof(VETTORE)-2];
}VETTORE_CMD_USB;


//Vettore utilizzato per passare i parametri di tastatura punto Z in exec iso
typedef struct{
	int		nro_blocco_iso;	// numero blocco iso
	int		cmd;			// tipo	di comando
	int		flag_assi;		// flag	esecuzione vettore
	//----------------------------------------------------
	int 	measure_function_id;
	void (*measure_function_ptr)(void); 	//Funzione di misura da applicare (min/max, derivative min/max, ecc..)
	int		probe_id;			//Indice tastatura dove salvare il dato
	V9		pt_pos_iso;			//Posizione teorica in coordinate ISO  del punto ricercato
}VETTORE_PROBING_FUNCTION;


typedef struct {
    int   	stato;		// =1 se cono presente
	float	Xpos;		// posizione X
	float	Ypos;		// posizione Y
	float	preset;		// preset in mm
	float	dxs;		// svincolo in X
	float	dys;		// svincolo in Y
	float	radius;		// raggio utensile
	int		integro;	// =0 se utensile integro
	int		gemello;	// #0 se esiste ut. gemello
} TORRETTA;


typedef struct {
	double	xpos;		// posizione X
	double	ypos;		// posizione Y
	double	zpos;		// posizione Z
} RIPETIZIONI;


// ---------------------------------------------------------
// 	VETTORE ASSE	
// ---------------------------------------------------------

typedef struct {
	char 	Sa;			// suffisso asse (X,Y,Z,K,H,L)
	int		Pa;			// presenza asse (1 si, 0 no)
	int		Fm;			// flag motore
	int 	impulsi_giro_encoder;//Numero di impulsi encoder per giro completo dell'asse (non del motore)
	float	Ni;			// Numero impulsi giro motore sistema brushless	con azionamenti	impulsati
	float	Pv;			// Passo vite (al limite per assi rotanti 360)
	float	Qr;			// Rapporto di riduzione asse
	int		Dr;			// Direzione asse (1) o (-1)

// fattori di conversione
		
	float	Fxi;		// Fattore di conversione gradi o mm - impulsi motore
	float	Fix;		// Fattore di conversione impulsi motore - gradi o mm
	int		Nl;			// Numero livelli per impulso motore (risoluzione impulso)
	float	inv_Nl;		// Numero impulsi per livelli (conversione livelli==>impulsi)
	int		livelli_giro;	//Numero di livelli per giro dell'asse (non del motore)
	float	Ift;		// Impulsi su frequenza	di timer
		
// limiti al movimento
		
	float	Cfq;		// coefficiente quadrante lavoro
	int		lim;		// movimento limitato asse
	float	Li;			// Limite inferiore corsa asse (mm)
	float	Ls;			// Limite superiore corsa asse (mm)
	int		lim_inf_i;	// limite inferiore in impulsi
	int		lim_sup_i;	// limite superiore in impulsi

// encoder		

	int		Pe;			// Presenza encoder
	int		De;			// Parametro direzione encoder (1) o (-1)
	float	Ne;			// Numero inpulsi giro encoder
	float	Ei;			// Errore massimo di inseguimento posizione (micron)
 	float	Fei;		// Fattore di conversione gradi o mm - impulsi encoder
	float	Fie;		// Fattore di conversione impulsi encoder - gradi o mm
	float	Rem;		// Rapporto impulsi encoder / impulsi motore
	int		Epos;		// encoder pos corrente
	int		Elp;		// encoder lettura precedente
	int		Einp;		// input porta encoder

// accelerazioni

	float	mx_Acc;		// Accelerazione max asse (mm/sec^2 o grad/sec^2)
	float	mx_Vel;		// Velocità max asse (mm/sec o grad/sec)
	float	op_Vel;		// velocità operativa
	float	jAcc;		// accelerazione su fq_timer
	float	jDec;		// decelerazione su fq_timer
	float	jmDec;		// decelerazione media

// esecuzione

	int		Iflag;		// interrupt flag 
	char*	Fmove;		// function addr MOVE
	char*	Fdir;		// function addr CHKDIR
	char*	Fadd;		// function addr in GoHome

// gohome

	char*	Sinp;		// sensore input porta
	int		Smsk;		// sensore mask
	int		Sius;		// sensore impulsi in uscita
	int		Scnt;		// sensore cnt impulsi in uscita

// posizione

	int		Cpos;		// pos corrente asse
	int		Ngiri;		// n.ro giri x asse di rotazione
	int		xErr;		// errore asse

	float	Vc;			// velocità corrente
	float	Ve;			// velocità esecuzione
	int		Sr;			// spazio rimanente
	int		impulsi_giro_asse;	//Impulsi per un giro dell'asse (non del motore)
	int		X_pt;		// numero impulsi già effettuati
	
	char*	Eport;		// porta encoder
	int		Emsk;		// zero encoder mask
	float	Ez;			// distanza azzeramento su encoder
	int		Ezpos;		// distanza calcolata
	int		DiffGB;		// differenza su filtro GB
	float	Aux;		// parametro ausiliario
} VETTORE_ASSE;



typedef struct {
	int		Opos;		// old pos
	int		Spos;		// pos inviata
	int		Sdis;		// distanza inviata
	float	Jpos;		// pos asse a inizio jog
	float	Ppos;		// pos asse a inizio pausa
	int		Npos;		// pos da raggiungere
	int		Err;		// errore asse
	//Massima velocità di intersezione in unita/sec asse
	float	Vi;
	// deve aggiornare visualizzazione
	bool	updatePos;	
	
} VETTORE_ASSE_SDRAM;

	
typedef struct {
	int		n_disp;		// nro dispositivo FSB.
	int		n_porta;	// nro porta dispositivo FSB.
	int		R_w;		// combinazione bit 6 e 7 per indicare gli stati di: Leggi dato(00:0), Leggi stato(11:3), Scrivi comando (10:2), Scrivi dato (01:1).
	int		Addr_cmd;	// parola con indirizzo porta,dispositivo,comandi.
	int		FSB_dato;	// dato da scrivere su un porta write.
} PORTA_FSB;


typedef struct {
	int	 	Na;			// nro assi coinvolti nella fase di gohome.
	char  	Sa[6];		// array di caratteri che identificano gli assi
} HOME_STRUCT;


typedef struct {
	int		flag;		// posizione abilitata
	double	xpos;		// posizione X
	double	ypos;		// posizione Y
	double	hvalue;		// valore H
} DAA;


typedef struct {

	int 	flag;			// 0 flag vettore
	int		Spr;			// 1 spazio rimanente
	int		Nliv;			// 2 n.ro livelli
	float	Vc;				// 3 velocità corrente
	float	Vmax;			// 4 velocità max
	float	acc;			// 5 coeff. accelerazione
	float	dec;			// 6 coeff. decelerazione
	float	Kdec;			// 7 coeff. 1/2*dec
	char*	Vaddr;			// 8 indirizzo vettore asse
		
} VETTORE_SERVIZIO;


typedef struct {
	int		abm;		// abilitazioni
	int		tpm;		// tipo mandrino
	int		neb;		// nebulizzatori
	float	xpos;		// interasse X
	float	ypos;		// interasse Y
	float	preset;		// preset utensile
} MULTI_MANDRINO;

	
//posizioni iniziali predefinite
typedef struct {
	double	xpos;		// posizione X
	double	ypos;		// posizione Y
	double	zpos;		// posizione Z
	double	hpos;		// posizione H
} POSG;


typedef struct {
	int		Pa;			// presenza asse
	float	Li;			// limite inferiore
	float	Ls;			// limite superiore
	int		Fm;			// flag motore
	float	Ni;			// numero impulsi
	float	Pv;			// passo vite
	float	Qr;			// rapporto riduzione
	int		Dr;			// direzione asse
	int		Pe;			// presenza encoder
	int		De;			// direzione encoder
	float	Ne;			// impulsi encoder
	float	Ei;			// errore inseguimento
	float	mx_Vel;		// velocità max
	float	mx_Acc;		// accelerazione max
	float	Ez;			// errore azzeramento su encoder
} CFG_ASSI;

//Parametri Flash calcolo velocità assi
typedef	struct {
	float 	mx_Vel_int[12];	// massima velocità di intersezione per ogni asse in unità/s (mm/s, °/s,ecc)
	float 	free1[12];		// riservato per usi futuri
	float	free2[12];		//riservato per usi futuri
	float 	mx_Acc_Curve;	// massima accelerazione nelle curve
	float	mx_Dev_Curve;	// massima deviazione nell'analisi interpolazione archi
} CFG_VEL;

typedef	struct {
	int		flag;		// flag	lastra
	int		idx_G;		// indice G
	float	dxc2;		// distanza X secondo foro
	float	dyc2;		// distanza Y secondo foro
	float	dxph;		// distanza X tastatura	H
	float	dyph;		// distanza Y tastatura	H
	float	xc1;		// posizione X primo foro
	float	yc1;		// posizione Y
	float	xc2;		// posizione X secondo foro
	float	yc2;		// posizione Y
	float	xph;		// posizione X di tastatura H
	float	yph;		// posizione Y di tastatura H
	float	xcforo1;	// posizione misurata X centro primo foro
	float	ycforo1;	// posizione misurata Y
	float	xcforo2;	// posizione misurata X centro secondo foro
	float	ycforo2;	// posizione misurata Y
	float	zrapido;	// abbassamento	Z in rapido
	float	hvalue;		// spessore materiale calcolato
	float	angolo;		// valore angolo
	float	seno;
	float	coseno;
} LASTRA;

typedef	struct {
	int		flag;		// flag	lastra
	int		cnt;		// n.ro	punti mappati
	float	xc1;		// posizione X primo estremo
	float	yc1;		// posizione Y
	float	xc2;		// posizione X secondo estremo
	float	yc2;		// posizione Y
	float	risxy;		// risoluzione XY
	float	zrapido;	// abbassamento	Z in rapido
	//Variabili ausiliarie
	float	delta_x;
	float	delta_y;
	int 	ndiv_x;
	int 	ndiv_y;
} MAPPATURA_LASTRA;


typedef struct {
	int		flag;		// posizione abilitata
	float	xpos;		// posizione X
	float	ypos;		// posizione Y
	float	zvalue;		// differenza Z
} MAPPATURA;


//Struttura che condivide lo stesso spazio di memoria di MAP, riorganizzandolo in maniera
//più pratica ai fini di alcune tastature. La dimensione disponibile è MAX_TST_PUNTI
typedef struct {
	int		flag;		// flag vari
	V3		pt_pos_abs;	// posizione teorica assoluta del punto ricercato
	V9		pt_pos_iso;	// posizione teorica in coordinate ISO  del punto ricercato
	
	V3		pt_prb;		// posizione misurata in posizione assolute, Z rispetto al piano Z0
	V3		pt_rel;		// posizione misurata in posizione relative all'origine corrente (DOVE IMPLEMENTATO)
	V3		pt_abs;		// posizione misurata in posizione assolute (DOVE IMPLEMENTATO) utilizzato per salvare la quota assoluta nell'elaborazione script batch
	double 	radius;		// raggio del foro/cilindro misurato, per comandi di ricerca foro/cilindro
} TASTATURA;


typedef	struct {
	double	x[3]; 		// punti del piano
	double	y[3];
	double	z[3];
	double	coeff_A;	// coefficienti per piano inclinato
	double	coeff_B; 
	double	coeff_C; 
	double	coeff_D;
	int		flag;		// valida i coeff. del piano
} G14_DATA;


typedef	struct {
	double	x; 			// punti del piano
	double	y;
	double	z;
	int		flag;		// valida la tastatura del punto
} G114_DATA;


typedef  struct{
	long double ca;
	long double cb;
	long double r2;
}CIRCLE;


typedef struct{
	char	numero_sottoprogramma;	//1,2,...
	short	numero_byte;			//numero bytes
	int		checksum;				//checksum
	char	buffer[SIZE_COMANDI_SOTTOPROGRAMMA];
}SOTTOPROGRAMMA;

typedef struct{
	int		codice;	
	int		scheda;			
	int		bit;
	int		stato;			
}REFERENCE;

//Struttura di supporto agli ingressi da PLC da filtrare dai segnali
//flottanti di test. Mantiene i contatori destinati alla memorizzazione
//del tempo trascorso dall'ultima variazione del segnale
typedef struct{
	//Contatore tempo segnale stabile dall'ultima variazione (pre-filtaggio)
	int test_time_on;
	int test_time_off;
	//Contatore tempo segnale filtrato stabile dall'ultima variazione
	int time_on;
	int time_off;
	//Contatore numero di test stabili del segnale
	unsigned int count_on;
	unsigned int count_off;
	//Variabile di stato ausiliaria
	int status;
} FILTRO_INGRESSO;


typedef struct TAG_POS_ASSI_DATA{
	bool 	rotazione_completa:1;		//Se settato effettua rotazioni complete valutando i giri. In caso contrario posiziona assi di rotazione al multiplo giro più vicino
	bool	non_bloccante:1;			//Se settato mette in esecuzione il movimento in modo non bloccante (solo per PosAssiAux e G52 con vect_addr settato al vettore corrente)
	bool	movimento_relativo:1;		//Esegue movimento relativo pari al valore assegnato a ciascun asse
	bool 	salta_check_limiti:1;		//Se settato non controlla i limiti movimento
	bool	normalizza_velocita:1;		//Se settato effettua compensazione velocità di esecuzione in base al rapporto delle Fxi
	bool	disabilita_percentuale:1;	//Se settato disabilita la variazione % della velocità
	bool	disabilita_accelerazione:1;	//Se settato disabilita la rampa di accelerazione, imposta velocità iniziale a quella indicata
	
	int		opt_cmd;	//Comando ausiliare da associare al vettore movimento
	int		function;
	int		D_value;
	float	X_value;
	float	Y_value;
	float	Z_value;
	float	A_value;
	float	B_value;
	float	C_value;
	float	V_value;
	float	W_value;
	float	F_value;
	float 	I_value;
	float   J_value;
	float   T_value;
	char *	asm_routine;
	int    	(*c_routine)(struct TAG_POS_ASSI_DATA *);
	int 	flag_emergenza;
	int 	flag_pausa;
	VETTORE *vect_addr;				//Eventuale puntatore a vettore di esecuzione esterno
	int		max_wait;	//Massima attesa in millisecondi di esecuzione del comando. Scaduto il tempo ferma il movimento e ritorna
	int		exit_value; //Parametro utilizzabile in uscita dalla funzione per riportare eventuali condizioni di arresto dell'operazione
	void*   aux_param;	//Puntatore utilizzabile dalla funzione c_routine per accedere ad eventuali dati richiesti dall'elaborazione
}POS_ASSI_DATA;

typedef struct{
	POS_ASSI_DATA *mdata;
	//Attesa prima di ripetere la tastatura la seconda volta
	int attesa_ripetizione_ms;
	//Velocità mm/s di seconda ricerca contatto
	float velocita_fine;
}PROBING_DATA;


typedef struct{
	char *testo;	//Testo riga 1+2 se testo2=NULL, oppure solo riga 1
	char *testo2;	//Testo riga 2 se != NULL
	int cmd;	
}MENU;


typedef struct{
	float x;		//Posizione X primo punto in basso a sx
	float y;		//Posizione Y primo punto in basso a sx
	int num_div_x;	//Numero colonne
	int num_div_y;	//Numero righe
	float dx;		//Distanza tra le colonne
	float dy;		//Distanza tra le righe
	int	index;		//Indice posizione corrente
}MATRICE_POSIZIONI;


typedef struct{
	//Tempo di iniziale
	int time_start;
	//Durata del timeout
	int duration;
}TIMEOUT;


typedef struct{
	int	flag;
	char nome[17];
	float offset_x;
	float offset_y;
	float preset;
	int	ireference_up;
	int ireference_dw;
	int	isubprogram_on;
	int isubprogram_off;
	int isubprogram_preset;
	int spray_aria_auto:4;		//Indice del nebulizzatore M7
	int spray_liquido_auto:4;	//Indice del nebulizzatore M8
	int free1:24;
	int free2;
	int free3;
	int free4;
	int free5;
}CUSTOM_TOOL;

typedef struct{
	char* ptr_iso;	//Puntatore alla fifo ISO dove inizia la procedura
	int	start_line;	//Numero prima riga della procedura	
}PROCEDURA_ISO;

typedef struct{
	int	flag;
	char nome[17];
	float value;
}CUSTOM_PARAMETER;


//Vettore utilizzato per passare i parametri di verifica tastatura in exec iso
typedef struct{
	int		nro_blocco_iso;	// numero blocco iso
	int		cmd;			// tipo	di comando
	int 	axis_flag;
	V3		expected_pt1;
	V3		measured_pt1;
	V3		measured_pt2;
	float	measured_angle;
	float	measured_radius;
	
	float	tolerance;
	float 	expected_distance;
	float 	expected_angle;
	float 	expected_radius;
	
	int 	probe_id1;
	int 	probe_id2;
	int		fault_type;	//FLT_FAULT, FLT_PAUSE, FLT_WARNING
	int		user_type;
}VETTORE_MEASURE_POINTS;

//Vettore utilizzato per passare i parametri di tastatura punto Z in exec iso
typedef struct{
	int		nro_blocco_iso;	// numero blocco iso
	int		cmd;			// tipo	di comando
	int		flag_assi;		// flag	esecuzione vettore
	//----------------------------------------------------
	float 	feedrate;			//Velocità di ricerca contatto
	float	max_pos_ricerca_z; 	//Massima posizione di ricerca Z assoluta
	float	sollevamento_z; 	//Sollevamento da contatto (Z positiva a salire): 0=ritorna al punto di partenza
}VETTORE_PROBING;

typedef struct{
	int ripetizioni;
	double feedrate;
	double z_ricerca;
	double raggio_iniziale;
	double raggio_finale;
	bool muovi_al_centro;
	bool media_misure;
	bool angoli_specificati;
	double angolo1;
	double angolo2;
	double angolo3;
}DatiRicercaContatto;


typedef struct{
	int time_interrupts;
	double x;
	double y;
	double z;
}ContactSensorReadData;

typedef struct{
	int time_interrupts;
	double x;
	double y;
	double z; //Posizione Z scorporata della compressione
}ContactSensorData;

typedef struct{
	int time_interrupts;
	double x;
	double y;
	double z; 		//Posizione Z scorporata della compressione
	double data;	//Valore di supporto usato per i calcoli
}ContactSensorMeasure;


typedef enum{
	STATO_NDEF = 0,
	STATO_NULLO,
	STATO_GOHOME,
	STATO_INATTIVO,
	STATO_EMERGENZA,
	STATO_JOG,
	STATO_RUN,
	STATO_PAUSA,
	STATO_PAUSA_LOAD_ISO	
}StatoCN;

typedef struct{
	//Abilitazione
	int flag;
	//Indice dell'origine da usare/centro rotazione asse 
	int origin_index;
	//Bit liberi della vecchia variabile rotary_axis_index
	int free1:24;
	//Indice secondo asse di rotazione/0 per fixed: primo asse->secondo asse (es. A per F35). Non usato se singolo asse
	unsigned int rotary_axis_index2:4;
	//Indice primo asse di rotazione/0 per fixed: box->primo asse (es. B per F35)
	unsigned int rotary_axis_index1:4;
	

	//Estremi
	V3 pt_min;
	V3 pt_max;
	//Lasciati come scorta
	int free2[10];
}COLLISION_BOX;



enum SwRegisterBit{
	BIT_RICHIESTA_CARICAMENTO	= 0x01,	//bit0
	BIT_AREA_OCCUPATA			= 0x02,	//bit1
	BIT_AREA_COMPLETATA			= 0x04,	//bit2
	BIT_AREA_CARICATA			= 0x08,	//bit3
	BIT_APRI_MORSA				= 0x10,	//bit4
	BIT_APRI_PRESSORE			= 0x20,	//bit5
	BIT_ATTESA_CARICAMENTO		= 0x40,	//bit6
	BIT_AREA_DISABILITATA		= 0x80 	//bit7
};


typedef struct{
	//Timer statistiche produzione in MILLISECONDI
	unsigned int timer_RUN;		//Tempo totale nello stato di RUN
	unsigned int timer_PAUSE;	//Tempo totale nello stato di PAUSA
	unsigned int timer_CU;		//Porzione di timer_RUN relativa ai cambi utensile
	unsigned int timer_LOAD;	//Porzione di timer_RUN relativa al carico macchina
	unsigned int timer_PRESET;	//Porzione di timer_RUN relativa al controllo utensile
	unsigned int timer_PROBING;	//Porzione di timer_RUN relativa alla tastatura (non ancora implementato in maniera diffusa)
}ProductionTimers;

enum{
	TEMPORARY_VIEW,
	PERMANENT_VIEW,
	TEMPORARY_ESC_VIEW
};


typedef struct{
	double  x;
	double  y;
}V2;

#endif


