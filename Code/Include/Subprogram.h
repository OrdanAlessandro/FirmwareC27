#ifndef SUBPROGRAM_H
#define SUBPROGRAM_H

#include "structure.h"
#include "..\Utility\V9.h"

 #define SIZE_STR_VALUE 33
 #define NUM_SUBPROGRAM_REG 10
 
//Flag resettati al caricamento del sottoprogramma
#define SUBPRG_FLAG_0		0x00000001
#define SUBPRG_FLAG_1		0x00000002
#define SUBPRG_FLAG_2		0x00000004
#define SUBPRG_FLAG_3		0x00000008
#define SUBPRG_FLAG_4		0x00000010
#define SUBPRG_FLAG_5		0x00000020
#define SUBPRG_FLAG_6		0x00000040
#define SUBPRG_FLAG_7		0x00000080
#define SUBPRG_FLAG_8		0x00000100
#define SUBPRG_FLAG_9		0x00000200
#define SUBPRG_FLAG_10		0x00000400
#define SUBPRG_FLAG_11		0x00000800
#define SUBPRG_FLAG_12		0x00001000
#define SUBPRG_FLAG_13		0x00002000
#define SUBPRG_FLAG_14		0x00004000
#define SUBPRG_FLAG_15		0x00008000
#define SUBPRG_FLAG_MASK	0xffff0000
 
#define SUBPRG_FLAG_MESSAGE 	SUBPRG_FLAG_0
#define SUBPRG_FLAG_WAIT_SEQ 	SUBPRG_FLAG_1
#define SUBPRG_FLAG_COND_FLAG_OR SUBPRG_FLAG_2
#define SUBPRG_FLAG_COND_FLAG_AND SUBPRG_FLAG_3
#define SUBPRG_FLAG_LOAD_STATUS_AUTO SUBPRG_FLAG_4

//Flag non resettati mai
#define SUBPRG_FLAG_16		0x00010000
#define SUBPRG_FLAG_17		0x00020000
#define SUBPRG_FLAG_18		0x00040000
#define SUBPRG_FLAG_19		0x00080000
#define SUBPRG_FLAG_20		0x00100000
#define SUBPRG_FLAG_21		0x00200000
#define SUBPRG_FLAG_22		0x00400000
#define SUBPRG_FLAG_23		0x00800000
#define SUBPRG_FLAG_24		0x01000000
#define SUBPRG_FLAG_25		0x02000000
#define SUBPRG_FLAG_26		0x04000000
#define SUBPRG_FLAG_27		0x08000000
#define SUBPRG_FLAG_28		0x10000000
#define SUBPRG_FLAG_29		0x20000000
#define SUBPRG_FLAG_30		0x40000000
#define SUBPRG_FLAG_31		0x80000000
 
//Tipo di IF in analisi
#define COND_OFF 	0
#define COND_IF  	1
#define COND_IF_NOT 2


typedef struct PROTO_SUBPROGRAM_DATA{
	int 	id;					//Numero sottoprogramma
	
	
	bool 	sequenza_attiva:1;
	bool	esecuzione_attiva:1;
	bool	invia_variazione_riga:1;
	bool	alarm_mode:1;	//Flag settato in caso di esecuzione gestione allarme del sottoprogramma
	
	int 	(*function_ptr)(struct PROTO_SUBPROGRAM_DATA *);	//Puntatore alla funzione sequenza
	const char 	*pnt;
	const char 	*start_pnt;			//Puntatore all'inizio del sottoprogramma, utilizzabile per ripartire
	const char 	*line_pnt;		//Puntatore all'inizio della riga corrente
	int     flag;				//Flag generico per opzioni da passare al sottoprogramma
	float	fparam;				//Parametro generico float da passare al sottoprogramma
	int		iparam;				//Parametro generico int da passare al sottoprogramma
	int 	phase;
	int 	line;				//Riga sottoprogramma in esecuzione
	int 	old_line;			//Riga precedente sottoprogramma in esecuzione
	TIMEOUT	timeout;
	TIMEOUT	timeout1;
	int 	function;
	int 	logic_test;			//Condizione logica in test: NE EQ GE...
	
	//Flag settato dai comandi per gestire una successiva istruzione di IF
	int 	condition_code;
	
	int		logic_level;		//Livello del blocco condizionale (if innestate) 0=fuori da ogni blocco logico
	int 	logic_stack;		//Stack di esecuzione dei blocchi condizionali: ciascun bit è associato alla condizione di esecuzione del livello corrispondente
	
	int		elapsed_time;
	int 	counter[10];		//10 contatori disponibili per effettuare valutazioni varie e test
	float	M_value;
	
	float	X_value;
	float	Y_value;
	float	Z_value;
	float	A_value;
	float	B_value;
	float	C_value;
	float	V_value;
	float	W_value;
	float	U_value;
	float	D_value;
	float 	I_value;
	float	J_value;
	float	K_value;
	float	F_value;
	float  	P_value;
	float   R_value;
	float 	G_value;
	float 	S_value;
	float 	T_value;
	float	H_value;
	float	Q_value;
	float	L_value;
	float	O_value;
	float	E_value;
	float	AT_value;
	
	//Variabili a uso interno al sottoprogramma
	float	var1;
	
	//Registri utilizzabili per acquisire dati, effettuare operazioni, ecc
	float 	registers[NUM_SUBPROGRAM_REG];
	
	//---
	V9		saved_position;	//Posizione assi salvabile e ripristinabile
	char	STR_value[SIZE_STR_VALUE];
	
	
	//Flag di check condizioni di allarme e pausa, settati a inizio sottoprogramma e modificabili dal sottoprogramma stesso
	int		flag_emergenza;
	int		flag_pausa;
	int		save_flag_emergenza;
	int		save_flag_pausa;
	float	save_vxr;
	int 	alarms_stk;	//Flag allarmi sticky. Salva le condizioni di allarme verificatesi durante l'esecuzione del sottoprogramma
	SUBP_AUX_DATA *  data;			//Struttura parametri esterna passata al sottoprogramma
	unsigned int iterations;	//Memorizza numero di iterazioni del programma
	
	int exit_value;	//Valore di uscita del sottoprogramma, utilizzabile come flag di errore
}SUBPROGRAM_DATA;

typedef int (*RunFunction)(SUBPROGRAM_DATA *);
typedef int (*GetAbsFunction)(SUBPROGRAM_DATA *,V9 *,int *);

void Subprogram_Clear(SUBPROGRAM_DATA *subp);

//Ritorna 99 se ultimo comando (M99), 0 altrimenti
int Subprogram_GetLine(SUBPROGRAM_DATA *subp);
int Subprogram_LoadTime(SUBPROGRAM_DATA *subp);
bool Subprogram_LoadTimeOptional(SUBPROGRAM_DATA *subp);
int Subprogram_Load(SUBPROGRAM_DATA *subp, int prog);
bool Subprogram_EvaluateCondition(SUBPROGRAM_DATA *subp);
int Subprogram_Common(SUBPROGRAM_DATA *subp);
void Subprogram_Fault(SUBPROGRAM_DATA *subp);
int Subprogram_AttesaSequenza(SUBPROGRAM_DATA *subp);	
int Subprogram_AttivaSequenza(SUBPROGRAM_DATA *subp);
bool Subprogram_CheckRunningNonBlocking(SUBPROGRAM_DATA *subp);
bool Subprogram_CheckRunning(SUBPROGRAM_DATA *subp);
void Subprogram_Fine(SUBPROGRAM_DATA *subp);
void Subprogram_ExecAlarmSection(SUBPROGRAM_DATA *subp);
int Subprogram_Start(int funct,SUBPROGRAM_DATA *subp,int (*Run_Function)(SUBPROGRAM_DATA *),int flag_emergenza,int flag_pausa,SUBP_AUX_DATA *data,bool bloccante);
int	Subprogram_StartAlarm(int funct,SUBPROGRAM_DATA *subp,int (*Run_Function)(SUBPROGRAM_DATA *),SUBP_AUX_DATA *data);
int	Subprogram_StartProgram(int id_subprogram,SUBPROGRAM_DATA *subp_caller,bool bloccante);
int	Subprogram_StartFromString(SUBPROGRAM_DATA *subp,int (*Run_Function)(SUBPROGRAM_DATA *),const char *program,int flag_emergenza,int *line_index_ptr,bool bloccante);
int	Subprogram_Avanza(SUBPROGRAM_DATA *subp);
void Subprogram_Stop(SUBPROGRAM_DATA *subp);
SUBPROGRAM_DATA* Subprogram_GetData(int sottoprogramma);
int	Subprogram_Arresto(SUBPROGRAM_DATA *subp);
int Subprogram_SkipLogicBlock(SUBPROGRAM_DATA *subp,bool skip_to_endif);
RunFunction Subprogram_GetRunFunction(int sottoprogramma);
void Subprogram_Restart(SUBPROGRAM_DATA *subp);
bool Subprogram_SeekLine(SUBPROGRAM_DATA *subp,int line_number);
bool Subprogram_SeekCmd(SUBPROGRAM_DATA *subp,float m_value);
//Salta la riga corrente e si posiziona all'inizio della successiva
bool Subprogram_SkipLine();	
void InitializeGlobalSubprograms(void);
float Subprogram_GetFloat(const char **pnt,SUBPROGRAM_DATA *subp,bool skip_label);
 bool Subprogram_EvalExpression(const char **pnt,SUBPROGRAM_DATA *subp,float *result);
int Subprogram_Common_GetAbs(SUBPROGRAM_DATA *subp,V9 *pos,int *move_assi);
bool Subprogram_CheckValid(int prog);
void Subprogram_SendLine(SUBPROGRAM_DATA *subp);
int Subprogram_GetAbs(int funct,V9 *out_pos,int *out_move_assi);
int Subprogram_GetAbsFromString(int id_subprogram,const char *program,V9 *out_pos,int *out_move_assi);
bool Subprogram_GetNextLine(SUBPROGRAM_DATA *subp,bool set_fault);
bool Subprogram_CheckSwRequest(SUBPROGRAM_DATA *subp);
void Subprogram_SetFault(SUBPROGRAM_DATA *subp);
bool Subprogram_External(SUBPROGRAM_DATA *subp,RunFunction callerFunct);
bool Subprogram_External_GetAbs(SUBPROGRAM_DATA *subp,V9 *pos,int *move_assi,GetAbsFunction callerFunc);

void Subprogram_SetConditionCode(SUBPROGRAM_DATA* subp, int value);

#endif
