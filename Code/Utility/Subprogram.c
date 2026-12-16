#include "Subprogram.h"
#include "Reference.h"
#include "Prototype.h"
#include "Extern.h"
#include "RxTx.h"
#include "Flash(H2).h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

//Comandi speciali valutati nel sottoprogramma
#define CMD_IF			-1
#define CMD_IFNOT		-2
#define CMD_TST 		-3
#define CMD_PTST		-4
#define CMD_CMP 		-5
#define CMD_RNG 		-6
#define CMD_STS 		-7
#define CMD_JMP 		-8
#define CMD_ELSE		-9
#define CMD_ELSEIF		-10
#define CMD_ELSEIFNOT	-11
#define CMD_ENDIF		-12
#define CMD_GETP		-13
#define CMD_EXIT		-14
#define CMD_AST			-15
#define CMD_SKIP		-16	//Generico comando da saltare
#define CMD_SETP		-17
#define CMD_CLR			-18

//Condizioni su condition_code
#define COND_M1		1	//Retrofit
#define COND_M2		2
#define COND_M540	3
#define COND_M800	800
						//Condizioni da preferire
#define COND_EQ 	4	//Uguale (zero)
#define COND_NE 	5	//Diverso (non zero)
#define COND_GT 	6	//Maggiore
#define COND_GE 	7	//Maggiore o uguale 
#define COND_LT 	8	//Minore 
#define COND_LE 	9	//Minore o uguale 
#define COND_PASS	10	//condizione che risulta in test sempre vero



void Subprogram_Alarm(SUBPROGRAM_DATA* subp);
bool GetIntPair(const char* pnt, int ilabel, int* val1, int* val2);
bool GetFloatPair(const char* pnt, int ilabel, float* val1, float* val2);
int Subprogram_LoadFromString(SUBPROGRAM_DATA* subp, const char* program);
void Subprogram_Init(SUBPROGRAM_DATA* subp);
bool Subprogram_GetAuxData(const char** pnt, SUBP_AUX_DATA* data, float* out_val);

segment("pm_sdram") void InitializeGlobalSubprograms(void) {
	//Richiamato solo all'avvio!	
	memset(&HomeProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&MagProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&CuProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&CaProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&ClProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&DiaCuProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&DiaCuProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&DiaCuProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(M200ProgData, 0, sizeof(SUBPROGRAM_DATA) * NUM_PROG_M200);
	memset(&LamaProgData, 0, sizeof(SUBPROGRAM_DATA));
	memset(&IdleProgData1, 0, sizeof(SUBPROGRAM_DATA));
	memset(&IdleProgData2, 0, sizeof(SUBPROGRAM_DATA));
}


segment("pm_sdram") void Subprogram_Init(SUBPROGRAM_DATA* subp) {
	Subprogram_Clear(subp);

	subp->exit_value = 0;
	subp->logic_stack = 0;
	subp->logic_level = 0;
	subp->phase = 0;
	subp->sequenza_attiva = false;
	subp->esecuzione_attiva = false;
	subp->alarm_mode = false;
	subp->line = 0;
	subp->flag &= SUBPRG_FLAG_MASK;
	subp->alarms_stk = 0;
	subp->data = NULL;
	subp->condition_code = 0;
	subp->var1 = 0;
	memset(&subp->saved_position, 0, sizeof(V9));

}

segment("pm_sdram") void Subprogram_Stop(SUBPROGRAM_DATA* subp) {
	subp->sequenza_attiva = false;
	subp->esecuzione_attiva = false;
}

segment("pm_sdram") void Arresto_Sottoprogrammi_NonBloccanti(void) {
	Subprogram_Arresto(&MagProgData);
	Subprogram_Arresto(&M200ProgData[0]);
	Subprogram_Arresto(&M200ProgData[1]);
	Subprogram_Arresto(&M200ProgData[2]);
	Subprogram_Arresto(&M200ProgData[3]);
	Subprogram_Arresto(&M200ProgData[4]);
	Subprogram_Arresto(&M200ProgData[5]);
	Subprogram_Arresto(&M200ProgData[6]);
	Subprogram_Arresto(&M200ProgData[7]);
	Subprogram_Arresto(&M200ProgData[8]);
	Subprogram_Arresto(&M200ProgData[9]);
}

segment("pm_sdram") int	Subprogram_StartProgram(int id_subprogram, SUBPROGRAM_DATA* subp_caller, bool bloccante) {
	SUBPROGRAM_DATA* subp_data = Subprogram_GetData(id_subprogram);
	int (*funct)(SUBPROGRAM_DATA*) = Subprogram_GetRunFunction(id_subprogram);
	if (!subp_data || !funct) {
		SetFaultFormat(msg_errore_sottoprogramma_format, 16, "StartProg. #%d", id_subprogram);
		return Fault;
	}

	int flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_pressione | chk_user;
	int flag_pausa = 0;
	SUBP_AUX_DATA* data = NULL;

	if (subp_caller) {
		flag_emergenza = subp_caller->flag_emergenza;
		flag_pausa = subp_caller->flag_pausa;
		data = subp_caller->data;
	}

	return Subprogram_Start(id_subprogram,
		subp_data,
		funct,
		flag_emergenza,
		flag_pausa,
		data,
		bloccante);
}

segment("pm_sdram") void Subprogram_GetAlarmMask(SUBPROGRAM_DATA* subp) {
	SUBPROGRAM_DATA local_subp = *subp;
	bool stop = 0;
	do {
		switch (local_subp.phase) {
		case 0:
			stop = (Subprogram_GetLine(&local_subp) != 0);
			break;
		case 420:
			Subprogram_Common(&local_subp);
			break;
		default:
			stop = true;
		}
	} while (!stop);

	subp->flag_emergenza = local_subp.flag_emergenza;
	subp->flag_pausa = local_subp.flag_pausa;
}

segment("pm_sdram") bool Subprogram_CheckSwRequest(SUBPROGRAM_DATA* subp) {

	//Se c'è una richiesta pendente e la devo gestire
	if (sw_request && ((subp->flag_emergenza | subp->flag_pausa) & chk_sw_request)) {
		switch (sw_request) {

		case srq_cmd_idle_status:
			if (status & stato_gohome) break;
			//Altrimenti ferma esecuzione
		case srq_cmd_null_status:
		case srq_cmd_jog:
		case srq_cmd_start:
		case srq_cmd_start_procedure:
		case srq_cmd_stop:
		case srq_cmd_stop_as_is:
		case srq_cmd_gohome:
		case srq_cmd_check_tool:
		case srq_cmd_preset_tool:
		case srq_cmd_load_iso:
			//Esegue le sezione di allarme (per settare eventuali reset IO)
			Subprogram_Fine(subp);
			Subprogram_ExecAlarmSection(subp);
			//Passa la gestione al programma chiamante
			return true;

		case srq_cmd_pause:
		case srq_cmd_continue:
			sw_result = 1;
			sw_request = srq_null;
			break;
		}
	}
	return false;
}

segment("pm_sdram") int	Subprogram_StartAlarm(int funct, SUBPROGRAM_DATA* subp, int (*Run_Function)(SUBPROGRAM_DATA*), SUBP_AUX_DATA* data) {
	int ret = 0;
	//Carica il sottoprogramma
	if (Subprogram_Load(subp, funct)) return Fault;

	subp->function_ptr = Run_Function;
	subp->data = data;
	subp->save_flag_emergenza = subp->flag_emergenza = 0;
	subp->save_flag_pausa = subp->flag_pausa = 0;
	subp->alarm_mode = false;
	subp->condition_code = 0;
	subp->line = 0;
	subp->old_line = -1;

	Subprogram_ExecAlarmSection(subp);
	return Fault;
}

segment("pm_sdram") int	Subprogram_Start(int funct, SUBPROGRAM_DATA* subp, int (*Run_Function)(SUBPROGRAM_DATA*), int flag_emergenza, int flag_pausa, SUBP_AUX_DATA* data, bool bloccante) {
	int ret = 0;

	//Attende eventuale sottoprogramma in corso
	if (Subprogram_AttesaSequenza(subp)) return Fault;

	//Carica il sottoprogramma
	if (Subprogram_Load(subp, funct)) return Fault;

	subp->function_ptr = Run_Function;
	subp->data = data;
	subp->save_flag_emergenza = subp->flag_emergenza = flag_emergenza;
	subp->save_flag_pausa = subp->flag_pausa = flag_pausa;
	subp->alarm_mode = false;
	subp->condition_code = 0;
	subp->line = 0;
	subp->old_line = -1;

	//Pre-scansiona programma alla ricerca di comandi x disabilitare allarmi=>partire già con i flag settati!
	Subprogram_GetAlarmMask(subp);

	//Se non bloccante attiva la sequenza: per il momento non richiamabile come asincrono
	if (!bloccante)
		return Subprogram_AttivaSequenza(subp);

	//Attiva esecuzione normale
	subp->esecuzione_attiva = true;

	do {
		if (Check_Allarmi(subp->flag_emergenza, subp->flag_pausa)) {
			Subprogram_Fault(subp);
			Subprogram_Alarm(subp);
			return Fault;
		}

		subp->alarms_stk |= Alarms;

		if (subp->invia_variazione_riga && subp->old_line != subp->line) {
			Subprogram_SendLine(subp);
			subp->old_line = subp->line;
		}

		//Se c'è una richiesta pendente e la devo gestire
		if (Subprogram_CheckSwRequest(subp))
			//Passa la gestione al programma chiamante
			goto exit_cycle;

		ret = Run_Function(subp);

	} while (ret != 99);

	//Uscita normale da sottoprogramma
	if (subp->flag & SUBPRG_FLAG_MESSAGE)
		//Il sottoprogramma ha visualizzato un messaggio di testo! Lo resetta con il quadro velocità!
		Menu(VEL_view, 0);

exit_cycle:

	Subprogram_Fine(subp);

	if (subp->invia_variazione_riga && subp->old_line != subp->line) {
		Subprogram_SendLine(subp);
		subp->old_line = subp->line;
	}

	return Fault;
}

segment("pm_sdram") void Subprogram_SendLine(SUBPROGRAM_DATA* subp) {
	if (ipa & ipa_send_subp) {
		//Invio segnalazione esecuzione riga sottoprogramma	
		int i = snprintf(usb_buf, SIZEOF_USB_BUF, "\\esp=%d,%d\r\n", subp->id, subp->line);
		Write_stringa(usb_buf, i);
	}
}


//Esegue un sottoprogramma da stringa!
segment("pm_sdram") int	Subprogram_StartFromString(SUBPROGRAM_DATA* subp, int (*Run_Function)(SUBPROGRAM_DATA*), const char* program, int flag_emergenza, int* line_index_ptr, bool bloccante) {
	int ret = 0;
	int first_line = 0;

	if (line_index_ptr) first_line = *line_index_ptr;

	//Carica il sottoprogramma
	if (Subprogram_LoadFromString(subp, program)) return Fault;

	subp->function_ptr = Run_Function;
	subp->save_flag_emergenza = subp->flag_emergenza = flag_emergenza;
	subp->alarm_mode = false;
	subp->condition_code = 0;
	subp->line = 0;
	subp->old_line = -1;

	//Pre-scansiona programma alla ricerca di comandi x disabilitare allarmi=>partire già con i flag settati!
	Subprogram_GetAlarmMask(subp);

	//Se non bloccante attiva la sequenza: per il momento non richiamabile come asincrono
	if (!bloccante)
		return Subprogram_AttivaSequenza(subp);

	//Attiva esecuzione normale
	subp->esecuzione_attiva = true;

	do {
		if (Check_Allarmi(subp->flag_emergenza, subp->flag_pausa)) {
			Subprogram_Fault(subp);
			Subprogram_Alarm(subp);
			return Fault;
		}

		subp->alarms_stk |= Alarms;

		//Se c'è una richiesta pendente e la devo gestire
		if (Subprogram_CheckSwRequest(subp))
			//Passa la gestione al programma chiamante
			goto exit_cycle;

		if (subp->old_line != subp->line) {
			subp->old_line = subp->line;

			//Se è stato passato un puntatore alla riga corrente da aggiornare, lo aggiorna
			if (line_index_ptr)
				*line_index_ptr = first_line + subp->line;

			if (subp->invia_variazione_riga)
				Subprogram_SendLine(subp);
		}


		ret = Run_Function(subp);

	} while (ret != 99);


	//Uscita normale da sottoprogramma
	if (subp->flag & SUBPRG_FLAG_MESSAGE)
		//Il sottoprogramma ha visualizzato un messaggio di testo! Lo resetta con il quadro velocità!
		Menu(VEL_view, 0);

exit_cycle:

	if (subp->invia_variazione_riga && subp->old_line != subp->line) {
		Subprogram_SendLine(subp);
		subp->old_line = subp->line;
	}

	Subprogram_Fine(subp);
	return Fault;
}

//Avanza nell'esecuzione di un sottoprogramma non bloccante
segment("pm_sdram") int	Subprogram_Avanza(SUBPROGRAM_DATA* subp) {
	static bool esecuzione = false;
	if (esecuzione) return Fault;
	esecuzione = true;

	if (!subp->sequenza_attiva) {
		esecuzione = false;
		return Fault;
	}

	if (Check_Allarmi(subp->flag_emergenza | skip_polling, subp->flag_pausa)) {
		Subprogram_Fault(subp);
		Subprogram_Alarm(subp);
		esecuzione = false;
		return Fault;
	}

	subp->function_ptr(subp);

	if (subp->invia_variazione_riga && subp->old_line != subp->line) {
		Subprogram_SendLine(subp);
		subp->old_line = subp->line;
	}

	esecuzione = false;
	return Fault;
}

//Arresto esecuzione di un sottoprogramma non bloccante
segment("pm_sdram") int	Subprogram_Arresto(SUBPROGRAM_DATA* subp) {
	static bool esecuzione = false;
	if (esecuzione) return Fault;
	esecuzione = true;

	if (!subp->sequenza_attiva) {
		esecuzione = false;
		return Fault;
	}

	//Ferma eventuali movimenti non bloccanti
	StopMovimento();
	Subprogram_Stop(subp);
	Subprogram_Alarm(subp);

	esecuzione = false;
	return Fault;
}

segment("pm_sdram") void Subprogram_Fine(SUBPROGRAM_DATA* subp) {
	subp->sequenza_attiva = false;
	subp->esecuzione_attiva = false;
	subp->line = 0;

	if (subp->flag & SUBPRG_FLAG_LOAD_STATUS_AUTO) {
		//Revoca automaticamente stato di attesa carico
		status &= ~stato_load;
		subp->flag &= ~SUBPRG_FLAG_LOAD_STATUS_AUTO;
	}
}

segment("pm_sdram") RunFunction Subprogram_GetRunFunction(int sottoprogramma) {
	switch (sottoprogramma) {

	case M_HOMING:
	case M_HOMING_ASSE_B:
		return &Seq_Homing;

	case M_APRE_MAGUT:
	case M_CHIUDE_MAGUT:
		return &Seq_Muovi_Mag;

	case M_DEPOSITO_UT:
	case M_PRELIEVO_UT:
	case M_CAMBIO_UT:
	case M_PRESET_UT:
		return &Seq_Cambio_Utensile;

	case M_AVVIO_ANELLO:
	case M_SCARICO_ANELLO:
	case M_DEPOSITO_ANELLO:
	case M_PRELIEVO_ANELLO:
	case M_CARICO_ANELLO:
		return &Seq_Cambio_Anelli;

	case M_AVVIO_LASTRA:
	case M_CARICA_LASTRA_Y:
	case M_CARICA_LASTRA_RULLI:
		return &Seq_Carica_Lastra;

	case M_DIA_CAMBIO_UT:
		return &Seq_Dia_CU;

	case M_ARRESTO_LAMA:
	case M_AVVIO_LAMA:
		return &Seq_Lama;

	case M_ISO_M200:
	case M_ISO_M201:
	case M_ISO_M202:
	case M_ISO_M203:
	case M_ISO_M204:
	case M_ISO_M205:
	case M_ISO_M206:
	case M_ISO_M207:
	case M_ISO_M208:
	case M_ISO_M209:
	case M_IDLE_1:
	case M_IDLE_2:
		return &Seq_M200;

	case M_FINE_JOG:
	case M_POS_ASSI_JOG:
		return &Seq_Jog;
	}
	SetFaultFormat(msg_errore_sottoprogramma_format, 16, "GetRun.. #%d", sottoprogramma);
	return NULL;
}


//Funzione di default per i l'analisi dei movimenti
segment("pm_sdram") int Subprogram_Default_GetAbs(SUBPROGRAM_DATA* subp, V9* pos, int* move_assi) {
	int i;

	switch (subp->phase) {
	case 0:
		return Subprogram_GetLine(subp);

	default:
		Subprogram_Common_GetAbs(subp, pos, move_assi);
		subp->phase = 0;
		break;
	}
	return 0;
}



segment("pm_sdram") GetAbsFunction Subprogram_GetAbsFunction(int sottoprogramma) {
	switch (sottoprogramma) {
	case M_ARRESTO_LAMA:
	case M_AVVIO_LAMA:
		return &Seq_Lama_GetAbs;
		
	case M_ISO_M200:
	case M_ISO_M201:
	case M_ISO_M202:
	case M_ISO_M203:
	case M_ISO_M204:
	case M_ISO_M205:
	case M_ISO_M206:
	case M_ISO_M207:
	case M_ISO_M208:
	case M_ISO_M209:
	case M_IDLE_1:
	case M_IDLE_2:
		return &Seq_M200_GetAbs;

	}
	return &Subprogram_Default_GetAbs;
}

segment("pm_sdram") SUBPROGRAM_DATA* Subprogram_GetData(int sottoprogramma) {

	switch (sottoprogramma) {

	case M_HOMING:
		return &HomeProgData;

	case M_APRE_MAGUT:
	case M_CHIUDE_MAGUT:
		return &MagProgData;

	case M_DEPOSITO_UT:
	case M_PRELIEVO_UT:
	case M_CAMBIO_UT:
	case M_PRESET_UT:
		return &CuProgData;

	case M_AVVIO_ANELLO:
	case M_SCARICO_ANELLO:
	case M_DEPOSITO_ANELLO:
	case M_PRELIEVO_ANELLO:
	case M_CARICO_ANELLO:
		return &CaProgData;

	case M_AVVIO_LASTRA:
	case M_CARICA_LASTRA_Y:
	case M_CARICA_LASTRA_RULLI:
		return &ClProgData;

	case M_DIA_CAMBIO_UT:
		return &DiaCuProgData;

	case M_ARRESTO_LAMA:
	case M_AVVIO_LAMA:
		return &LamaProgData;

	case M_ISO_M200:
	case M_ISO_M201:
	case M_ISO_M202:
	case M_ISO_M203:
	case M_ISO_M204:
	case M_ISO_M205:
	case M_ISO_M206:
	case M_ISO_M207:
	case M_ISO_M208:
	case M_ISO_M209: {
		int i = sottoprogramma - M_ISO_M200;
		return &M200ProgData[i];
	}

	case M_FINE_JOG:
		break;


	case M_IDLE_1:
		return &IdleProgData1;

	case M_IDLE_2:
		return &IdleProgData2;

	}
	SetFaultFormat(msg_errore_sottoprogramma_format, 16, "GetData #%d", sottoprogramma);
	return &HomeProgData;
}

//Ritorna true se il programma è in esecuzione ed è non bloccante
segment("pm_sdram") bool Subprogram_CheckRunningNonBlocking(SUBPROGRAM_DATA* subp) {
	return subp->sequenza_attiva;
}

//Ritorna true se il programma è in esecuzione in modalità bloccante o non bloccante
segment("pm_sdram") bool Subprogram_CheckRunning(SUBPROGRAM_DATA* subp) {
	return subp->sequenza_attiva || subp->esecuzione_attiva;
}

segment("pm_sdram") int Subprogram_AttesaSequenza(SUBPROGRAM_DATA* subp) {
	//Se la sequenza non è attiva ritorna subito, ritornava Fault, rimosso in data 09/06/2022, vedi Agenda
	if (!subp->sequenza_attiva) return 0;

	//Altrimenti attende la conclusione della sequenza
	while (subp->sequenza_attiva) {

		//controllo minimale degli allarmi
		if (Check_Allarmi(chk_emergenza |
			chk_user,
			0)) return Fault;


		if (subp->invia_variazione_riga && subp->old_line != subp->line) {
			Subprogram_SendLine(subp);
			subp->old_line = subp->line;
		}
	}

	if (subp->invia_variazione_riga && subp->old_line != subp->line) {
		Subprogram_SendLine(subp);
		subp->old_line = subp->line;
	}

	//Uscita normale da sottoprogramma
	if (subp->flag & SUBPRG_FLAG_MESSAGE)
		//Il sottoprogramma ha visualizzato un messaggio di testo! Lo resetta con il quadro velocità!
		Menu(VEL_view, 0);

	//Ritornava Fault, rimosso in data 09/06/2022, vedi Agenda
	return 0;
}


segment("pm_sdram") int Subprogram_AttivaSequenza(SUBPROGRAM_DATA* subp) {
	if (subp->sequenza_attiva || subp->esecuzione_attiva) {
		SetFaultFormat(msg_errore_sottoprogramma_format, 16, "AttivaSeq %d %d", subp->sequenza_attiva, subp->esecuzione_attiva);
		return Fault;
	}

	//Attiva la sequenza non bloccante
	subp->sequenza_attiva = true;
	subp->esecuzione_attiva = true;
	subp->alarm_mode = false;
	subp->line = 0;
	subp->old_line = -1;
	return 0;
}


segment("pm_sdram") int Subprogram_SkipLogicBlock(SUBPROGRAM_DATA* subp, bool skip_to_endif) {
	//Condizioni di ingresso: puntatore alla prima riga successiva all'istruzione logica
	//Salta tutte le istruzioni che seguono fino all'istruzione logica seguente di pari livello, o all'ENDIF
	SUBPROGRAM_DATA loc_subp = *subp;
	int logic_level = 1;

	const char* prg_pnt = loc_subp.pnt;

	while (Subprogram_GetNextLine(&loc_subp, true)) {
		switch ((int)loc_subp.M_value) {
		case CMD_IF:
		case CMD_IFNOT:
			//IF interni al blocco logico da saltare
			logic_level++;
			break;
		case CMD_ELSE:
		case CMD_ELSEIF:
		case CMD_ELSEIFNOT:
			if (logic_level == 1 && !skip_to_endif)
				//Ricerca conclusa sull'istruzione logica successiva del blocco
				logic_level = 0;
			break;
		case CMD_ENDIF:
			logic_level--;
			break;
		}

		if (logic_level == 0)
			//Ricerca conclusa
			break;

		prg_pnt = loc_subp.pnt;
	}
END_SKIP:
	if (logic_level != 0) return false;

	//Ricerca conclusa, riassegna il puntatore all'inizio della riga corrente quindi reimposta la struttura del sottoprogramma
	loc_subp.pnt = prg_pnt;
	//Arretra l'indice riga di 1 (la riga verrà rielaborata!)
	loc_subp.line--;
	loc_subp.old_line = loc_subp.line;
	//Ripristina il valore originale che potrebbe essere stato modificato dall'elaborazione delle righe!
	loc_subp.invia_variazione_riga = subp->invia_variazione_riga;

	subp->pnt = loc_subp.pnt;
	subp->start_pnt = loc_subp.start_pnt;
	subp->line_pnt = loc_subp.line_pnt;
	subp->phase = loc_subp.phase;
	subp->line = loc_subp.line;
	subp->old_line = loc_subp.old_line;
	subp->function = loc_subp.function;
	subp->logic_level = loc_subp.logic_level;
	subp->logic_stack = loc_subp.logic_stack;

	//Non copia tutto altrimenti copia pure i valori modificati da GetNextLine, come la lettura dei registri, ecc
	//*subp = loc_subp;
	return true;
}


typedef enum {
	TYPE_NULL,
	TYPE_INT,
	TYPE_FLOAT
} DataType;

segment("pm_sdram") void* GetParameterPointer(const char* name, DataType* out_type) {
	if (StrEqualNoCase(name, "acs")) {
		*out_type = TYPE_INT;
		return &acs;
	}

	if (StrEqualNoCase(name, "dcu.psc")) {
		*out_type = TYPE_FLOAT;
		return &psc;
	}

	if (StrEqualNoCase(name, "dcu.od1")) {
		*out_type = TYPE_FLOAT;
		return &od1;
	}

	if (StrEqualNoCase(name, "csl")) {
		*out_type = TYPE_INT;
		return &csl;
	}
	*out_type = TYPE_NULL;
	return NULL;
}

segment("pm_sdram") int CastToInt(void* pointer, DataType type) {
	if (pointer == NULL) return 0;
	switch (type) {
	case TYPE_INT:
		return *(int*)pointer;
	case TYPE_FLOAT:
		return (int)*(float*)pointer;
	}

	return 0;

}

segment("pm_sdram") float CastToFloat(void* pointer, DataType type) {
	if (pointer == NULL) return 0;
	switch (type) {
	case TYPE_INT:
		return (float)*(int*)pointer;
	case TYPE_FLOAT:
		return *(float*)pointer;
	}

	return 0;

}



segment("pm_sdram") bool GetParameter(const char* name, float* out_float_value, int* out_int_value) {
	DataType type = TYPE_NULL;
	void* ptr = GetParameterPointer(name, &type);

	if (ptr == NULL) return false;

	if (out_float_value) *out_float_value = CastToFloat(ptr, type);
	if (out_int_value) *out_int_value = CastToInt(ptr, type);
	return true;
}


segment("pm_sdram") bool SetParameter(const char* name, float value) {

	DataType type = TYPE_NULL;
	void* pointer = GetParameterPointer(name, &type);

	if (pointer == NULL) return false;

	switch (type) {
	case TYPE_INT:
		*(int*)pointer = (int)value;
		return true;
	case TYPE_FLOAT:
		*(float*)pointer = value;
		return true;
	}
	return false;
}

segment("pm_sdram") float* GetRegister(SUBPROGRAM_DATA* subp, float R) {

	SUBPROGRAM_DATA* target_prog = subp;

	if (M_FIRST_SUBPROGRAM <= R && R < M_LAST_SUBPROGRAM + 1) {
		int S = (int)R;
		R = (int)((R - S) * 10 + 0.5f);

		//Eventualmente reindirizzato su altro sottoprogramma
		if (S<M_FIRST_SUBPROGRAM || S>M_LAST_SUBPROGRAM) {
			//Errore
			WriteHostMessage("\\war=Subprogram index=%d out of range: subprogram %d, line %d\r", S, subp->id, subp->line);
			Subprogram_SetFault(subp);
			return NULL;
		}
		target_prog = Subprogram_GetData(S);
	}

	//Test registro
	if (R < 0 || R >= NUM_SUBPROGRAM_REG) {
		//Errore
		WriteHostMessage("\\war=Register index=%d out of range: subprogram %d, line %d\r", R, subp->id, subp->line);
		Subprogram_SetFault(subp);
		return NULL;
	}

	return &(target_prog->registers[(int)R]);
}



segment("pm_sdram") void Subprogram_SetFault(SUBPROGRAM_DATA* subp) {
	SetFaultFormat(msg_errore_sottoprogramma_format, 16, "#%d L%d", subp->id, subp->line);
}


segment("pm_sdram") int StopSuTrigger(POS_ASSI_DATA* data) {
	if (data && data->aux_param) {
		SUBPROGRAM_DATA* subp = (SUBPROGRAM_DATA*)(data->aux_param);
		return Read_IO(subp->R_value);
	}

	return 0;
}

/*
Comandi comuni sottoprogrammi:

------------------------MEMORIA-------------------------------------
M300:	Salva Parametri
M301:	Cancella parametri
------------------------CONTATORI-----------------------------------
M400:	Azzera contatore indicizzato con C (C compreso tra 0 e 9)
M401:	Incrementa il contatore indicizzato da C + test opzionale con T che specifica il valore max, oltre il quale viene settato condition_code
M402:	Incrementa contatore cicli macchina

------------------------POSIZIONE ASSI------------------------------
M410:	Salva posizione assi (tutti o indicati)
M411:	Movimento rapido assi a posizione salvata
M412:	Movimento rapido assi a posizione indicata. Utilizzabile per passare a gestione comune dai vari sottoprogrammi (M701)
M412.1:	Movimento rapido assi fino a trigger reference input indicato da R
M412.2:	Movimento relativo assi fino a trigger reference input indicato da R
M412.3:	Movimento rapido assi analogo a 412 non bloccante ma eseguito su main interrupt (a differenza di M726 che gira su aux)
M413:	movimento alla posizione safe position
M413.1:	Abilita/Disabilita controllo safe position
M413.2:	Verifica posizione safe position
M413.3: Attesa movimento assi non bloccante M412.3
-----------------------------ALLARMI--------------------------------
M420:	Disabilita allarmi SIFUPACER
M421:	Abilita allarmi SIFUPACER
M422 	Abilita/Disabilita controllo encoder per gli assi specificati
M423	Abilita/Disabilita controllo azionamenti per gli assi specificati
-----------------------------HOMING--------------------------------
M440:	Homing su sensore: induttivo + zero encoder se specificato
M440.1:	Homing su solo sensore induttivo
M441:	Homing su zero encoder
M441.1:	Homing su zero encoder successivo senza azzerare posizione asse
M442:	Assi di rotazione in posizione 0
M444:	Azzera encoder calibro lineare
M445:	Azzera posizione asse
M446:	Esegue movimento HomeOffset per assi indicati o tutti gli assi
-----------------------------CICLO--------------------------------
M450:	Attesa/Check apertura porta
M451:	Attesa/Check chiusura porta
M452:	Reset ciclo TRS
M453:	Richiesta restart da PreRUN
M454:	Cancella FIFO ISO
-----------------------------ACCESSORI----------------------------
M460:	Accensione/Spegnimento motore V, W, U
M460.1:	Accensione/Spegnimento mandrino analogico
------------------------REFERENCE e SW_REGISTER----------------------
M500: 	Esecuzione reference, esegue il reference di output indicizzato da R
M501:	Esecuzione reference NEGATO, esegue il NEGATO del reference di output indicizzato da R
M502:	Lettura reference intero su registro
M503:	Esecuzione reference TOGGLE, esegue il TOGGLE del reference di output indicizzato da R
M540:	Set sw_register
M541:	Attesa condizione su sw_register con timeout opzionale
M550:	Attesa attivazione input reference,attende con timeout opzionale l'attivazione del reference input indicizzato da R
M551:	Attende con timeout opzionale la disattivazione del reference input indicizzato da R
M552:	Attende con timeout opzionale l'attivazione del reference output indicizzato da R
M553:	Attende con timeout opzionale la disattivazione del referenc output indicizzato da R
M554:	Test attivazione reference, se fallisce incrementa contatore indicizzato da C, se inferiore a T effettua goto alla riga indicizzata da G, altrimenti genera
		condition code 1 testabile con IF M3 (test se condition_code!=0)
M560:	Attende il tempo indicato dall'ultima condizione di allarme sicurezza

------------------------MESSAGGI------------------------------------
M600:	Visualizzazione messaggio di testo permanente
M601: 	Imposta errore generico con visualizzazione messaggio di testo permanente

------------------------ESECUZIONE PROGRAMMA------------------------
M796:	Attende	condizione su flag sottoprogramma
M797:	Attende la conclusione del sottoprogramma indicato da D
M798:	Esegue il sottoprogramma indicato da D senza attenderne la conclusione
M799:	Esegue il sottoprogramma indicato da D

------------------------CARICAMENTO E MODIFICA REGISTRI-------------
Questi comandi caricano e modificano valori all'interno dei registri R0 - R9 del sottoprogramma

#GETP: Carica sul registro specificato il valore del parametro indicizzato da stringa

------------------------TEST e CONFRONTO----------------------------
Questi comandi settano valori sul registro condition_code, testabile con un successivo #IF...

#PTST:	Test di un parametro
		#PTST "nome_parametro" [B|F<mask>;<value>]: carica in condition_code:
			-il valore del bit di indice B se specificato (0/1)
			-il risultato (parametro & mask == value) se F<mask>;<value>
			-il valore del parametro se non diversamente specificato

#TST:	Test di una variabile
		#TST P<val>: carica il valore del parametro personalizzato Par[<val>] nel registro condition_code
		#TST [X|Y|Z...|U]: carica il valore corrente assoluto dell'asse selezionato nel registro condition_code

#CMP:	Confronto di una variabile
		#CMP [X|Y|Z...|U]<val>: condition_code = PosAsse[asse]-<val>; confronta la posizione asse indicata con il dato specificato, caricando in condition_code la differenza

#RNG:	Verifica range multivariabile
		#RNG X<min>;<max> Y<min>;<max>... U<min>;<max>: verifica se la posizione degli assi indicati appartiene al range specificato. Ritorna in condition_code
		l'AND logico delle condizioni. Se viene indicato il flag O, calcola invece l'OR logico delle condizioni

#STS:	Verifica dello stato macchina
		#STS S<mask>;<value> A<mask>;<value>: con S specificato, verifica lo stato macchina confrontando (Status & S_mask) == S_value, con A specificato verifica invece
		il registro degli allarmi e valuta (Alarms & A_mask) == A_value. Se entrambi i test sono indicati valuta normalmente la condizione AND tra i risultati, se il
		flag O è specificato effettua invece l'OR logico dei risultati


#AST	Verifica dello stato asse, controlla lo stato azionamenti ed encoder degli assi elencati e setta condition code

#JMP: 	testa contition_code con i testi tipici del comandi IF (EQ, NE, ecc) quindi effettua jump alla riga specificata con L (indice da 1) o relativa alla riga corrente
		con offset R. Es. #JMP NE R-2 ==> salta a due righe prima se condition_code!=0


#EXIT:	testa contition_code con i testi tipici del comandi IF (EQ, NE, ecc) quindi effettua uscita anticipata da sottoprogramma se condizioni verificate

#CLR:	Clear di condizioni: A<value> effettua il clear del flag indicato in value

*/



segment("pm_sdram") int Subprogram_Common(SUBPROGRAM_DATA* subp) {
	int i;
	POS_ASSI_DATA data;

	switch (subp->phase) {

	case CMD_SKIP:
		//Generico comando da saltare
		subp->phase = 0;
		return 1;

	case CMD_IF:
		//Deve valutare la condizione di IF: nota bene che se arriva qui deve eseguire l'istruzione e valutare il blocco che segue
		subp->logic_level++;
		if (Subprogram_EvaluateCondition(subp) == true)
			//Se condition_code è stato valutato positivamente ==> deve eseguire il blocco logico dell'IF
			SET_BIT(subp->logic_stack, subp->logic_level - 1);
		else {
			//Altrimenti salta il blocco logico dell'IF e passa all'inizio della riga del blocco successivo (ELSE... o ENDIF)
			//La funzioone mi sposta il puntatore all'inizio del blocco successivo o all'inizio dell'ENDIF
			if (!Subprogram_SkipLogicBlock(subp, false)) {
				Subprogram_SetFault(subp);
				WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
			}
			CLR_BIT(subp->logic_stack, subp->logic_level - 1);
		}

		subp->logic_test = subp->phase = 0;
		return 1;

	case CMD_IFNOT:
		//Deve valutare la condizione di IFNOT
		subp->logic_level++;
		CLR_BIT(subp->logic_stack, subp->logic_level - 1);

		if (Subprogram_EvaluateCondition(subp) == false)
			//Se condition_code è stato valutato positivamente ==> deve eseguire il blocco logico dell'IFNOT
			SET_BIT(subp->logic_stack, subp->logic_level - 1);
		else if (!Subprogram_SkipLogicBlock(subp, false)) {
			//Altrimenti salta il blocco logico dell'IFNOT e passa all'inizio della riga del blocco successivo (ELSE... o ENDIF)
			//La funzione mi sposta il puntatore all'inizio del blocco successivo o all'inizio dell'ENDIF
			Subprogram_SetFault(subp);
			WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
		}

		subp->logic_test = subp->phase = 0;
		return 1;

	case CMD_ELSE:
		if (CHK_BIT(subp->logic_stack, subp->logic_level - 1)) {
			//Un blocco logico di pari livello è già stato eseguito, salta tutto ciò che segue fino a ENDIF escluso
			if (!Subprogram_SkipLogicBlock(subp, true)) {
				Subprogram_SetFault(subp);
				WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
			}
		}
		else
			//Altrimenti esegue il blocco else!
			SET_BIT(subp->logic_stack, subp->logic_level - 1);

		subp->phase = 0;
		return 1;

	case CMD_ELSEIF:
		if (CHK_BIT(subp->logic_stack, subp->logic_level - 1)) {
			//Un blocco logico di pari livello è già stato eseguito, salta tutto ciò che segue fino a ENDIF escluso
			if (!Subprogram_SkipLogicBlock(subp, true)) {
				Subprogram_SetFault(subp);
				WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
			}
		}
		else if (Subprogram_EvaluateCondition(subp) == true)
			//Se condition_code è stato valutato positivamente ==> deve eseguire il blocco logico dell'ELSEIF
			SET_BIT(subp->logic_stack, subp->logic_level - 1);
		else if (!Subprogram_SkipLogicBlock(subp, false)) {
			//Altrimenti salta il blocco logico dell'ELSEIF e passa all'inizio della riga del blocco successivo (ELSE... o ENDIF)
			//La funzioone mi sposta il puntatore all'inizio del blocco successivo o all'inizio dell'ENDIF
			Subprogram_SetFault(subp);
			WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
		}

		subp->phase = 0;
		return 1;

	case CMD_ELSEIFNOT:
		if (CHK_BIT(subp->logic_stack, subp->logic_level - 1)) {
			//Un blocco logico di pari livello è già stato eseguito, salta tutto ciò che segue fino a ENDIF escluso
			if (!Subprogram_SkipLogicBlock(subp, true)) {
				Subprogram_SetFault(subp);
				WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
			}
		}
		else if (Subprogram_EvaluateCondition(subp) == false)
			//Se condition_code è stato valutato positivamente ==> deve eseguire il blocco logico dell'ELSEIFNOT
			SET_BIT(subp->logic_stack, subp->logic_level - 1);
		else if (!Subprogram_SkipLogicBlock(subp, false)) {
			//Altrimenti salta il blocco logico dell'ELSEIFNOT e passa all'inizio della riga del blocco successivo (ELSE... o ENDIF)
			//La funzioone mi sposta il puntatore all'inizio del blocco successivo o all'inizio dell'ENDIF
			Subprogram_SetFault(subp);
			WriteHostMessage("\\war=Notmatching ENDIF from line %d\r", subp->line);
		}

		subp->phase = 0;
		return 1;

	case CMD_ENDIF:
		CLR_BIT(subp->logic_stack, subp->logic_level - 1);
		subp->logic_level--;	//Decrementa il livello della logica solo su ENDIF
		subp->phase = 0;
		return 1;


	case CMD_JMP:
		//Jump ad una riga o offset da riga corrente, immediato o condizionato
		if (Subprogram_EvaluateCondition(subp)) {
			//Verificata la condizione di salto, lo effettua
			int target_line = 0;
			if (subp->function & R_funct)
				//Salto relativo dalla riga corrente
				target_line = subp->line + subp->R_value;
			else if (subp->function & L_funct)
				target_line = subp->L_value;

			if (target_line <= 0 || !Subprogram_SeekLine(subp, target_line)) {
				Subprogram_SetFault(subp);
				WriteHostMessage("\\war=Jump to line index out of range: target %d, line %d\r", target_line, subp->line);
			}
		}
		subp->phase = 0;
		return 1;

	case CMD_EXIT:
		//Uscita anticipata da sottoprogramma, immediato o condizionato
		if (Subprogram_EvaluateCondition(subp)) {
			//Verificata la condizione di uscita, termina l'esecuzione impostando eventuale flag di errore
			subp->phase = 99;
			subp->exit_value = 0;
			if (subp->function & F_funct) subp->exit_value = subp->F_value;
		}
		else
			subp->phase = 0;
		return 1;

	case CMD_TST: {	//-1
		//Effettua il test della variabile indicata per != 0
		int condition_code_loc = 0;
		if (subp->function & P_funct) {
			//Test parametro personalizzato
			if (subp->P_value < 0 || subp->P_value >= NUM_CUSTOM_PAR) {
				//Errore
				Subprogram_SetFault(subp);
				return 1;
			}
			condition_code_loc = custom_par[(int)subp->P_value].value;
		}
		else if (subp->function & R_funct) {

			float* reg = GetRegister(subp, subp->R_value);
			if (reg)
				condition_code_loc = *reg;
		}
		else if (subp->function & XYZABCVW_funct) {
			int axis = 0;
			if ((subp->function & XYZABCVW_funct) == X_funct)
				axis = Ax;
			else if ((subp->function & XYZABCVW_funct) == Y_funct)
				axis = Ay;
			else if ((subp->function & XYZABCVW_funct) == Z_funct)
				axis = Az;
			else if ((subp->function & XYZABCVW_funct) == A_funct)
				axis = Aa;
			else if ((subp->function & XYZABCVW_funct) == B_funct)
				axis = Ab;
			else if ((subp->function & XYZABCVW_funct) == C_funct)
				axis = Ac;
			else if ((subp->function & XYZABCVW_funct) == V_funct)
				axis = Av;
			else if ((subp->function & XYZABCVW_funct) == W_funct)
				axis = Aw;
			else {
				//Errore
				Subprogram_SetFault(subp);
				return 1;
			}
			condition_code_loc = (float)Vx[axis].Cpos * Vx[axis].Fix + ((float)Vx[axis].Ngiri * Vx[axis].Pv);
		}

		Subprogram_SetConditionCode(subp, condition_code_loc);

		subp->phase = 0;
		return 1;
	}


	case CMD_GETP: {
		if (!(subp->function & STR_funct)) {
			//Deve essere presente il nome del parametro
			Subprogram_SetFault(subp);
			return 1;
		}
		if (!(subp->function & R_funct)) {
			//Deve essere presente l'indice del registro nell'intervallo corretto
			Subprogram_SetFault(subp);
			return 1;
		}
		//Ottiene il valore del parametro

		float fvalue = 0;
		int ivalue = 0;
		if (!GetParameter(subp->STR_value, &fvalue, &ivalue)) {
			//Non è riuscito ad ottenere il parametro
			Subprogram_SetFault(subp);
			return 1;
		}
		float* reg = GetRegister(subp, subp->R_value);
		if (reg)
			*reg = fvalue;

		subp->phase = 0;
		return 1;
	}


	case CMD_SETP: {
		if (!(subp->function & STR_funct)) {
			//Deve essere presente il nome del parametro
			Subprogram_SetFault(subp);
			return 1;
		}
		float value = 0;
		if (subp->function & V_funct) {
			//Valore passato inline
			value = subp->V_value;
		}
		else {
			if (!(subp->function & R_funct)) {
				//Deve essere presente l'indice del registro nell'intervallo corretto
				Subprogram_SetFault(subp);
				return 1;
			}
			float* reg = GetRegister(subp, subp->R_value);
			if (reg)
				value = *reg;
		}
		//Imposta il valore del parametro
		if (!SetParameter(subp->STR_value, value)) {
			//Non è riuscito ad settare il parametro
			Subprogram_SetFault(subp);
			return 1;
		}


		subp->phase = 0;
		return 1;
	}


	case CMD_PTST: {
		int condition_code_loc = 0;

		if (!(subp->function & STR_funct)) {
			//Deve essere presente il nome del parametro
			Subprogram_SetFault(subp);
			return 1;
		}
		//Ottiene il valore del parametro
		float fvalue = 0;
		int ivalue = 0;
		if (!GetParameter(subp->STR_value, &fvalue, &ivalue)) {
			//Non è riuscito ad ottenere il parametro
			Subprogram_SetFault(subp);
			return 1;
		}
		if (subp->function & B_funct) {
			//Test del bit di indice B (da 0)
			condition_code_loc = ((ivalue & (1 << ((int)subp->B_value))) != 0);
		}
		else if (subp->function & F_funct) {
			//Test del flag
			int mask, value;
			const char* line_pnt = subp->line_pnt;
			if (!GetIntPair(line_pnt, 'F', &mask, &value)) {
				Subprogram_SetFault(subp);
				return 1;
			}
			condition_code_loc = ((ivalue & mask) == value);
		}
		else {
			//Carica il valore del parametro	
			condition_code_loc = ivalue;
		}

		Subprogram_SetConditionCode(subp, condition_code_loc);


		subp->phase = 0;
		return 1;
	}

	case CMD_CMP: {	//-8
		//Effettua il test della variabile indicata per differenza del valore: condition_code = VarPos-Var
		int axis = 0;
		double value = 0;
		if (subp->function & XYZABCVW_funct) {
			if ((subp->function & XYZABCVW_funct) == X_funct) {
				axis = Ax;
				value = subp->X_value;
			}
			else if ((subp->function & XYZABCVW_funct) == Y_funct) {
				axis = Ay;
				value = subp->Y_value;
			}
			else if ((subp->function & XYZABCVW_funct) == Z_funct) {
				axis = Az;
				value = subp->Z_value;
			}
			else if ((subp->function & XYZABCVW_funct) == A_funct) {
				axis = Aa;
				value = subp->A_value;
			}
			else if ((subp->function & XYZABCVW_funct) == B_funct) {
				axis = Ab;
				value = subp->B_value;
			}
			else if ((subp->function & XYZABCVW_funct) == C_funct) {
				axis = Ac;
				value = subp->C_value;
			}
			else if ((subp->function & XYZABCVW_funct) == V_funct) {
				axis = Av;
				value = subp->V_value;
			}
			else if ((subp->function & XYZABCVW_funct) == W_funct) {
				axis = Aw;
				value = subp->W_value;
			}
			else {
				//Errore
				Subprogram_SetFault(subp);
				return 1;
			}
			Subprogram_SetConditionCode(subp, ((float)Vx[axis].Cpos * Vx[axis].Fix + ((float)Vx[axis].Ngiri * Vx[axis].Pv)) - value);
			subp->phase = 0;
			return 1;
		}
		if (subp->function & P_funct) {
			//Confronto valore parametro personalizzato #CMP P1;2 ==> condition_code = (P1-2)	
			const char* line_pnt = subp->line_pnt;
			float p_value, comp_value;
			if (!GetFloatPair(line_pnt, 'P', &p_value, &comp_value)) {
				Subprogram_SetFault(subp);
				return 1;
			}
			if (p_value < 0 || p_value >= NUM_CUSTOM_PAR) {
				//Errore
				Subprogram_SetFault(subp);
				return 1;
			}
			Subprogram_SetConditionCode(subp, custom_par[(int)p_value].value - comp_value);
			subp->phase = 0;
			return 1;
		}
		if (subp->function & R_funct) {
			//Confronto valore registro #CMP R1;2 ==> condition_code = (R1-2)	
			const char* line_pnt = subp->line_pnt;
			float r_value, comp_value;
			if (!GetFloatPair(line_pnt, 'R', &r_value, &comp_value)) {
				Subprogram_SetFault(subp);
				return 1;
			}

			float* reg = GetRegister(subp, r_value);
			if (reg)
				Subprogram_SetConditionCode(subp, *reg - comp_value);
			subp->phase = 0;
			return 1;
		}
		//else

		//Errore
		Subprogram_SetFault(subp);
		return 1;
	}

	case CMD_RNG: {	//-9
		//Effettua il test delle variabili indicate per appartenenza al range specificato X12;34 Y-23;34 ...
		//Il test è normalmente in AND: X in [X_min,X_max] AND Y in [Y_min,Y_max]... mentre
		//valuta OR se etichetta O specificata
		int axis = 0;
		float value = 0, val_min, val_max;
		const char* line_pnt = subp->line_pnt;
		int condition_code_loc;

		if (subp->function & O_funct)
			condition_code_loc = 0;
		else
			condition_code_loc = 1;


		for (axis = 0; axis < HMA; axis++) {
			if (subp->function & (X_funct << axis)) {
				value = ((float)Vx[axis].Cpos * Vx[axis].Fix + ((float)Vx[axis].Ngiri * Vx[axis].Pv));
				if (!GetFloatPair(line_pnt, axis, &val_min, &val_max)) {
					Subprogram_SetFault(subp);
					return 1;
				}
				if (subp->function & O_funct)
					condition_code_loc |= (val_min <= value && value <= val_max);
				else
					condition_code_loc &= (val_min <= value && value <= val_max);
			}
		}


		Subprogram_SetConditionCode(subp, condition_code_loc);
		subp->phase = 0;
		return 1;
	}

	case CMD_CLR: {	//-18
		//Effettua il clear di varie condizioni
		if (subp->function & A_funct) {
			//Modifica il registro degli allarmi resettando i bit specificati
			Alarms &= ~((int)subp->A_value);
		}
		subp->phase = 0;
		return 1;
	}

	case CMD_STS: {	//-10
		//Effettua il test dello stato macchina: S<mask>;<value> e allarme A<mask>;<value>.
		//Il test è normalmente in AND: (Status & S_mask) == S_value AND (Alarms & A_mask) == A_value, mentre
		//valuta OR se etichetta O specificata

		int value, mask;
		const char* line_pnt = subp->line_pnt;
		int condition_code_loc;

		if (subp->function & O_funct)
			condition_code_loc = 0;
		else
			condition_code_loc = 1;

		if (subp->function & S_funct) {
			if (!GetIntPair(line_pnt, 'S', &mask, &value)) {
				Subprogram_SetFault(subp);
				return 1;
			}
			if (subp->function & O_funct)
				condition_code_loc |= ((status & mask) == value);
			else
				condition_code_loc &= ((status & mask) == value);
		}
		if (subp->function & A_funct) {
			if (!GetIntPair(line_pnt, 'A', &mask, &value)) {
				Subprogram_SetFault(subp);
				return 1;
			}
			if (subp->function & O_funct)
				condition_code_loc |= ((Alarms & mask) == value);
			else
				condition_code_loc &= ((Alarms & mask) == value);
		}

		Subprogram_SetConditionCode(subp, condition_code_loc);

		subp->phase = 0;
		return 1;
	}


	case CMD_AST: {
		//Effettua il test dello stato asse, imposta condition_code a 1 se OK, 0 altrimenti
		const char* line_pnt = subp->line_pnt;
		bool allarme = false;


		for (i = 0; i < HMA && !allarme; i++) {
			int axis = (1 << i);

			if (subp->function & axis) {
				//Asse da verificare, è presente?
				if (Vx[i].Pa & pa_presenza) {
					if (BitTest(Vx[i].Pe, pe_presenza_enc)) {
						//Controlla allarme encoder	
						if (encoders_status & axis)
							allarme = true;

						//Controlla errore inseguimento
						float encoder_error_units = Vx[i].Fix * fabs(Vx[i].Cpos - Vx[i].Epos / Vx[i].Rem);
						float errore_inseguimento = 0.1;
						float val = (&(subp->X_value))[i];
						if (val > 0)
							errore_inseguimento = val;

						if (encoder_error_units > errore_inseguimento)
							allarme = true;
					}

					switch (i) {
					case Ax:
						if (CHK_ALLARME_X) allarme = true;
						break;
					case Ay:
						if (CHK_ALLARME_Y) allarme = true;
						break;
					case Az:
						if (CHK_ALLARME_Z) allarme = true;
						break;
					case Aa:
						if (CHK_ALLARME_A) allarme = true;
						break;
					case Ab:
						if (CHK_ALLARME_B) allarme = true;
						break;
					case Ac:
						if (CHK_ALLARME_C) allarme = true;
						break;
					case Av:
						if (CHK_ALLARME_V) allarme = true;
						break;
					case Aw:
						if (CHK_ALLARME_W) allarme = true;
						break;

					}
				}
			}
		}
		Subprogram_SetConditionCode(subp, (allarme == false));
		subp->phase = 0;
		return 1;
	}

	case 96:
		//Riavvia il sottoprogramma!
		Subprogram_Restart(subp);
		return 1;

	case 300: //Salva parametri
		//Con A effettua Save All, con C effettua clear
		if ((subp->function & C_funct) != 0)
			//Settando offset parametri a -1 forza cancellazione flash
			offset_parametri = -1;
		SalvaParametri(AREA_PARAMETRI_EXT,(subp->function & A_funct) != 0);
		subp->phase = 0;
		return 1;

	case 301: //Cancella memoria parametri
		CancellaParametri();
		subp->phase = 0;
		return 1;

	case 400: {
		//Azzera il contatore indicizzato da C
		if ((subp->function & C_funct)) {
			int ic = (int)subp->C_value;
			if (0 <= ic && ic < 10)
				subp->counter[ic] = 0;
		}
		subp->phase = 0;
		return 1;
	}

	case 401:
		//Incrementa il contatore indicizzato da C
		if (subp->function & C_funct) {
			int ic = (int)subp->C_value;
			if (0 <= ic && ic < 10) {
				if (subp->function & D_funct)
					//Se D è specificato ==> somma D. NB usabile con D0 per testare il valore del contatore!
					subp->counter[ic] += subp->D_value;
				else
					//Altrimenti incrementa di 1
					subp->counter[ic]++;

				if (subp->function & T_funct) {
					//Test contatore abilitato!
					if (subp->counter[ic] >= subp->T_value)
						Subprogram_SetConditionCode(subp, 1);
					else
						Subprogram_SetConditionCode(subp, 0);
				}
			}
		}
		subp->phase = 0;
		return 1;

	case 402:
		//Incrementa il contatore numero cicli macchina
		cmi++;

		OnPieceCompleted(); //M402 subprogram

		dati_produzione_inviati = true;

		subp->phase = 0;
		return 1;

	case 410: {	//Salvataggio posizione assi sottoprogramma
		bool salva_tutto = (subp->function & (XYZABCVW_funct)) == 0;
		if (salva_tutto || (subp->function & X_funct)) subp->saved_position.x = Vx[Ax].Cpos * Vx[Ax].Fix;
		if (salva_tutto || (subp->function & Y_funct)) subp->saved_position.y = Vx[Ay].Cpos * Vx[Ay].Fix;
		if (salva_tutto || (subp->function & Z_funct)) subp->saved_position.z = Vx[Az].Cpos * Vx[Az].Fix;
		if (salva_tutto || (subp->function & A_funct)) subp->saved_position.a = Vx[Aa].Cpos * Vx[Aa].Fix + ((float)Vx[Aa].Ngiri * Vx[Aa].Pv);
		if (salva_tutto || (subp->function & B_funct)) subp->saved_position.b = Vx[Ab].Cpos * Vx[Ab].Fix + ((float)Vx[Ab].Ngiri * Vx[Ab].Pv);
		if (salva_tutto || (subp->function & C_funct)) subp->saved_position.c = Vx[Ac].Cpos * Vx[Ac].Fix + ((float)Vx[Ac].Ngiri * Vx[Ac].Pv);
		if (salva_tutto || (subp->function & V_funct)) subp->saved_position.v = Vx[Av].Cpos * Vx[Av].Fix + ((float)Vx[Av].Ngiri * Vx[Av].Pv);
		if (salva_tutto || (subp->function & W_funct)) subp->saved_position.w = Vx[Aw].Cpos * Vx[Aw].Fix + ((float)Vx[Aw].Ngiri * Vx[Aw].Pv);
		if (!salva_tutto)
			subp->saved_position.flag |= (subp->function & (XYZABCVW_funct));
		else
			subp->saved_position.flag |= XYZABCVW_funct;
		subp->phase = 0;
		return 1;
	}

	case 411:	//Movimento a posizione assi salvata
		if (status & pos_home) {
			int m = 0;
			int function_cmd = subp->function & (XYZABCVW_funct);
			ClearPosAssiData(&data);

			//Se non c'è una posizione salvata o almeno un asse tra quelli richiesti non è stato salvato, esce
			if ((function_cmd & subp->saved_position.flag) != function_cmd) {
				Subprogram_SetFault(subp);
				return 1;
			}

			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_sensore | chk_user;
			data.function |= (subp->function & F_funct);
			data.F_value = subp->F_value / 60.0;

			if ((subp->function & T_funct) && subp->T_value > 0) {
				//E' stato specificato il tempo di esecuzione del movimento
				data.function |= T_funct;
				data.T_value = subp->T_value;
			}

			for (i = 0; i < HMA; i++) {
				if (subp->function & (X_funct << i)) {
					data.function |= (X_funct << i);
					(&data.X_value)[i] = (&subp->saved_position.x)[i];
				}
			}

			if (data.function) {
				/*
				if (Subprogram_CheckRunningNonBlocking(subp)) {
					data.non_bloccante = true;
					if (PosAssiAux(&data)) {
						WriteHostMessage("\\war=PosAssiAux returned Fault: subrogram %d line %d\r", subp->id, subp->line);
						//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
						subp->phase = 0;
					}
					else
						subp->phase = 1411;
					break;
				}
				else {*/
					//Esegue il movimento subito
					PosAssi(&data);
				//}
			}
		}
		subp->phase = 0;
		return 1;

		/*
	case 1411:
		//Verifica fine movimento rapido assi non bloccante
		if (!CheckPosAssiAux())
			subp->phase = 0;
		break;
*/

	case 412: {		// movimento rapido assi XYZABCVWU [L]
		if (subp->M_value == 412.1) {
			//Esegue il movimento fino a trigger
			if ((status & pos_home) != 0) {

				if (!(subp->function & R_funct)) {
					Fault = msg_errore_reference;
					WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
					//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
					subp->phase = 0;
					return 0;
				}

				ClearPosAssiData(&data);
				//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
				data.flag_emergenza = subp->flag_emergenza;


				SetPosAssiData(&data, subp);

				data.c_routine = StopSuTrigger;
				data.aux_param = subp;

				//C'è qualcosa da fare?
				if (data.function != 0) {

					if (subp->function & F_funct) {
						data.function |= F_funct;
						data.F_value = subp->F_value / 60.0;
					}
					else if ((subp->function & T_funct) && subp->T_value > 0) {
						//E' stato specificato il tempo di esecuzione del movimento
						data.function |= T_funct;
						data.T_value = subp->T_value;
					}

					//Esegue il movimento subito
					PosAssi(&data);
					Subprogram_SetConditionCode(subp, data.exit_value == POS_ASSI_EXIT_C_ROUTINE);
				}
			}
			subp->phase = 0;
			break;
		}
		if (subp->M_value == 412.2) {
			//Esegue il movimento relativo fino a trigger
			if ((status & pos_home) != 0) {

				if (!(subp->function & R_funct)) {
					Fault = msg_errore_reference;
					WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
					//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
					subp->phase = 0;
					return 0;
				}

				ClearPosAssiData(&data);
				//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
				data.flag_emergenza = subp->flag_emergenza;

				SetPosAssiData(&data, subp);

				data.movimento_relativo = true;
				data.c_routine = StopSuTrigger;
				data.aux_param = subp;

				//C'è qualcosa da fare?
				if (data.function != 0) {

					if (subp->function & F_funct) {
						data.function |= F_funct;
						data.F_value = subp->F_value / 60.0;
					}
					else if ((subp->function & T_funct) && subp->T_value > 0) {
						//E' stato specificato il tempo di esecuzione del movimento
						data.function |= T_funct;
						data.T_value = subp->T_value;
					}

					//Esegue il movimento subito
					PosAssi(&data);
					Subprogram_SetConditionCode(subp, data.exit_value == POS_ASSI_EXIT_C_ROUTINE);
				}
			}
			subp->phase = 0;
			break;
		}

		//Esegue il movimento se posizione nota o movimento di tipo relativo o movimento autoripristinante
		if ((status & pos_home) != 0 || (subp->function & R_funct) != 0 || subp->M_value == 412.4) {

			ClearPosAssiData(&data);
			//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
			data.flag_emergenza = subp->flag_emergenza;

			SetPosAssiData(&data, subp);

			if (subp->function & G_funct) {

				int i = ((int)subp->G_value - 54);
				i = 4 * i + (int)((subp->G_value - (54 + i)) * 10 + 0.5);

				if (i >= 20) {
					Subprogram_SetFault(subp);
					break;
				}
				else {
					if (subp->function & X_funct) {
						data.function |= X_funct;
						data.X_value += G54[i].xpos;
					}
					if (subp->function & Y_funct) {
						data.function |= Y_funct;
						data.Y_value += G54[i].ypos;
					}
					if (subp->function & Z_funct) {
						data.function |= Z_funct;
						data.Z_value += G54[i].zpos;
					}
				}
			}
			else if (subp->function & R_funct) {
				//Imposta movimento relativo	
				data.movimento_relativo = true;
			}


			//Opzione per non controllare i limiti asse
			if ((subp->function & L_funct) && subp->L_value == 0)
				data.salta_check_limiti = true;

			//C'è qualcosa da fare?
			if (data.function != 0) {

				if (subp->function & F_funct) {
					data.function |= F_funct;
					data.F_value = subp->F_value / 60.0;
				}
				else if ((subp->function & T_funct) && subp->T_value > 0) {
					//E' stato specificato il tempo di esecuzione del movimento
					data.function |= T_funct;
					data.T_value = subp->T_value;
				}
/*
				if (Subprogram_CheckRunningNonBlocking(subp)) {
					//Se sto eseguendo un movimento rapido assi da un sottoprogramma non bloccante ==> devo eseguire il comando di movimento non bloccante
					Subprogram_LoadTimeOptional(subp);
					data.non_bloccante = true;
					if (PosAssiAux(&data)) {
						WriteHostMessage("\\war=PosAssiAux returned Fault: subrogram %d line %d\r", subp->id, subp->line);//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
						subp->phase = 0;
					}
					else
						subp->phase = 1412;
					break;
				}
				else */{
/*
					if (subp->M_value == 412.3) {
						//Movimento non bloccante su interrupt main
						data.non_bloccante = true;

						PosAssi(&data);
						subp->phase = 0;
						return 1;
					}

					if (subp->M_value == 412.4) {//Movimento auto ripristinabile
						//Movimento ripristinabile: in caso di allarme effettua recupero posizione e ripartenza

						//D se specificato sovrascrive il ritardo default 1sec tra fine allarme e tentativo ripristino
						if (!(subp->function & D_funct))
							subp->D_value = 1000;

						data.non_bloccante = true;

						PosAssi(&data);
						subp->phase = 2412;
						return 1;
					}

*/
					//Esegue il movimento subito
					PosAssi(&data);
				}
			}
		}
		subp->phase = 0;
		return 1;
	}
			/*
		case 1412:
			//Attesa non bloccante della fine movimento assi non bloccante
			if(ValidTimeoutExpired(subp->timeout)){
				//Errore timeout!
				Fault = msg_errore_timeout_movimento;
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
			}

			//Verifica fine movimento rapido assi non bloccante
			if(!CheckPosAssiAux())
				subp->phase = 0;
			break;

	#define chk_allarmi_movimento chk_sicurezza|chk_puls_emergenza|chk_selettore|chk_drive|chk_encoder

		case 2412:{ //da 412.4
			//Se ha terminato il movimento, esce
			if(!CheckPosAssi()){
				subp->phase = 0;
				return 1;
			}

			//Se il movimento è in corso, controlla gli allarmi del sottoprogramma, più tutti quelli che possono comportare errore
			int alarm = GetAllarme(subp->flag_emergenza|chk_allarmi_movimento,subp->function & XYZABCVW_funct);

			//Se nessun allarme, resta in attesa
			if(alarm == 0) return 1;

			StopMovimento();

			//Se stop da operatore termina sempre
			if(alarm == msg_stop_operatore){
				Fault = alarm;
				subp->phase = 0;
				return 1;
			}

			//Se qualsiasi altro allarme attivo attende termine allarme, quindi effettua recupero posizione degli assi selezionati, infine ripete il comando
			subp->phase = 3412;
			return 1;}

		case 3412:
			//Inizializza il timeout di completamento recupero
			ClearTimeout(subp->timeout1);

			if(subp->function & S_funct)
				SetTimeout(subp->timeout1,subp->S_value*msec);

			subp->phase = 4412;
			return 1;

		case 4412:{ //da 3412
			int alarm = GetAllarme(subp->flag_emergenza|chk_allarmi_movimento,subp->function & XYZABCVW_funct);

			//Se stop da operatore termina sempre
			if(alarm == msg_stop_operatore){
				Fault = alarm;
				subp->phase = 0;
				return 1;
			}

			if(ValidTimeoutExpired(subp->timeout1)){
				//Errore timeout!
				Fault = msg_errore_timeout_movimento;
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
				return 1;
			}

			//Se allarme ancora attivo continua attesa
			if(alarm) return 1;

			//Se fine degli allarmi, attende 1 secondo o D_value, quindi prova a recuperare la posizione
			SetTimeout(subp->timeout,subp->D_value * msec);
			subp->phase = 5412;
			return 1;}

		case 5412:{ //da 3412
			//Se tornato in allarme passa all'attesa uscita da allarme
			int alarm = GetAllarme(subp->flag_emergenza|chk_allarmi_movimento,subp->function & XYZABCVW_funct);

			if(alarm){
				subp->phase = 3412;
				return 1;
			}

			//Attesa non terminata? Continua attesa
			if(!ValidTimeoutExpired(subp->timeout))
				return 1;

			//Attesa terminata, effettua recupero posizione

			int a;
			ClearPosAssiData(&data);
			//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
			data.flag_emergenza = subp->flag_emergenza;

			for(a=0;a<HMA;a++){
				if(subp->function & (X_funct<<a)) {
					data.function |= (X_funct<<a);
					(&data.X_value)[a] = Vx[a].Cpos*Vx[a].Fix;
					Vx[a].Cpos = Vx[a].Epos/Vx[a].Rem;
					Vx[a].X_pt = AsmRound(Vx[a].Cpos * Vx[a].inv_Nl);
				}
			}

			//C'è qualcosa da fare?
			if(data.function!=0){

				if(subp->function & F_funct){
					data.function |= F_funct;
					data.F_value = subp->F_value / 60.0;
				}
				//Esegue il movimento no bloccante
				data.non_bloccante = true;
				data.usa_param_rapidi = true;

				PosAssi(&data);

				//Verifica direttamente il completamento dell'operazione
				while(CheckPosAssi()){
					int alarm = GetAllarme(subp->flag_emergenza|chk_allarmi_movimento,subp->function & XYZABCVW_funct);

					//Se nessun allarme, resta in attesa
					if(alarm == 0) continue;

					StopMovimento();

					//Se stop da operatore termina sempre
					if(alarm == msg_stop_operatore){
						Fault = alarm;
						subp->phase = 0;
						return 1;
					}

					//Reimposta la posizione originale dell'asse in modo che il movimento venga ricalcolato!
					for(a=0;a<HMA;a++){
						if(subp->function & (X_funct<<a))
							Vx[a].Cpos = (&data.X_value)[a]*Vx[a].Fxi;
					}

					//Se qualsiasi altro allarme attivo attende termine allarme, quindi effettua recupero posizione degli assi selezionati, infine ripete il comando
					subp->phase = 3412;
					return 1;
				}

				//Verifica corretto recupero degli assi
				int m=0;
				for(a=0;a<HMA;a++){
					if((subp->function & (X_funct<<a)) && fabs(Vx[a].Cpos*Vx[a].Rem-Vx[a].Epos)>Vx[a].Ei*Vx[a].Fei)
						m++;
				}

				if(m){
					alarm = GetAllarme(subp->flag_emergenza|chk_allarmi_movimento,subp->function & XYZABCVW_funct);

					if(alarm){
						//Recupero fallito a causa di allarme, torna all'attesa uscita da allarme
						subp->phase = 3412;
						return 1;
					}

					//Altrimenti termina con errore
					Fault = msg_alm_recupero_encoder;
					//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
					subp->phase = 0;
					return 1;
				}

				//Recupero riuscito, ripete il comando di movimento
			}
			subp->phase = 412;
			subp->M_value = 412.4;
			return 1;}

	case 413:
		if (subp->M_value == 413.3) {
			Subprogram_LoadTimeOptional(subp);
			return 1;
		}
		subp->phase = 0;
		return 1;


	case 1413:
		//Attesa non bloccante su main interrupt della fine movimento assi non bloccante
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_movimento;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}

		//Verifica fine movimento rapido assi non bloccante
		if (!CheckPosAssi())
			subp->phase = 0;
		return 1;
		*/


	case 420: {
		//disabilita flag_emergenza con flag specificati o con allarme indicato con D
		int flag_and = 0;
		int flag_or = 0;
		if (subp->function & D_funct) flag_and = (int)subp->D_value;
		if (subp->function & A_funct) flag_and |= chk_drive;
		if (subp->function & C_funct) flag_and |= chk_selettore;
		if (subp->function & E_funct) flag_and |= chk_encoder;
		if (subp->function & F_funct) flag_or |= skip_fault;
		if (subp->function & I_funct) flag_and |= chk_inverter;
		if (subp->function & P_funct) flag_and |= chk_pressione;
		if (subp->function & S_funct) flag_and |= chk_emergenza;
		if (subp->function & U_funct) flag_and |= chk_user;
		if (subp->function & B_funct) flag_and |= chk_emergenza;//chk_puls_emergenza;
		if (subp->function & R_funct) flag_and |= chk_sw_request;

		subp->flag_emergenza &= ~flag_and;
		subp->flag_emergenza |= flag_or;
		subp->phase = 0;
		return 1;
	}

	case 421: {
		//Abilita flag_emergenza con flag specificati o con allarme indicato con D
		int flag_and = 0;
		int flag_or = 0;
		if (subp->function & D_funct) flag_or = (int)subp->D_value;
		if (subp->function & A_funct) flag_or |= chk_drive;
		if (subp->function & C_funct) flag_or |= chk_selettore;
		if (subp->function & E_funct) flag_or |= chk_encoder;
		if (subp->function & F_funct) flag_and |= skip_fault;
		if (subp->function & I_funct) flag_or |= chk_inverter;
		if (subp->function & P_funct) flag_or |= chk_pressione;
		if (subp->function & S_funct) flag_or |= chk_emergenza;
		if (subp->function & U_funct) flag_or |= chk_user;
		if (subp->function & B_funct) flag_or |= chk_emergenza;//chk_puls_emergenza;
		if (subp->function & R_funct) flag_or |= chk_sw_request;

		subp->flag_emergenza &= ~flag_and;
		subp->flag_emergenza |= flag_or;
		subp->phase = 0;
		return 1;
	}

	case 422: {
		//Abilita/Disabilita controllo encoder per gli assi specificati
		int flag = 0;
		if (subp->function & X_funct) flag |= bAx;
		if (subp->function & Y_funct) flag |= bAy;
		if (subp->function & Z_funct) flag |= bAz;
		if (subp->function & A_funct) flag |= bAa;
		if (subp->function & B_funct) flag |= bAb;
		if (subp->function & C_funct) flag |= bAc;
		if (subp->function & V_funct) flag |= bAv;
		if (subp->function & W_funct) flag |= bAw;

		if (subp->function & S_funct)
			//Abilita controllo encoder, resetta maschera allarme encoder
			ace_runtime &= ~flag;
		else
			//Disabilita controllo, setta maschera allarme encoder
			ace_runtime |= flag;
		subp->phase = 0;
		return 1;
	}

	case 423: {
		//Abilita/Disabilita controllo azionamenti per gli assi specificati
		int flag = 0;
		if (subp->function & X_funct) flag |= bAx;
		if (subp->function & Y_funct) flag |= bAy;
		if (subp->function & Z_funct) flag |= bAz;
		if (subp->function & A_funct) flag |= bAa;
		if (subp->function & B_funct) flag |= bAb;
		if (subp->function & C_funct) flag |= bAc;
		if (subp->function & V_funct) flag |= bAv;
		if (subp->function & W_funct) flag |= bAw;

		if (subp->function & S_funct)
			//Abilita controllo azionamenti, resetta maschera allarme azionamenti
			maz_runtime &= ~flag;
		else
			//Disabilita controllo, setta maschera allarme azionamenti
			maz_runtime |= flag;
		subp->phase = 0;
		return 1;
	}

	/*
	case 430: {
		int i = (int)subp->S_value;
		if (!(subp->function & S_funct) || i<0 || i>NUM_SEMAPHORES) {
			Subprogram_SetFault(subp);
			WriteHostMessage("\\war=Semaphore index out of range %d, line %d\r", i, subp->line);
			return 1;
		}
		stato_semaforo[i] = SEMAPHORE_OFF;
		subp->phase = 0;
		return 1;
	}

	case 431: {
		int i = (int)subp->S_value;
		if (!(subp->function & S_funct) || i<0 || i>NUM_SEMAPHORES) {
			Subprogram_SetFault(subp);
			WriteHostMessage("\\war=Semaphore index out of range %d, line %d\r", i, subp->line);
			return 1;
		}
		if (subp->function & D_funct) {
			int blink_period = subp->D_value;
			//Non meno di 100ms
			if (blink_period < 100) blink_period = 100;
			if (blink_period != blink_period_semaforo[i] || stato_semaforo[i] != SEMAPHORE_BLINK) {
				stato_semaforo[i] = SEMAPHORE_BLINK;
				blink_period_semaforo[i] = blink_period;
				time_semaforo[0] = time_counter;
			}
		}
		else
			stato_semaforo[i] = SEMAPHORE_ON;

		subp->phase = 0;
		return 1;
	}
	*/

	case 440: {		// homing su sensore induttivo + ricerca zero encoder
	
		for (i = 0; i < HMA; i++) Vx[i].Iflag = 0;

		IntFA = (char*)&GoHome_int;	//Questa procedura invece è richiamabile come jump solo da IntFA in quanto termina con jump

		float velSens = vlh;
		float velZero = 10;

		if (subp->function & F_funct) velSens = subp->F_value / 60.0;

		if ((subp->function & X_funct) && VxAbi(Ax)) AsseinHomeVel(Ax, velSens, velZero);
		if ((subp->function & Y_funct) && VxAbi(Ay)) AsseinHomeVel(Ay, velSens, velZero);
		if ((subp->function & Z_funct) && VxAbi(Az)) AsseinHomeVel(Az, velSens, velZero);
		if ((subp->function & A_funct) && VxAbi(Aa)) AsseinHomeVel(Aa, velSens, velZero);
		if ((subp->function & B_funct) && VxAbi(Ab)) AsseinHomeVel(Ab, velSens, velZero);
		if ((subp->function & C_funct) && VxAbi(Ac)) AsseinHomeVel(Ac, velSens, velZero);
		if ((subp->function & W_funct) && VxAbi(Aw)) AsseinHomeVel(Aw, velSens, velZero);
	
		subp->phase += 1000;
		return 1;
	}

	case 1440: {
		bool success = true;

		for (i = 0; i < HMA; i++) {
			if (Vx[i].Iflag & c_move_in) {
				//Home non ancora terminato
				return 1;
			}
		}

		IntFA = (char*)&exit_int;


		for (i = 0; i < HMA; i++) {
			if (subp->function & (X_funct << i)) {
				Home_Azzera_Pos_Assi(i);

				//Deve controllare la distanza zero encoder? L'asse ricerca lo zero encoder?

				//La verifica zero encoder si attiva con il flag R o si abilita a livello CFA per singolo asse

				if (((subp->function & R_funct) != 0 || FlagTest(Vx[i].Pe, pe_chk_zero_enc, pe_chk_zero_enc)) &&
					VxAbi(i) &&
					FlagTest(Vx[i].Pe, pe_presenza_enc | pe_azz_enc, pe_presenza_enc | pe_azz_enc)) {

					//Distanza zero encoder misurata
					float dze = fabs((float)Vx[i].Ezpos * Vx[i].Fix);
					//Lo confronta con il valore di recupero settato in configurazione assi
					float dze_recupero = 0;

					float max_err = 0.2;
					if (subp->function & R_funct)
						max_err = subp->R_value;

					if (Vx[i].Ez != 0)
						dze_recupero = fabs(Vx[i].Ez);
					else
						dze_recupero = fabs((&subp->X_value)[i]);

					float diff = fabs(dze - dze_recupero);
					if (dze_recupero != 0 && diff > max_err) {

						//Con flag T testa la condizione di homing completato senza segnalare fault
						if (subp->function & T_funct)
							success = false;
						else {
							//Superata soglia di controllo
							if (subp->function & S_funct)
								Fault_s = msg_errore_distanza_zero_encoder;
							else
								Fault = msg_errore_distanza_zero_encoder;

							msg_testi[msg_errore_distanza_zero_encoder - 1][lng][5] = Vx[i].Sa;
							WriteHostMessage("\\war=Variazione distanza zero encoder asse %c: misurato=%.3f errore=%.3f\r", Vx[i].Sa, dze, diff);

						}
					}
				}
			}
		}

		//Con flag T testa la condizione di homing completato senza segnalare fault
		if (subp->function & T_funct)
			Subprogram_SetConditionCode(subp, success);

		CheckEncoderOn(subp->function);

		subp->phase = 0;
		return 1;
	}


	case 441: {		// homing solo su zero encoder
		int i;
		bool azzera = (subp->M_value != 441.1);
		for (i = 0; i < HMA; i++) Vx[i].Iflag = 0;
		IntFA = (char*)&GoHome_int;
		Ve = vlh;

		float velocita = 200;
		if (subp->function & F_funct)
			velocita = subp->F_value;

		//Per convenienza interpreta la F espressa nel sottoprogramma in unita/min in unita/s per 
		//gli assi di rotazione, che altrimenti si muoverebbero molto lentamente
		if (subp->function & X_funct) AsseinHomeZeroEncoder(Ax, velocita, azzera);
		if (subp->function & Y_funct) AsseinHomeZeroEncoder(Ay, velocita, azzera);
		if (subp->function & Z_funct) AsseinHomeZeroEncoder(Az, velocita, azzera);
		if (subp->function & A_funct) AsseinHomeZeroEncoder(Aa, velocita * ((subp->function & F_funct) ? 60 : 1), azzera);
		if (subp->function & B_funct) AsseinHomeZeroEncoder(Ab, velocita * ((subp->function & F_funct) ? 60 : 1), azzera);
		if (subp->function & C_funct) AsseinHomeZeroEncoder(Ac, velocita * ((subp->function & F_funct) ? 60 : 1), azzera);
		if (subp->function & V_funct) AsseinHomeZeroEncoder(Av, velocita * ((subp->function & F_funct) ? 60 : 1), azzera);
		if (subp->function & W_funct) AsseinHomeZeroEncoder(Aw, velocita * ((subp->function & F_funct) ? 60 : 1), azzera);

		subp->phase += 1000;
		return 1;
	}


	case 1441: {
		int i;
		for (i = 0; i < HMA; i++) {
			if (Vx[i].Iflag & c_move_in) return 1;
		}
		//Su M441.1 non azzera la posizione assi al termine dell'homing
		if (subp->M_value != 441.1) {
			for (i = 0; i < HMA; i++) {
				if (subp->function & (X_funct << i))
					Home_Azzera_Pos_Assi(i);
			}
		}

		CheckEncoderOn(subp->function);

		subp->phase = 0;
		return 1;
	}


	case 442: {		// assi di rotazione in pos. 0

		ClearPosAssiData(&data);
		//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
		data.flag_emergenza = subp->flag_emergenza;

		if ((subp->function & A_funct) && VxAbi(Aa)) {
			data.function |= A_funct;
			data.A_value = p0A;
		}
		if ((subp->function & B_funct) && VxAbi(Ab)) {
			data.function |= B_funct;
			data.B_value = p0B;
		}
		if ((subp->function & C_funct) && VxAbi(Ac)) {
			data.function |= C_funct;
			data.C_value = p0C;
		}
		if ((subp->function & V_funct) && VxAbi(Av)) {
			data.function |= V_funct;
			data.V_value = p0V;
		}
		if ((subp->function & W_funct) && VxAbi(Aw)) {
			data.function |= W_funct;
			data.W_value = p0W;
		}

		if (subp->function & F_funct) {
			data.function |= F_funct;
			data.F_value = subp->F_value / 60.0;
		}
		else if ((subp->function & T_funct) && subp->T_value > 0) {
			//E' stato specificato il tempo di esecuzione del movimento
			data.function |= T_funct;
			data.T_value = subp->T_value;
		}

		if (data.function) {
			/*
			if (Subprogram_CheckRunningNonBlocking(subp)) {
				data.non_bloccante = true;
				if (PosAssiAux(&data)) {
					WriteHostMessage("\\war=PosAssiAux returned Fault: subrogram %d line %d\r", subp->id, subp->line);
					//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
					subp->phase = 0;
				}
				else
					subp->phase = 1442;
				break;
			}
			else*/
				//Esegue il movimento subito
				PosAssi(&data);

			if (subp->function & A_funct) Home_Azzera_Pos_Assi(Aa);
			if (subp->function & B_funct) Home_Azzera_Pos_Assi(Ab);
			if (subp->function & C_funct) Home_Azzera_Pos_Assi(Ac);
			if (subp->function & V_funct) Home_Azzera_Pos_Assi(Av);
			if (subp->function & W_funct) Home_Azzera_Pos_Assi(Aw);

			CheckEncoderOn(subp->function & (A_funct | B_funct | C_funct | V_funct | W_funct | U_funct));
		}

		subp->phase = 0;
		return 1;
	}


	/*
	case 1442:		// assi di rotazione in pos. 0 non bloccante	
		//Verifica fine movimento rapido assi non bloccante
		if (!CheckPosAssiAux()) {

			if (subp->function & A_funct) Home_Azzera_Pos_Assi(Aa);
			if (subp->function & B_funct) Home_Azzera_Pos_Assi(Ab);
			if (subp->function & C_funct) Home_Azzera_Pos_Assi(Ac);
			if (subp->function & V_funct) Home_Azzera_Pos_Assi(Av);
			if (subp->function & W_funct) Home_Azzera_Pos_Assi(Aw);

			CheckEncoderOn(subp->function & (A_funct | B_funct | C_funct | V_funct | W_funct | U_funct));

			subp->phase = 0;
		}
		return 1;
*/
	case 444:
		AzzeraEncoderCalibro(0);
		subp->phase = 0;
		return 1;

	case 460:{ //Accensione/Spegnimento motore V, W
		float time = 1.; //sec
		if(subp->function & T_funct) time = subp->T_value/1000.;
		
		// accensione/spegnimento motore V, W
		if((subp->function & S_funct)!=0 && subp->S_value!=0){
			//Accensione
			int m = subp->S_value;
			if(m > MAX_VEL_DIALAMA) m = MAX_VEL_DIALAMA;	// max 16 impulsi ogni 20 microsec	
			if((subp->function & V_funct)!=0 && (VxAbi(Av) || DEFINED_DIA_MOTORE))	
				DiaMotoreOn(m,MAX_VEL_DIALAMA,time);
		}
		else{
			//Spegnimento	
			if((subp->function & V_funct)!=0 && (VxAbi(Av) || DEFINED_DIA_MOTORE))	
				Dia_Motore_Off();
		}
		subp->phase = 0;
		break;}		
		
	case 445:
		//Azzera posizione asse
		if (subp->function & X_funct) Home_Azzera_Pos_Assi(Ax);
		if (subp->function & Y_funct) Home_Azzera_Pos_Assi(Ay);
		if (subp->function & Z_funct) Home_Azzera_Pos_Assi(Az);
		if (subp->function & A_funct) Home_Azzera_Pos_Assi(Aa);
		if (subp->function & B_funct) Home_Azzera_Pos_Assi(Ab);
		if (subp->function & C_funct) Home_Azzera_Pos_Assi(Ac);
		if (subp->function & V_funct) Home_Azzera_Pos_Assi(Av);
		if (subp->function & W_funct) Home_Azzera_Pos_Assi(Aw);

		//Abilita controllo encoder
		CheckEncoderOn(subp->function);

		subp->phase = 0;
		return 1;


		//-----------------------------CICLO--------------------------------	

	case 450:
		//Attesa/Check apertura porta
		if (subp->function & C_funct) {
			Subprogram_SetConditionCode(subp, GetPortaAperta());
			subp->phase = 0;
			break;
		}
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1450:
		//Attesa apertura porta
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_apertura_porta;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			break;
		}
		if (Alarms & Alm_emergenza) {
			if (Alarms & Alm_pulsante_emergenza) {
				//Pulsante di emergenza ==> FAULT!
				Fault = msg_alm_sicurezza;
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
				break;
			}
		}

		if (GetPortaAperta())
			subp->phase = 0;

		break;


	case 451:
		//Attesa/check chiusura porta
		if (subp->function & C_funct) {
			Subprogram_SetConditionCode(subp, GetPortaChiusa());
			subp->phase = 0;
			break;
		}
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1451:
		//Attesa chiusura porta: guardo la revoca dell'emergenza
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_chiusura_porta;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			break;
		}
		if (Alarms & Alm_pulsante_emergenza) {
			//Pulsante di emergenza ==> FAULT!
			Fault = msg_alm_sicurezza;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			break;
		}

		if (GetPortaChiusa())
			subp->phase = 0;

		break;

	case 454:
		//Cancella fifo ISO
		ClearFifoIso(true);
		subp->phase = 0;
		break;

			//------------------------REFERENCE e SW_REGISTER----------------------

	case 500:
		//Esecuzione out-reference
		/*
		if (subp->function & V_funct) {
			//Scrittura registro intero
			if (!(subp->function & R_funct) || !Check_Integer_Reference_Valido((int)subp->R_value)) {
				Fault = msg_errore_reference;
				WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
				return 0;
			}

			Write_Integer((int)subp->R_value, (int)subp->V_value);
			subp->phase = 0;
			return 1;
		}
		else*/ {
			//Scrittura IO
			if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
				Fault = msg_errore_reference;
				WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
				return 0;
			}
			if (!(subp->function & D_funct)) {
				Write_IO((int)subp->R_value);
				subp->phase = 0;
				return 1;
			}
			//L'opzione D effettua un impulso di durata D:
			//1-se segnalo attivo, lo abbassa per D
			//2-alza per D
			//3-abbassa
			SetTimeout(subp->timeout, subp->D_value * msec);
			if (Check_IO((int)subp->R_value)) {
				Write_NOT_IO((int)subp->R_value);
				subp->phase += 1000;
			}
			else {
				Write_IO((int)subp->R_value);
				subp->phase += 2000;
			}
		}
		return 1;

	case 1500:
		if (!ValidTimeoutExpired(subp->timeout))
			return 1;
		SetTimeout(subp->timeout, subp->D_value * msec);
		Write_IO((int)subp->R_value);
		subp->phase += 1000;
		return 1;

	case 2500:
		if (!ValidTimeoutExpired(subp->timeout))
			return 1;
		Write_NOT_IO((int)subp->R_value);
		subp->phase = 0;
		return 1;

	case 501:
		//Esecuzione out-reference negato
		if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		if (!(subp->function & D_funct)) {
			Write_NOT_IO((int)subp->R_value);
			subp->phase = 0;
			return 1;
		}

		//L'opzione D effettua un impulso di durata D:
		//1-se segnalo non attivo, lo attiva per D
		//2-abbassa per D
		//3-attiva

		//L'opzione D effettua un impulso di durata D: abbassa per D, alza per D, abbassa
		SetTimeout(subp->timeout, subp->D_value * msec);
		if (!Check_IO((int)subp->R_value)) {
			Write_IO((int)subp->R_value);
			subp->phase += 1000;
		}
		else {
			Write_NOT_IO((int)subp->R_value);
			subp->phase += 2000;
		}
		return 1;

	case 1501:
		if (!ValidTimeoutExpired(subp->timeout))
			return 1;
		SetTimeout(subp->timeout, subp->D_value * msec);
		Write_NOT_IO((int)subp->R_value);
		subp->phase += 1000;
		return 1;

	case 2501:
		if (!ValidTimeoutExpired(subp->timeout))
			return 1;
		Write_IO((int)subp->R_value);
		subp->phase = 0;
		return 1;

		/*
	case 502: {
		
		//Lettura reference intero su registro
		const char* line_pnt = subp->line_pnt;
		float rerefence_index, register_index;
		if (!GetFloatPair(line_pnt, 'R', &rerefence_index, &register_index) || !Check_Integer_Reference_Valido((int)rerefence_index)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}

		float* reg = GetRegister(subp, register_index);
		if (reg)
			*reg = Read_Integer((int)rerefence_index);
	
		subp->phase = 0;
		return 1;
	}
	*/

	case 503:
		//Esecuzione toggle out-reference
		if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		Toggle_IO((int)subp->R_value);
		subp->phase = 0;
		return 1;

		//------------------ AUTOMATION - gestione sw_register-----

	case 540: {
		//Set sw_register
		unsigned int mask = 0;
		unsigned int value = 0;
		int reg = -1;

		if (subp->function & R_funct) reg = (int)subp->R_value;
		if (subp->function & I_funct) mask = (unsigned int)subp->I_value;
		if (subp->function & J_funct) value = (unsigned int)subp->J_value;

		if (reg < 0 || reg >= NUM_SW_REGISTER) {
			//Li trasmette tutti!
			for (reg = 0; reg < NUM_SW_REGISTER; reg++) {
				old_sw_register[reg] = sw_register[reg];
				int i = snprintf(usb_buf, SIZEOF_USB_BUF, "\\srg=%d,%u\r\n", reg, sw_register[reg]);
				Write_stringa(usb_buf, i);
			}
		}
		else {
			sw_register[reg] = (sw_register[reg] & (~mask)) | (value & mask);
			if (old_sw_register[reg] != sw_register[reg]) {
				//Trasmette il registro modificato
				old_sw_register[reg] = sw_register[reg];
				int i = snprintf(usb_buf, SIZEOF_USB_BUF, "\\srg=%d,%u\r\n", reg, sw_register[reg]);
				Write_stringa(usb_buf, i);
			}
		}

		subp->phase = 0;
		return 1;
	}

	case 541:
		//Attesa condizione su sw_register con timeout opzionale
		Subprogram_LoadTimeOptional(subp);

	case 1541: {
		int mask = 0;
		int value = 0;
		int reg = 0;

		if (!(subp->function & I_funct) || !(subp->function & J_funct) || !(subp->function & R_funct)) {
			Subprogram_SetFault(subp);
			return 0;
		}

		if (subp->function & R_funct) reg = (int)subp->R_value;
		if (subp->function & I_funct) mask = (int)subp->I_value;
		if (subp->function & J_funct) value = (int)subp->J_value;


		if (reg < 0 || reg >= NUM_SW_REGISTER) {
			Subprogram_SetFault(subp);
			return 0;
		}

		//Attesa condizione su sw_register
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout;
			WriteHostMessage("\\war=Wait sw_registerr condition timeout: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}

		if (subp->function & C_funct) {
			//Check e ritorna valore su condition
			Subprogram_SetConditionCode(subp, ((sw_register[reg] & mask) == (value & mask)));
			subp->phase = 0;
		}
		else if ((sw_register[reg] & mask) == (value & mask)) subp->phase = 0;
		return 1;
	}


			 // ATTESA ATTIVAZIONE/CHECK ATTIVAZIONE -------------------------------------------

	case 550:
	case 551:
		//Attesa attivazione (550)/disattivazione(551) reference input.
		//Diversi comportamenti in funzione dei valori:
		//
		// D<value>				==> attende l'attivazione del reference per il tempo D indicato ==> o prosegue o va in errore timeout
		// C 					==> setta condition code sullo stato del reference e prosegue
		// C<value> 			==> attesa stabilità reference per il tempo indicato in C ==> proseque dopo C ms di stabilità e setta condition code
		//							NB: se il segnale è oscillante con periodo inferiore a C non termina mai!!!
		// C D<value>			==> attende per D ms l'attivazione del reference e ritorna appena si attiva, se termina l'attesa setta condition code e continua
		// C<value> D<value>	==> come il caso precedente ma attende stabilità del segnale per almeno D ms

		if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			return 0;
		}
		Subprogram_LoadTimeOptional(subp);

		//Se C ha un valore attende reference attivo per il tempo indicato (tempo di stabilità del segnale)
		if ((subp->function & C_funct) && subp->C_value > 0) {
			SetTimeout(subp->timeout1, subp->C_value * msec);
			if (Read_IO((int)subp->R_value) != 0)
				subp->phase = 2550;
			else
				subp->phase = 3550;
		}
		return 1;

		//-----------------------------------------------------------------------------------------------------------------------------

	case 1550:
	case 1551: {
		bool condition = (subp->M_value == 550) ? (Read_IO((int)subp->R_value) != 0) : (Read_IO((int)subp->R_value) == 0);

		//Attesa attivazione reference input
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			if (subp->function & C_funct) {
				//Se check attivo, allora setta condition code e non imposta errore: segnale non attivato in tempo ==> condition_code=0
				Subprogram_SetConditionCode(subp, 0);
				subp->phase = 0;
			}
			else {
				WriteHostMessage("\\war=Wait reference input timeout: subprogram %d, line %d\r", subp->id, subp->line);
				Fault = msg_errore_timeout;
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
			}
			return 1;
		}
		if (subp->function & C_funct) {
			//Check e ritorna valore su condition
			if (condition == true || (subp->function & D_funct) == 0) {
				//Se condizione verificata o timeout non richiesto, esce subito su condizione
				Subprogram_SetConditionCode(subp, condition);
				subp->phase = 0;
				return 1;
			}
		}
		else {
			//Attesa normale, ritorna su reference attivo
			if (condition)
				subp->phase = 0;
		}
		return 1;
	}

	case 2550:
		//Check reference input: stato ON
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Subprogram_SetConditionCode(subp, 0);
			subp->phase = 0;
			return 1;
		}
		if (ValidTimeoutExpired(subp->timeout1)) {
			//Il tempo richiesto in stato ON è trascorso
			Subprogram_SetConditionCode(subp, (subp->M_value == 550) ? 1 : 0);
			subp->phase = 0;
		}
		else if (Read_IO((int)subp->R_value) == 0) {
			//Passato in OFF, riparte col timer
			SetTimeout(subp->timeout1, subp->C_value * msec);
			subp->phase = 3550;
		}
		return 1;


	case 3550:
		//Check reference input: stato OFF
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Subprogram_SetConditionCode(subp, (subp->M_value == 551) ? 1 : 0);
			subp->phase = 0;
			return 1;
		}
		if (ValidTimeoutExpired(subp->timeout1)) {
			//Il tempo richiesto in stato OFF è trascorso
			Subprogram_SetConditionCode(subp, 0);
			subp->phase = 0;
		}
		else if (Read_IO((int)subp->R_value) != 0) {
			//Passato in ON, riparte col timer
			SetTimeout(subp->timeout1, subp->C_value * msec);
			subp->phase = 2550;
		}
		return 1;

		//-----------------------------------------------------------------------------------------------------------------------------

	case 552:
		//Attesa attivazione reference output
		if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		Subprogram_LoadTimeOptional(subp);
		return 1;

	case 1552:
		//Attesa attivazione reference output
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout;
			WriteHostMessage("\\war=Wait output reference timeout: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		if (subp->function & C_funct) {
			//Check e ritorna valore su condition
			Subprogram_SetConditionCode(subp, Check_IO((int)subp->R_value) != 0);
			subp->phase = 0;
		}
		else if (Check_IO((int)subp->R_value)) subp->phase = 0;
		return 1;

	case 553:
		//Attesa disattivazione reference output
		if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		Subprogram_LoadTimeOptional(subp);
		return 1;

	case 1553:
		//Attesa disattivazione reference output
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			WriteHostMessage("\\war=Wait output reference timeout: subprogram %d, line %d\r", subp->id, subp->line);
			Fault = msg_errore_timeout;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		if (subp->function & C_funct) {
			//Check e ritorna valore su condition
			Subprogram_SetConditionCode(subp, !Check_IO((int)subp->R_value) != 0);
			subp->phase = 0;
		}
		else if (!Check_IO((int)subp->R_value)) subp->phase = 0;
		return 1;

	case 554:
		//Controllo attivazione reference, se fallisce incrementa contatore indicizzato da C,
		//se inferiore a T effettua goto alla riga indicizzata da G, altrimenti genera
		//condition code 1
		Subprogram_SetConditionCode(subp, 0);

		if (!(subp->function & R_funct) || !Check_Reference_Valido((int)subp->R_value)) {
			Fault = msg_errore_reference;
			WriteHostMessage("\\war=Check reference value: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 0;
		}
		if (Read_IO((int)subp->R_value)) {
			subp->phase = 0;
			return 1;
		}
		//Reference non attivo, incremento contatore indicizzato da C

		if (!(subp->function & G_funct)) {
			Subprogram_SetFault(subp);
			return 0;
		}

		if ((subp->function & C_funct) && (subp->function & T_funct)) {
			int ic = (int)subp->C_value;
			if (0 < ic || ic >= 10) {
				Subprogram_SetFault(subp);
				return 0;
			}
			subp->counter[ic]++;
			if (subp->counter[ic] >= subp->T_value) {
				//Genera condition conde testabile con IF!
				Subprogram_SetConditionCode(subp, 1);
				subp->phase = 0;
				return 1;
			}
		}

		//Effettua goto
		if (!Subprogram_SeekLine(subp, (int)subp->G_value)) {
			Subprogram_SetFault(subp);
			return 0;
		}

		subp->phase = 0;
		return 1;

	case 413: {
		switch ((int)(subp->M_value * 1000)) {
		case 413000: //M413 muove a posizione di sicurezza
			if ((status & pos_home) != 0) {

				POS_ASSI_DATA data;
				ClearPosAssiData(&data);
				//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
				data.flag_emergenza = subp->flag_emergenza;

				SetPosAssiData(&data, subp);

				data.function &= safety_position.flag;
				data.X_value += safety_position.x;
				data.Y_value += safety_position.y;
				data.Z_value += safety_position.z;
				data.A_value += safety_position.a;
				data.B_value += safety_position.b;
				data.C_value += safety_position.c;
				data.V_value += safety_position.v;
				data.W_value += safety_position.w;

				//C'è qualcosa da fare?
				if (data.function != 0) {

					if (subp->function & F_funct) {
						data.function |= F_funct;
						data.F_value = subp->F_value / 60.0;
					}
					else if ((subp->function & T_funct) && subp->T_value > 0) {
						//E' stato specificato il tempo di esecuzione del movimento
						data.function |= T_funct;
						data.T_value = subp->T_value;
					}
					PosAssi(&data);
				}
			}
			break;
		case 413100: //M413.1
			if ((subp->function & S_funct))
				checkSafetyPosition = true;
			else if ((subp->function & R_funct))
				checkSafetyPosition = false;
			break;
		case 413200: //M413.2
		{
			V9 curPosition;
			V9_GetPosAssi(&curPosition, subp->function);
			bool inPosition = true;
			bool checked = false;
			int i;
			for (i = 0; i < HMA; i++) {
				int flagAxis = (X_funct << i);
				//Se asse non presente non testa posizione
				if (!(Vx[i].Pa & pa_presenza)) continue;
				//Se posizione non utilizzata non la testa
				if (!(safety_position.flag & flagAxis)) continue;
				//Se posizione non richiesta, non la testa
				if (!(subp->function & flagAxis)) continue;

				//Imposta check valido
				checked = true;
				//Posizione corrente
				float curPositionAxis = ((float*)&curPosition.x)[i];
				//Posizione target
				float safetyPositionAxis = ((float*)&safety_position.x)[i];
				//Tolleranza
				const float tolerance = 0.1;

				if (fabs(curPositionAxis - safetyPositionAxis) > tolerance) {
					inPosition = false;
					break;
				}
			}

			if (!checked || !inPosition)
				subp->condition_code = 0;
			else
				subp->condition_code = 1;

			break;
		}
		}

		subp->phase = 0;
		return 1;
	}
	case 560:	//Attende il tempo indicato dall'ultima condizione di allarme sicurezza
		if (!(subp->function & D_funct)) {
			Fault = msg_manca_timeout;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			return 1;
		}
		if ((Alarms & Alm_emergenza) == 0 && (time_counter - filtro_Emergenza.time_off) > subp->D_value * msec)
			subp->phase = 0;

		return 1;

		//-------------------------------------------------------

	case 600: {
		//Visualizzazione messaggio di testo
		if (!(subp->function & STR_funct)) {
			Subprogram_SetFault(subp);
			return 0;
		}
		//Visualizzazione messaggio
		int len = strlen(subp->STR_value);
		if (len > 32) len = 32;
		memcpy(txt_messaggio[lng], subp->STR_value, len);
		txt_messaggio[lng][len] = '\0';
		Menu(MESSAGGIO_view, 0);
		subp->flag |= SUBPRG_FLAG_MESSAGE;
		subp->phase = 0;
		return 1;
	}

	case 601:
		//Fault e visualizzazione messaggio di testo
		if (subp->function & STR_funct) {
			snprintf((msg_testi[msg_allarme_generico - 1])[lng], 33, "%s", subp->STR_value);
			if (subp->function & W_funct)
				Fault_s = msg_allarme_generico;
			else
				Fault = msg_allarme_generico;
			subp->phase = 0;
			return 1;
		}
		if ((subp->function & F_funct) && 0 <= subp->F_value && subp->F_value <= msg_ultimo) {
			Fault = (int)subp->F_value;
			subp->phase = 0;
			return 1;
		}
		if ((subp->function & W_funct) && 0 <= subp->W_value && subp->W_value <= msg_ultimo) {
			Fault_s = (int)subp->W_value;
			subp->phase = 0;
			return 1;
		}

		Subprogram_SetFault(subp);
		return 0;

	case 602: {
		//Imposta menu corrente
		int menu = VEL_view;
		if (subp->function & D_funct) menu = subp->D_value;
		Menu(menu, 0);
		subp->flag &= ~SUBPRG_FLAG_MESSAGE;
		subp->phase = 0;
		return 1;
	}

			//-------------------------------------------------------

	case 700:
		// pausa temporizzata		
		Subprogram_LoadTime(subp);
		return 1;

	case 1700:
		// attesa delay
		if (TimeoutExpired(subp->timeout)) subp->phase = 0;
		return 1;

		//-------------------------------------------------------

	case 796:
		//Attesa condizione su flag sottoprgramma con timeout opzionale
		//S=altro sottoprogramma (S>=9001)
		//D=timeout opzionale
		//I=mask
		//J=value
		//C=se specificato fa solo il check

		Subprogram_LoadTimeOptional(subp);

	case 1796: {
		int mask = 0;
		int value = 0;
		int flag = subp->flag;

		if (subp->function & S_funct) {
			//Deve puntare ad un altro sottoprogramma
			SUBPROGRAM_DATA* subp_check = Subprogram_GetData(subp->S_value);
			flag = subp_check->flag;
		}

		if (!(subp->function & I_funct) || !(subp->function & J_funct)) {
			Subprogram_SetFault(subp);
			WriteHostMessage("\\war=M796 I or J parameter missing, line %d\r", subp->line);
			return 0;
		}

		if (subp->function & I_funct) mask = (int)subp->I_value;
		if (subp->function & J_funct) value = (int)subp->J_value;

		//Attesa condizione
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout;
			WriteHostMessage("\\war=Wait subprogram condition timeout: subprogram %d, line %d\r", subp->id, subp->line);
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}

		if (subp->function & C_funct) {
			//Check e ritorna valore su condition
			Subprogram_SetConditionCode(subp, (flag & mask) == (value & mask));
			subp->phase = 0;
		}
		else if ((flag & mask) == (value & mask)) subp->phase = 0;
		return 1;
	}

	case 797: {
		//Attesa conclusione sottoprogramma non bloccante
		if (!(subp->function & D_funct)) {
			Subprogram_SetFault(subp);
			return 0;
		}

		SUBPROGRAM_DATA* subp_check = Subprogram_GetData(subp->D_value);

		if (subp->sequenza_attiva) {
			subp->phase += 1000;
			return 1;
		}

		Subprogram_AttesaSequenza(subp_check);

		subp->phase = 0;
		return 1;
	}

	case 1797: {
		//Attesa non bloccante conclusione sottoprogramma non bloccante
		SUBPROGRAM_DATA* subp_check = Subprogram_GetData(subp->D_value);
		if (Subprogram_CheckRunningNonBlocking(subp_check))
			return 1;

		//Sequenza terminata
		subp->phase = 0;
		return 1;
	}

	case 798:
		//Sottoprogramma non bloccante
		if (!(subp->function & D_funct)) {
			Subprogram_SetFault(subp);
			return 0;
		}
		Subprogram_StartProgram(subp->D_value, subp, false);
		subp->phase = 0;
		return 1;

	case 799:
		if (!(subp->function & D_funct)) {
			Subprogram_SetFault(subp);
			return 0;
		}
		Subprogram_StartProgram(subp->D_value, subp, true);
		subp->phase = 0;
		return 1;

	case 99:
	case 98:
	case 97:
		//Non dovrebbe arrivare qui, cmq meglio gestirlo!

		//Termina il sottoprogramma
		Subprogram_Fine(subp);
		return 1;

	default:

		if (subp->phase >= 800 && subp->phase < 800 + MAX_REFERENCE) {
			//Chiamata a out-reference
			int reference_id = subp->phase - 800;
			Write_IO(reference_id);
			subp->phase = 0;
			break;
		}

		//Funzione non riconosciuta!
		return 0;
	}


	return 1;
}


/*
Verifica se la funzione corrente del programma deve essere eseguita nel contesto di una differente procedura

*/
segment("pm_sdram") bool Subprogram_External(SUBPROGRAM_DATA* subp, RunFunction callerFunc) {
	if (subp->phase <= 0)
		return false;
	if ((subp->function & AT_funct) == 0)
		return false;

	//E' definita la varibile di reindirizzamento @
	int id_subprogram = (int)subp->AT_value;

	//Si tratta dello stesso sottoprogramma?
	if (id_subprogram == subp->id)
		return false;

	RunFunction func = Subprogram_GetRunFunction(id_subprogram);

	if (func == NULL)
		return false;

	//Si tratta della stessa procedura?
	if (callerFunc == func)
		return false;

	//Trovata la funzione, eseguo il comando in essa
	func(subp);

	return true;
}

segment("pm_sdram") bool Subprogram_External_GetAbs(SUBPROGRAM_DATA* subp, V9* pos, int* move_assi, GetAbsFunction callerFunc) {
	if (subp->phase <= 0)
		return false;
	if ((subp->function & AT_funct) == 0)
		return false;

	//E' definita la varibile di reindirizzamento @
	int id_subprogram = (int)subp->AT_value;

	//Si tratta dello stesso sottoprogramma?
	if (id_subprogram == subp->id)
		return false;

	GetAbsFunction func = Subprogram_GetAbsFunction(id_subprogram);

	if (func == NULL)
		return false;

	//Si tratta della stessa procedura?
	if (callerFunc == func)
		return false;

	//Trovata la funzione, eseguo il comando in essa
	func(subp, pos, move_assi);

	return true;
}

segment("pm_sdram") int Subprogram_Common_GetAbs(SUBPROGRAM_DATA* subp, V9* pos, int* move_assi) {
	int i;

	switch (subp->phase) {

	case CMD_SKIP:
		//Generico comando da saltare
		subp->phase = 0;
		return 1;

		//Gestisce i comandi logici da Subprogram_Common tanto non modificano niente di significativo
	case CMD_IF:
	case CMD_IFNOT:
	case CMD_ELSE:
	case CMD_ELSEIF:
	case CMD_ELSEIFNOT:
	case CMD_ENDIF:
	case CMD_JMP:
	case CMD_EXIT:
		return Subprogram_Common(subp);

	case CMD_TST:	//-1
		//Effettua il test della variabile indicata per != 0

		if (subp->function & XYZABCVW_funct) {
			double position = 0;

			if ((subp->function & XYZABCVW_funct) == X_funct) {
				position = pos->x;
			}
			else if ((subp->function & XYZABCVW_funct) == Y_funct) {
				position = pos->y;
			}
			else if ((subp->function & XYZABCVW_funct) == Z_funct) {
				position = pos->z;
			}
			else if ((subp->function & XYZABCVW_funct) == A_funct) {
				position = pos->a;
			}
			else if ((subp->function & XYZABCVW_funct) == B_funct) {
				position = pos->b;
			}
			else if ((subp->function & XYZABCVW_funct) == C_funct) {
				position = pos->c;
			}
			else if ((subp->function & XYZABCVW_funct) == V_funct) {
				position = pos->v;
			}
			else if ((subp->function & XYZABCVW_funct) == W_funct) {
				position = pos->w;
			}
			else {
				//Errore
				Subprogram_SetFault(subp);
				return 1;
			}

			Subprogram_SetConditionCode(subp, position);
			subp->phase = 0;
			return 1;
		}
		//else

		//Gestione parametri e registri, passa  a funzione common
		Subprogram_Common(subp);
		subp->phase = 0;
		return 1;

	case CMD_CMP: {	//-8
		//Effettua il test della variabile indicata per differenza del valore: condition_code = VarPos-Var
		double value = 0;
		double position = 0;


		if (subp->function & XYZABCVW_funct) {
			if ((subp->function & XYZABCVW_funct) == X_funct) {
				value = subp->X_value;
				position = pos->x;
			}
			else if ((subp->function & XYZABCVW_funct) == Y_funct) {
				value = subp->Y_value;
				position = pos->y;
			}
			else if ((subp->function & XYZABCVW_funct) == Z_funct) {
				value = subp->Z_value;
				position = pos->z;
			}
			else if ((subp->function & XYZABCVW_funct) == A_funct) {
				value = subp->A_value;
				position = pos->a;
			}
			else if ((subp->function & XYZABCVW_funct) == B_funct) {
				value = subp->B_value;
				position = pos->b;
			}
			else if ((subp->function & XYZABCVW_funct) == C_funct) {
				value = subp->C_value;
				position = pos->c;
			}
			else if ((subp->function & XYZABCVW_funct) == V_funct) {
				value = subp->V_value;
				position = pos->v;
			}
			else if ((subp->function & XYZABCVW_funct) == W_funct) {
				value = subp->W_value;
				position = pos->w;
			}
			else {
				//Errore
				Subprogram_SetFault(subp);
				return 1;
			}
			Subprogram_SetConditionCode(subp, position - value);
			subp->phase = 0;
			return 1;
		}
		//else

		//Gestione parametri e registri, passa  a funzione common
		Subprogram_Common(subp);
		subp->phase = 0;
		return 1;
	}


	case CMD_GETP:
		Subprogram_Common(subp);
		return 1;

	case 410: {
		//Salvataggio posizione assi sottoprogramma: la posizione la cattura da pos (che deve essere inizializzato
		//a vabs)
		bool salva_tutto = (subp->function & (XYZABCVW_funct)) == 0;
		if (salva_tutto || (subp->function & X_funct)) subp->saved_position.x = pos->x;
		if (salva_tutto || (subp->function & Y_funct)) subp->saved_position.y = pos->y;
		if (salva_tutto || (subp->function & Z_funct)) subp->saved_position.z = pos->z;
		if (salva_tutto || (subp->function & A_funct)) subp->saved_position.a = pos->a;
		if (salva_tutto || (subp->function & B_funct)) subp->saved_position.b = pos->b;
		if (salva_tutto || (subp->function & C_funct)) subp->saved_position.c = pos->c;
		if (salva_tutto || (subp->function & V_funct)) subp->saved_position.v = pos->v;
		if (salva_tutto || (subp->function & W_funct)) subp->saved_position.w = pos->w;
		//if(salva_tutto || (subp->function & U_funct)) subp->saved_position.u = pos->u;

		if (!salva_tutto) subp->saved_position.flag |= (subp->function & (XYZABCVW_funct));
		else subp->saved_position.flag |= XYZABCVW_funct;
		subp->phase = 0;
		return 1;
	}

	case 411: {	//Movimento a posizione assi salvata		
		int function_cmd = subp->function & (XYZABCVW_funct);
		if ((function_cmd & subp->saved_position.flag) != function_cmd) {
			Subprogram_SetFault(subp);
			return 1;
		}

		for (i = 0; i < HMA; i++) {
			if (subp->function & (X_funct << i)) {
				*move_assi |= (xmove_c << i);
				(&pos->x)[i] = (&subp->saved_position.x)[i];
			}
		}

		subp->phase = 0;
		return 1;
	}

	case 412: //Movimento rapido asse

		for (i = 0; i < HMA; i++) {
			if (subp->function & (X_funct << i)) {
				if (subp->function & R_funct)
					//Movimento relativo
					(&pos->x)[i] += (&subp->X_value)[i];
				else
					(&pos->x)[i] = (&subp->X_value)[i];
				*move_assi |= (xmove_c << i);
			}
		}
		//Se specificato offset rispetto G54x
		if (subp->function & G_funct) {
			int i = ((int)subp->G_value - 54);
			i = 4 * i + (int)((subp->G_value - (54 + i)) * 10 + 0.5);

			if (i < 20) {
				if (subp->function & X_funct) {
					*move_assi |= X_funct;
					pos->x += G54[i].xpos;
				}
				if (subp->function & Y_funct) {
					*move_assi |= Y_funct;
					pos->y += G54[i].ypos;
				}
				if (subp->function & Z_funct) {
					*move_assi |= Z_funct;
					pos->z += G54[i].zpos;
				}
			}
		}

		subp->phase = 0;
		return 1;

	case 413: {
		switch ((int)(subp->M_value * 1000)) {
		case 413000: //M413 muove a posizione di sicurezza
			if (subp->function & X_funct) {
				*move_assi |= xmove_c;
				pos->x = subp->X_value + safety_position.x;
			}
			if (subp->function & Y_funct) {
				*move_assi |= ymove_c;
				pos->y = subp->Y_value + safety_position.y;
			}
			if (subp->function & Z_funct) {
				*move_assi |= zmove_c;
				pos->z = subp->Z_value + safety_position.z;
			}
			if (subp->function & A_funct) {
				*move_assi |= amove_c;
				pos->a = subp->Z_value + safety_position.a;
			}
			if (subp->function & B_funct) {
				*move_assi |= bmove_c;
				pos->b = subp->Z_value + safety_position.b;
			}
			if (subp->function & C_funct) {
				*move_assi |= cmove_c;
				pos->c = subp->Z_value + safety_position.c;
			}
			if (subp->function & V_funct) {
				*move_assi |= vmove_c;
				pos->v = subp->Z_value + safety_position.v;
			}
			if (subp->function & W_funct) {
				*move_assi |= wmove_c;
				pos->w = subp->Z_value + safety_position.w;
			}
			break;
		case 413100: //M413.1
			break;
		case 413200: //M413.2
			break;
		}
		subp->phase = 0;
		return 1;
	}

	case 440:	// homing su sensore induttivo-GetAbs
	case 441:	// homing su zero encoder-GetAbs
	case 442:	// assi di rotazione in posizione zero-GetAbs
	case 445:	// azzera posizione asse
	case 446:	// movimento finale di offset home e azzeramento asse

		for (i = 0; i < HMA; i++) {
			if (subp->function & (X_funct << i)) {
				(&pos->x)[i] = 0;
				*move_assi |= (xmove_c << i);
			}
		}
		subp->phase = 0;
		break;

	case 799:
		subp->phase = 0;
		if (!(subp->function & D_funct)) {
			return 0;
		}
		Subprogram_GetAbs(subp->D_value, pos, move_assi);
		return 1;

	case 99:
	case 98:
	case 97:
		//Non dovrebbe arrivare qui, cmq meglio gestirlo!

		//Termina il sottoprogramma
		Subprogram_Fine(subp);
		return 1;

	default:
		//Funzione non riconosciuta!
		return 0;
	}

	return 1;
}


segment("pm_sdram") bool Subprogram_CheckValid(int prog) {
	int m = prog - 9001;

	//Verifica il numero sottoprogramma e dimensione
	if (sottoprogrammi[m].numero_sottoprogramma != (prog - 9000) || sottoprogrammi[m].numero_byte == 0)
		return false;

	//Calcola il checksum
	int cksum = 0;
	int i;
	int len = sottoprogrammi[m].numero_byte;
	for (i = 0; i < (len - 1); i++)
		cksum += sottoprogrammi[m].buffer[i];
	if (cksum != sottoprogrammi[m].checksum)
		return false;

	//Verifica che il programma contenga almeno una riga != M99
	SUBPROGRAM_DATA subp = { 0 };

	if (Subprogram_Load(&subp, prog))
		return false;

	int num_com = 0;
	while (Subprogram_GetNextLine(&subp, false)) {
		num_com++;
		if (subp.M_value == 99)
			break;
	}

	return num_com > 1;
}


segment("pm_sdram") int Subprogram_LoadFromString(SUBPROGRAM_DATA* subp, const char* program) {
	Subprogram_Init(subp);
	subp->line_pnt = subp->start_pnt = subp->pnt = program;
	int len = strlen(program);

	if (len == 0) {
		Fault = msg_uninitialized_subp;
		return Fault;
	}

	return 0;
}


segment("pm_sdram") int Subprogram_Load(SUBPROGRAM_DATA* subp, int prog) {

	int m = prog - 9001;

	//verifica il numero sottoprogramma
	if (sottoprogrammi[m].numero_sottoprogramma != (prog - 9000) || sottoprogrammi[m].numero_byte == 0) {
		char num[10];
		snprintf(num, 10, "%d", prog);
		strncpy(msg_testi[msg_uninitialized_subp - 1][lng] + 8, num, 4);;
		Fault = msg_uninitialized_subp;
		return Fault;
	}

	//Calcola il checksum
	int cksum = 0;
	int i;
	int len = sottoprogrammi[m].numero_byte;
	for (i = 0; i < (len - 1); i++)
		cksum += sottoprogrammi[m].buffer[i];
	if (cksum != sottoprogrammi[m].checksum) Fault = msg_prg_corrotto;

	//Verifica che il sottoprogramma non sia in esecuzione
	if (subp->sequenza_attiva || subp->esecuzione_attiva) {
		SetFaultFormat(msg_errore_sottoprogramma_format, 16, "Load#%d %d %d", prog, subp->sequenza_attiva, subp->esecuzione_attiva);
		return Fault;
	}

	Subprogram_Init(subp);

	subp->invia_variazione_riga = true;	//Abilita l'invio delle righe a host
	subp->line_pnt = subp->start_pnt = subp->pnt = (char*)&sottoprogrammi[m].buffer;
	subp->id = prog;
	return 0;
}

segment("pm_sdram") bool Subprogram_EvaluateCondition(SUBPROGRAM_DATA* subp) { //Valuta condition_code e il flag da applicarvi ritornando il risultato

	switch (subp->logic_test) {
	case COND_M1: {
		//Test se allarme
		int alm_flag = (int)subp->D_value;
		if (!(subp->function & C_funct))
			return (subp->alarms_stk & alm_flag) != 0;
		//Se C allora ritorna test condizione di allarme corrente!	
		return (Alarms & alm_flag) != 0;
	}
	case COND_M2: {
		//Test su dati esterni, uguaglianza di tutti i valori
		if (subp->data == NULL) return false;
		int test_function = subp->function & (~M_funct);

		//Verifica se sui dati esterni compaiono tutti i parametri richiesti dal test
		if ((test_function & subp->data->function) != test_function) return false;

		//Verifica che i valori dei parametri coincidano, se il parametro non è inserito viene
		//inizializzato a zero!
		if ((test_function & X_funct) && subp->data->X_value != subp->X_value) return false;
		if ((test_function & Y_funct) && subp->data->Y_value != subp->Y_value) return false;
		if ((test_function & Z_funct) && subp->data->Z_value != subp->Z_value) return false;
		if ((test_function & A_funct) && subp->data->A_value != subp->A_value) return false;
		if ((test_function & B_funct) && subp->data->B_value != subp->B_value) return false;
		if ((test_function & C_funct) && subp->data->C_value != subp->C_value) return false;
		if ((test_function & V_funct) && subp->data->V_value != subp->V_value) return false;
		if ((test_function & W_funct) && subp->data->W_value != subp->W_value) return false;
		if ((test_function & U_funct) && subp->data->U_value != subp->U_value) return false;
		if ((test_function & S_funct) && subp->data->S_value != subp->S_value) return false;
		if ((test_function & F_funct) && subp->data->F_value != subp->F_value) return false;
		if ((test_function & T_funct) && subp->data->T_value != subp->T_value) return false;
		if ((test_function & I_funct) && subp->data->I_value != subp->I_value) return false;
		if ((test_function & J_funct) && subp->data->J_value != subp->J_value) return false;
		if ((test_function & K_funct) && subp->data->K_value != subp->K_value) return false;
		if ((test_function & D_funct) && subp->data->D_value != subp->D_value) return false;
		if ((test_function & H_funct) && subp->data->H_value != subp->H_value) return false;
		if ((test_function & P_funct) && subp->data->P_value != subp->P_value) return false;
		if ((test_function & R_funct) && subp->data->R_value != subp->R_value) return false;
		if ((test_function & Q_funct) && subp->data->Q_value != subp->Q_value) return false;
		if ((test_function & L_funct) && subp->data->L_value != subp->L_value) return false;
		if ((test_function & O_funct) && subp->data->O_value != subp->O_value) return false;
		if ((test_function & E_funct) && subp->data->E_value != subp->E_value) return false;
		return true;
	}

				//Verifica con operatore
	case COND_PASS:
		return true;
	case COND_EQ:
		return subp->condition_code == 0;
	case COND_NE:
		return subp->condition_code != 0;
	case COND_GT:
		return subp->condition_code > 0;
	case COND_GE:
		return subp->condition_code >= 0;
	case COND_LT:
		return subp->condition_code < 0;
	case COND_LE:
		return subp->condition_code <= 0;

	case COND_M540: {
		//Test sw_register
		int reg = -1, mask = 0, value = 0;
		if (subp->function & R_funct) reg = (int)subp->R_value;
		if (subp->function & I_funct) mask = (int)subp->I_value;
		if (subp->function & J_funct) value = (int)subp->J_value;
		if (reg < 0 || reg >= NUM_SW_REGISTER) {
			Subprogram_SetFault(subp);
			return false;
		}
		return (sw_register[reg] & mask) == (value & mask);
	}
	default:
		if (subp->logic_test >= COND_M800) {
			//Chiamata a in-reference
			int reference_id = subp->logic_test - COND_M800;
			return (Read_IO(reference_id));
		}
		break;
	}
	return false;
}


//Inizializzazione delle variabili del sottoprogramma, richiamata da Subprogram_Load e Subprogram_GetNextLine
segment("pm_sdram") void Subprogram_Clear(SUBPROGRAM_DATA* subp) {
	subp->function = subp->logic_test = 0;
	subp->M_value = 0;
	subp->X_value = subp->Y_value = subp->Z_value = subp->A_value = subp->B_value = subp->C_value = subp->D_value = subp->F_value = 0.0;
	subp->G_value = subp->R_value = subp->T_value = subp->S_value = subp->V_value = subp->W_value = subp->U_value = subp->I_value = 0.0;
	subp->J_value = subp->K_value = subp->P_value = subp->H_value = subp->Q_value = subp->L_value = subp->O_value = subp->E_value = 0;
	subp->STR_value[0] = 0;
	subp->flag &= ~(SUBPRG_FLAG_COND_FLAG_OR | SUBPRG_FLAG_COND_FLAG_AND);
}

segment("pm_sdram") void Subprogram_Fault(SUBPROGRAM_DATA* subp) {
	if (Fault) {
		subp->sequenza_attiva = false;
		subp->esecuzione_attiva = false;
	}
	if (subp->flag & SUBPRG_FLAG_LOAD_STATUS_AUTO) {
		//Revoca automaticamente stato di attesa carico
		status &= ~stato_load;
		subp->flag &= ~SUBPRG_FLAG_LOAD_STATUS_AUTO;
	}
}

segment("pm_sdram") void Subprogram_Restart(SUBPROGRAM_DATA* subp) {
	subp->pnt = subp->start_pnt;
	subp->phase = 0;
	subp->line = 0;
}

segment("pm_sdram") void Subprogram_ExecAlarmSection(SUBPROGRAM_DATA* subp) {

	//Ricerca nel sottoprogramma la sezione di Allarme
	subp->pnt = subp->start_pnt;
	subp->old_line = -1;
	subp->M_value = 0;

	//Salva il Fault originale
	int saveFault = Fault;

	if (Subprogram_SeekCmd(subp, 98)) {
		//Se ha trovato la sezione di allarme
		subp->esecuzione_attiva = true;
		subp->alarm_mode = true;
		subp->phase = 0;
		Fault = 0;  //Mascherato

		int ret;
		do {
			if (Check_Allarmi(chk_user, 0))
				break;

			if (subp->invia_variazione_riga && subp->old_line != subp->line) {
				Subprogram_SendLine(subp);
				subp->old_line = subp->line;
			}

			ret = subp->function_ptr(subp);

		} while (ret != 99);
		//Fine gestione sezione di allarme del sottoprogramma
	}

	//Ripristina il Fault precendente
	Fault = saveFault;

	if (Fault) Msg_to_User(Fault, PERMANENT_VIEW, 0);

	subp->alarm_mode = false;
	subp->sequenza_attiva = false;
	subp->esecuzione_attiva = false;
}

segment("pm_sdram") void Subprogram_Alarm(SUBPROGRAM_DATA* subp) {
	if (Fault)
		Subprogram_ExecAlarmSection(subp);
}

segment("pm_sdram") int Subprogram_LoadTime(SUBPROGRAM_DATA* subp) {

	if (!(subp->function & D_funct)) Fault = msg_manca_timeout;
	else {
		SetTimeout(subp->timeout, subp->D_value * msec);
		subp->phase += 1000;
	}
	return Fault;
}

segment("pm_sdram") bool Subprogram_LoadTimeOptional(SUBPROGRAM_DATA* subp) {

	if (!(subp->function & D_funct))
	{
		ClearTimeout(subp->timeout);
	}
	else
	{
		SetTimeout(subp->timeout, subp->D_value * msec);
	}

	subp->phase += 1000;
	return (subp->function & D_funct) != 0;
}

segment("pm_sdram") bool Subprogram_SkipLine(SUBPROGRAM_DATA* subp) {
	const char* pnt = subp->pnt;

	while (*subp->pnt != 0 && *subp->pnt != 0xFF) {

		if (*subp->pnt == ',') {
			//Separatore delle righe
			subp->pnt++;
			subp->line++;
			return true;
		}
		subp->pnt++;
	}
	//Ritorna true se ha avanzato il puntatore altimenti FALSE ==> fine testo programma!
	return pnt != subp->pnt;
}

segment("pm_sdram") bool Subprogram_SeekLine(SUBPROGRAM_DATA* subp, int line_number) {
	//Riparte da capo
	Subprogram_Restart(subp);
	int i = 1;
	while (i < line_number && *subp->pnt != 0 && *subp->pnt != 0xFF) {
		if (*subp->pnt == ',')i++;
		*subp->pnt++;
	}
	if (i != line_number) return false;
	//Riga trovata, riassegna old_line per evitare che venga inviata notifica di variazione del puntatore alla riga precedente
	subp->old_line = subp->line = i - 1;
	return true;
}

segment("pm_sdram") bool Subprogram_SeekCmd(SUBPROGRAM_DATA* subp, float m_value) {
	do {
		if (subp->M_value == m_value)
			return true;

	} while (Subprogram_GetNextLine(subp, true));

	//Comando non trovato!
	return false;
}


segment("pm_sdram") bool Subprogram_GetConditionTest(SUBPROGRAM_DATA* subp) {
	//Ricerca dalla posizione corrente espressioni del tipo ( )*[EZ|NZ|EQ|NE|GT|GE|LT|LE] e setta logic_test, se trovate
	//incrementa il puntatore e ritorna true, altrimenti non ripristina il puntatore e ritorna false	
	const char* pnt = subp->pnt;
	int cmd = 0;

	//Salta gli spazi
	while (*pnt == ' ') pnt++;
	//Verifica la prima lettera
	if (*pnt == 'E' && (*(pnt + 1) == 'Q' || *(pnt + 1) == 'Z')) {
		cmd = COND_EQ;
		pnt += 2;
	}
	else if (*pnt == 'N' && (*(pnt + 1) == 'E' || *(pnt + 1) == 'Z')) {
		cmd = COND_NE;
		pnt += 2;
	}
	else if (*pnt == 'G' && *(pnt + 1) == 'T') {
		cmd = COND_GT;
		pnt += 2;
	}
	else if (*pnt == 'G' && *(pnt + 1) == 'E') {
		cmd = COND_GE;
		pnt += 2;
	}
	else if (*pnt == 'L' && *(pnt + 1) == 'T') {
		cmd = COND_LT;
		pnt += 2;
	}
	else if (*pnt == 'L' && *(pnt + 1) == 'E') {
		cmd = COND_LE;
		pnt += 2;
	}
	else if (*pnt == 'M') {
		//Gestione retrocompatibilita come comandi #IF M1/M2/M3/M540/M541
		int code = (int)Subprogram_GetFloat(&pnt, subp, true);
		switch (code) {
		case 1:
			cmd = COND_M1;
			break;
		case 2:
			cmd = COND_M2;
			break;
		case 3:
			cmd = COND_NE;
			break;
		case 540:
		case 541:
			cmd = COND_M540;
			break;
		default:
			if (code >= 800)
				//Chiamata a in-reference
				cmd = code;
			break;
		}
	}
	subp->logic_test = cmd;	//Imposta comando

	if (cmd == 0)
		return false;

	subp->pnt = pnt;	//Aggiorna il puntatore
	return true;
}


segment("pm_sdram") bool Subprogram_GetNextLine(SUBPROGRAM_DATA* subp, bool set_fault) {
	const char* pnt = subp->pnt;

	Subprogram_Clear(subp);

	subp->line_pnt = subp->pnt;

	while (*subp->pnt != 0 && *subp->pnt != 0xFF) {

		switch (*subp->pnt) {
		case 'X':
			subp->X_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= X_funct;
			break;

		case 'Y':
			subp->Y_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= Y_funct;
			break;

		case 'Z':
			subp->Z_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= Z_funct;
			break;

		case 'A':
			subp->A_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= A_funct;
			break;

		case 'B':
			subp->B_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= B_funct;
			break;

		case 'C':
			subp->C_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= C_funct;
			break;

		case 'V':
			subp->V_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= V_funct;
			break;

		case 'W':
			subp->W_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= W_funct;
			break;

		case 'U':
			subp->U_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= U_funct;
			break;

		case 'I':
			subp->I_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= I_funct;
			break;

		case 'J':
			subp->J_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= J_funct;
			break;

		case 'K':
			subp->K_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= K_funct;
			break;

		case 'D':
			subp->D_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= D_funct;
			break;

		case 'F':
			subp->F_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= F_funct;
			break;

		case 'G':
			subp->G_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= G_funct;
			break;

		case 'P':
			subp->P_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= P_funct;
			break;

		case 'R':
			subp->R_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= R_funct;
			break;

		case 'S':
			subp->S_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= S_funct;
			break;

		case 'T':
			subp->T_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= T_funct;
			break;

		case 'M':
			subp->M_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= M_funct;
			break;

		case 'H':
			subp->H_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= H_funct;
			break;

		case 'Q':
			subp->Q_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= Q_funct;
			break;

		case 'L':
			subp->L_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= L_funct;
			break;

		case 'O':
			subp->O_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= O_funct;
			break;

		case 'E':
			subp->E_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= E_funct;
			break;

		case '@':
			subp->AT_value = Subprogram_GetFloat(&subp->pnt, subp, true);
			subp->function |= AT_funct;
			break;

		case '[': {
			//Variabile specificata da dati esterni
			//Consumo [
			subp->pnt++;
			//Acquisice variabile
			char var = *subp->pnt;
			//Consuma variabile
			if ('A' <= var && var <= 'Z' && subp->data != NULL) {
				subp->pnt++;

				switch (var) {
				case 'X':
					if (subp->data->function & X_funct) {
						subp->X_value = subp->data->X_value;
						subp->function |= X_funct;
					}
					break;
				case 'Y':
					if (subp->data->function & Y_funct) {
						subp->Y_value = subp->data->Y_value;
						subp->function |= Y_funct;
					}
					break;
				case 'Z':
					if (subp->data->function & Z_funct) {
						subp->Z_value = subp->data->Z_value;
						subp->function |= Z_funct;
					}
					break;
				case 'A':
					if (subp->data->function & A_funct) {
						subp->A_value = subp->data->A_value;
						subp->function |= A_funct;
					}
					break;
				case 'B':
					if (subp->data->function & B_funct) {
						subp->B_value = subp->data->B_value;
						subp->function |= B_funct;
					}
					break;
				case 'C':
					if (subp->data->function & C_funct) {
						subp->C_value = subp->data->C_value;
						subp->function |= C_funct;
					}
					break;
				case 'V':
					if (subp->data->function & V_funct) {
						subp->V_value = subp->data->V_value;
						subp->function |= V_funct;
					}
					break;
				case 'W':
					if (subp->data->function & W_funct) {
						subp->W_value = subp->data->W_value;
						subp->function |= W_funct;
					}
					break;
				case 'U':
					if (subp->data->function & U_funct) {
						subp->U_value = subp->data->U_value;
						subp->function |= U_funct;
					}
					break;
				case 'M':
					if (subp->data->function & M_funct) {
						subp->M_value = subp->data->M_value;
						subp->function |= M_funct;
					}
					break;
				case 'F':
					if (subp->data->function & F_funct) {
						subp->F_value = subp->data->F_value;
						subp->function |= F_funct;
					}
					break;
				case 'T':
					if (subp->data->function & T_funct) {
						subp->T_value = subp->data->T_value;
						subp->function |= T_funct;
					}
					break;
				case 'I':
					if (subp->data->function & I_funct) {
						subp->I_value = subp->data->I_value;
						subp->function |= I_funct;
					}
					break;
				case 'J':
					if (subp->data->function & J_funct) {
						subp->J_value = subp->data->J_value;
						subp->function |= J_funct;
					}
					break;
				case 'K':
					if (subp->data->function & K_funct) {
						subp->K_value = subp->data->K_value;
						subp->function |= K_funct;
					}
					break;
				case 'D':
					if (subp->data->function & D_funct) {
						subp->D_value = subp->data->D_value;
						subp->function |= D_funct;
					}
					break;
				case 'H':
					if (subp->data->function & H_funct) {
						subp->H_value = subp->data->H_value;
						subp->function |= H_funct;
					}
					break;
				case 'P':
					if (subp->data->function & P_funct) {
						subp->P_value = subp->data->P_value;
						subp->function |= P_funct;
					}
					break;
				case 'R':
					if (subp->data->function & R_funct) {
						subp->R_value = subp->data->R_value;
						subp->function |= R_funct;
					}
					break;
				case 'S':
					if (subp->data->function & S_funct) {
						subp->S_value = subp->data->S_value;
						subp->function |= S_funct;
					}
					break;
				case 'Q':
					if (subp->data->function & Q_funct) {
						subp->Q_value = subp->data->Q_value;
						subp->function |= Q_funct;
					}
					break;
				case 'L':
					if (subp->data->function & L_funct) {
						subp->L_value = subp->data->L_value;
						subp->function |= L_funct;
					}
					break;
				case 'O':
					if (subp->data->function & O_funct) {
						subp->O_value = subp->data->O_value;
						subp->function |= O_funct;
					}
					break;
				case 'E':
					if (subp->data->function & E_funct) {
						subp->E_value = subp->data->E_value;
						subp->function |= E_funct;
					}
					break;
				default:
					SetFaultFormat(msg_errore_sottoprogramma_format, 16, "[%c] #%d L%d", var, subp->id, subp->line);
				}
			}
			else if (set_fault)
				SetFaultFormat(msg_errore_sottoprogramma_format, 16, "[%c] #%d L%d", var, subp->id, subp->line);

			//Consuma ]
			if (']' == *subp->pnt)subp->pnt++;
			break;
		}

		case '#':
			subp->pnt++;

			//Se arriva qui ==> sta per elaborare comandi di livello 0 (fuori da ogni blocco logico) o interni ad un
			//blocco logico in esecuzione
			if (strpre(subp->pnt, "SENDLINE")) {
				subp->pnt += 8;
				int pos = strfind(subp->pnt, "=", ',');
				if (pos < 0) {
					Subprogram_SetFault(subp);
					return 1;
				}
				subp->pnt += pos; //Ricorda che Subprogram_GetFloat salta autonomamente l'etichetta, in questo caso il carattere '='
				if (Subprogram_GetFloat(&subp->pnt, subp, true))
					//Abilita invio della riga corrente
					subp->invia_variazione_riga = true;
				else
					//Disabilita invio della riga corrente
					subp->invia_variazione_riga = false;

				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				subp->M_value = CMD_SKIP;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "IFNOT")) {
				subp->pnt += 5;
				subp->line_pnt = subp->pnt; 		//Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				Subprogram_GetConditionTest(subp); 	//Verifica la presenza di un operando EQ, NE, GT, ecc
				subp->M_value = CMD_IFNOT;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "IF")) {
				subp->pnt += 2;
				subp->line_pnt = subp->pnt; 		//Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				Subprogram_GetConditionTest(subp);	//Verifica la presenza di un operando EQ, NE, GT, ecc
				subp->M_value = CMD_IF;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "ELSEIFNOT")) {
				subp->pnt += 9;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				Subprogram_GetConditionTest(subp);
				subp->M_value = CMD_ELSEIFNOT;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "ELSEIF")) {
				subp->pnt += 6;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				Subprogram_GetConditionTest(subp);
				subp->M_value = CMD_ELSEIF;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "ELSE")) {
				subp->pnt += 4;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				subp->M_value = CMD_ELSE;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "ENDIF")) {
				subp->pnt += 5;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				subp->M_value = CMD_ENDIF;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "TST")) {
				//Testa valore e imposta condition
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_TST;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "GETP")) {
				//Legge valore di un parametro e lo salva su registro
				subp->pnt += 4;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_GETP;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "SETP")) {
				//Legge valore di un parametro e lo salva su registro
				subp->pnt += 4;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_SETP;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "PTST")) {
				//Testa parametro e imposta condition
				subp->pnt += 4;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_PTST;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "CMP")) {
				//Testa valore e imposta condition
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_CMP;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "RNG")) {
				//Testa variabili in range
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_RNG;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "STS")) {
				//Testa stato macchina
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_STS;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "CLR")) {
				//Clear allarmi e altro
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_CLR;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "AST")) {
				//Testa stato macchina
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				//Imposta M in modo che passi all'elaborazione del dato
				subp->M_value = CMD_AST;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "JMP")) {
				//Jump condizionato o non condizionato
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				if (!Subprogram_GetConditionTest(subp))
					//Se non trova logic test ==> imposta logic PASS (salta non condizionato)
					subp->logic_test = COND_PASS;
				subp->M_value = CMD_JMP;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "EXIT")) {
				//Uscita anticipata
				subp->pnt += 4;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				if (!Subprogram_GetConditionTest(subp))
					//Se non trova logic test ==> imposta logic PASS (uscita non condizionata)
					subp->logic_test = COND_PASS;
				subp->M_value = CMD_EXIT;
				subp->function |= M_funct;
			}
			else if (strpre(subp->pnt, "AND")) {
				//Testa stato macchina
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				subp->flag |= SUBPRG_FLAG_COND_FLAG_AND;
				subp->flag &= ~SUBPRG_FLAG_COND_FLAG_OR;
			}
			else if (strpre(subp->pnt, "OR")) {
				//Testa stato macchina
				subp->pnt += 2;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				subp->flag |= SUBPRG_FLAG_COND_FLAG_OR;
				subp->flag &= ~SUBPRG_FLAG_COND_FLAG_AND;
			}
			else if (strpre(subp->pnt, "CLR")) {
				//Pulisce il flag delle opzioni AND/OR
				subp->pnt += 3;
				subp->line_pnt = subp->pnt; //Reinizializza puntatore di inizio riga in modo che salti il testo del comando!
				subp->flag &= ~(SUBPRG_FLAG_COND_FLAG_OR | SUBPRG_FLAG_COND_FLAG_AND);
			}
			else if (((*subp->pnt) == 'R' || (*subp->pnt) == 'r') && '0' <= *(subp->pnt + 1) && *(subp->pnt + 1) <= '9') {
				//Assegnazione espressione a registro	
				float* reg = GetRegister(subp, Subprogram_GetFloat(&subp->pnt, subp, true));
				if (!reg || *subp->pnt != '=') {
					if (!Fault) {
						Fault = msg_funz_indisponibile;
						WriteHostMessage("\\war=Erroe evaluating expression: subprogram %d, line %d\r", subp->id, subp->line);
					}
					return false;
				}

				subp->pnt++; //Salta "="
				if (!Subprogram_EvalExpression(&subp->pnt, subp, reg)) {
					if (!Fault) Fault = msg_funz_indisponibile;
					WriteHostMessage("\\war=Erroe evaluating expression: subprogram %d, line %d\r", subp->id, subp->line);
					return false;
				}

				subp->M_value = CMD_SKIP;
				subp->function |= M_funct;

				while (*subp->pnt != ',' && *subp->pnt != 0xff && *subp->pnt != 0)
					subp->pnt++;
			}
			else if (((*subp->pnt) == 'P' || (*subp->pnt) == 'p') && '0' <= *(subp->pnt + 1) && *(subp->pnt + 1) <= '9' && *(subp->pnt + 2) == '=') {
				//Assegnazione espressione a parametro personalizzato	
				int target_index = (int)Subprogram_GetFloat(&subp->pnt, subp, true);

				if (target_index < 0 || target_index >= NUM_CUSTOM_PAR) {
					if (!Fault) WriteHostMessage("\\war=Parameter index=%d out of range: subprogram %d, line %d\r", target_index, subp->id, subp->line);
					Fault = msg_funz_indisponibile;
					return false;
				}

				subp->pnt++; //Salta "="
				if (!Subprogram_EvalExpression(&subp->pnt, subp, &custom_par[target_index].value)) {
					if (!Fault) WriteHostMessage("\\war=Error evaluating expression: subprogram %d, line %d\r", subp->id, subp->line);
					Fault = msg_funz_indisponibile;
					return false;
				}

				subp->M_value = CMD_SKIP;
				subp->function |= M_funct;

				while (*subp->pnt != ',' && *subp->pnt != 0xff && *subp->pnt != 0)
					subp->pnt++;
			}
			break;

		case '(':
			//Commento, lo salta
			subp->pnt++;
			while (*subp->pnt != ')' && *subp->pnt != ',' && *subp->pnt != 0xff && *subp->pnt != 0)
				subp->pnt++;

			//Skip del comando solo se commento posto prima del comando stesso!!
			if ((subp->function & M_funct) == 0) {
				subp->M_value = CMD_SKIP;
				subp->function |= M_funct;
			}
			break;

		case '"':
		case '\'': {
			//Testo stringa
			subp->pnt++;
			int i = 0;
			memset(subp->STR_value, 0, SIZE_STR_VALUE);
			while (*subp->pnt != '"' && *subp->pnt != '\'' && *subp->pnt != ',' && *subp->pnt != 0xff) {
				if (i < SIZE_STR_VALUE - 1) subp->STR_value[i++] = *subp->pnt;
				subp->pnt++;
			}

			if (*subp->pnt == '"' || *subp->pnt == '\'') subp->pnt++;

			subp->function |= STR_funct;
			break;
		}

		case ',':
			//Separatore delle righe
			subp->pnt++;
			subp->line++;
			return true;

		default:
			subp->pnt++;
			break;
		}
	}
	//Ritorna true se ha avanzato il puntatore altimenti FALSE ==> fine testo programma!
	return pnt != subp->pnt;
}




segment("pm_sdram") bool Subprogram_GetAuxData(const char** pnt, SUBP_AUX_DATA* data, float* out_val) {
	if (**pnt != '[')
		return false;
	if (data == NULL)
		return false;


	//Variabile specificata da dati esterni
	//Consumo [
	(*pnt)++;
	//Acquisice variabile
	char var = **pnt;
	//Consuma variabile
	if ('A' <= var && var <= 'Z') {
		(*pnt)++;

		switch (var) {
		case 'X':
			if (data->function & X_funct) *out_val = data->X_value;
			break;
		case 'Y':
			if (data->function & Y_funct) *out_val = data->Y_value;
			break;
		case 'Z':
			if (data->function & Z_funct) *out_val = data->Z_value;
			break;
		case 'A':
			if (data->function & A_funct) *out_val = data->A_value;
			break;
		case 'B':
			if (data->function & B_funct) *out_val = data->B_value;
			break;
		case 'C':
			if (data->function & C_funct) *out_val = data->C_value;
			break;
		case 'V':
			if (data->function & V_funct) *out_val = data->V_value;
			break;
		case 'W':
			if (data->function & W_funct) *out_val = data->W_value;
			break;
		case 'U':
			if (data->function & U_funct) *out_val = data->U_value;
			break;
		case 'S':
			if (data->function & S_funct) *out_val = data->S_value;
			break;
		case 'M':
			if (data->function & M_funct) *out_val = data->M_value;
			break;
		case 'F':
			if (data->function & F_funct) *out_val = data->F_value;
			break;
		case 'T':
			if (data->function & T_funct) *out_val = data->T_value;
			break;
		case 'I':
			if (data->function & I_funct) *out_val = data->I_value;
			break;
		case 'J':
			if (data->function & J_funct) *out_val = data->J_value;
			break;
		case 'K':
			if (data->function & K_funct) *out_val = data->K_value;
			break;
		case 'D':
			if (data->function & D_funct) *out_val = data->D_value;
			break;
		case 'H':
			if (data->function & H_funct) *out_val = data->H_value;
			break;
		case 'P':
			if (data->function & P_funct) *out_val = data->P_value;
			break;
		case 'R':
			if (data->function & R_funct) *out_val = data->R_value;
			break;
		case 'Q':
			if (data->function & Q_funct) *out_val = data->Q_value;
			break;
		case 'L':
			if (data->function & L_funct) *out_val = data->L_value;
			break;
		case 'O':
			if (data->function & O_funct) *out_val = data->O_value;
			break;
		case 'E':
			if (data->function & E_funct) *out_val = data->E_value;
			break;
		default:
			return false;
		}
	}
	else
		return false;

	//Consuma ]
	if (']' != **pnt)
		return false;

	(*pnt)++;
	return true;
}


segment("pm_sdram") int Subprogram_GetLine(SUBPROGRAM_DATA* subp) {

	Subprogram_GetNextLine(subp, true);

	subp->phase = (int)subp->M_value;

	//Se non c'è un comando valido ==> ERRORE! (NB anche i commenti generano comandi validi)
	if ((subp->function & M_funct) == 0) {
		Subprogram_SetFault(subp);
		Subprogram_Fault(subp);
		return Fault;
	}

	if (subp->M_value == 99 || subp->M_value == 98 || subp->M_value == 97) {
		if (*subp->pnt == ',') subp->pnt++;
		subp->iterations++;
		//Termina il sottoprogramma
		Subprogram_Fine(subp);
		return 99;
	}

	return 0;
}



//Ritorna 1 se stringa2 è prefisso di stringa1, altrimenti 0
segment("pm_sdram") int	strpre(const char* stringa1, const  char* stringa2) {
	while (*stringa1 != 0 && *stringa2 != 0 && *stringa1 == *stringa2) {
		stringa1++;
		stringa2++;
	}
	return *stringa2 == 0;
}


//Ritorna l'indice in cui il la stringa to_find è individuata (a partire dal primo carattere), ricerca fino al carattere terminator o \0.
//Ritorna -1 se non trovato
segment("pm_sdram") int	strfind(const char* str, const char* to_find, char terminator) {
	int str_index = 0;
	int match_index = 0;

	while (str[str_index] != 0 && str[str_index] != terminator) {
		match_index = 0;

		while (str[str_index + match_index] != 0 && str[str_index + match_index] != terminator && to_find[match_index] != 0 && str[str_index + match_index] == to_find[match_index])
			match_index++;

		if (match_index > 0 && to_find[match_index] == 0) {
			//Fine del patter di match ==> Trovata!
			return str_index;
		}
		str_index++;
	}
	return -1;
}


segment("pm_sdram") bool Subprogram_EvalExpression(const char** pnt, SUBPROGRAM_DATA* subp, float* result) {
	//Per il momento valuta espressioni tra registri:
	//- con operatore + e -, es. R1+R2, R1-R2
	//- con assegnazione di registri e parametri perosnalizzati, es =R1, =P1
	//- con assegnazione di valori da dati ausiliari, es =[V]

	if (result == NULL) return false;

	float res = 0;
	float val1 = 0;
	float val2 = 0;
	char op = 0;

	//Valore 1
	if ((*pnt)[0] == 'R' || (*pnt)[0] == 'r') {
		float* reg = GetRegister(subp, Subprogram_GetFloat(pnt, subp, true));
		if (!reg) return false;
		val1 = *reg;
	}
	else if ((*pnt)[0] == 'P' || (*pnt)[0] == 'p') {
		//Parametro personalizzato		
		int index = (int)Subprogram_GetFloat(pnt, subp, true);
		if (index < 0 || index >= NUM_CUSTOM_PAR) {
			//Errore
			Subprogram_SetFault(subp);
			return false;
		}
		val1 = custom_par[index].value;
	}
	else if ((*pnt)[0] == '[') {
		val1 = 0;
		if (!Subprogram_GetAuxData(pnt, subp->data, &val1)) {
			//Errore
			Subprogram_SetFault(subp);
			return false;
		}
	}
	else if ('0' <= (*pnt)[0] && (*pnt)[0] <= '9') {
		//Valore specificato
		val1 = Subprogram_GetFloat(pnt, subp, false);
	}
	else
		return false;


	//Assegnazione senza operatore?
	if ((*pnt)[0] == ',' || (*pnt)[0] == 0) {
		*result = val1;
		return true;
	}

	//Operazione
	op = *((*pnt)++);

	//Valore 2
	if ((*pnt)[0] == 'R' || (*pnt)[0] == 'r') {
		float* reg = GetRegister(subp, Subprogram_GetFloat(pnt, subp, true));
		if (!reg) return false;
		val2 = *reg;
	}
	else
		return false;

	switch (op) {
	case '+':
		res = val1 + val2;
		break;
	case '-':
		res = val1 - val2;
		break;
	default:
		return false;
	}
	*result = res;
	return true;
}

segment("pm_sdram") float Subprogram_GetFloat(const char** pnt, SUBPROGRAM_DATA* subp, bool skip_label) {
	char c, buf[20];
	int i = 0;
	float value = 0;

	//Salta l'etichetta
	if (skip_label)
		(*pnt)++;
	c = **pnt;

	if (c != '[') {

		bool hexMode = false;

		if (c == '$') {
			//Il simbolo $ inizia un numero in esadecimale, salto il simbolo e procedo
			hexMode = true;
			(*pnt)++;
			c = **pnt;
		}

		//Standard, valore numerico specificato di seguito alla variabile
		while (hexMode == false && c == '.' ||
			(i == 0 && c == '-') ||
			(c >= '0' && c <= '9') ||
			hexMode && (c >= 'A' && c <= 'F') ||
			hexMode && (c >= 'a' && c <= 'f')) {

			buf[i] = c;
			i++;
			(*pnt)++;
			c = **pnt;
		}
		buf[i] = 0;

		if (hexMode) {
			unsigned int ivalue = strtoul(buf, NULL, 16);
			value = ivalue;
		}
		else
			value = (float)atof(buf);
	}
	else {
		//(*pnt) punta a'['
		if ((*pnt)[1] == 'P' && (*pnt)[2] != ']') {
			//Variabile assegnata da parametro esterno, es X[P1]
			(*pnt)++;	//Consuma '['
			int index = (int)Subprogram_GetFloat(pnt, subp, true);
			if (index < 0 || index >= NUM_CUSTOM_PAR) {
				//Errore
				Subprogram_SetFault(subp);
				return 0;
			}
			//Ora dovrebbe puntare a ']'
			if ((*pnt)[0] == ']')
				//Consuma ]
				(*pnt)++;

			value = custom_par[index].value;
		}
		else if (subp != NULL && subp->data != NULL && (*pnt)[2] == ']') {
			//Valore specificato da dati esterni, es. X[A]

		//Consuma [
			(*pnt)++;
			//Prende valore
			c = **pnt;
			//Consuma valore
			(*pnt)++;

			int func = 0;
			switch (c) {
			case 'X':
				value = subp->data->X_value;
				func = X_funct;
				break;
			case 'Y':
				value = subp->data->Y_value;
				func = Y_funct;
				break;
			case 'Z':
				value = subp->data->Z_value;
				func = Z_funct;
				break;
			case 'A':
				value = subp->data->A_value;
				func = A_funct;
				break;
			case 'B':
				value = subp->data->B_value;
				func = B_funct;
				break;
			case 'C':
				value = subp->data->C_value;
				func = C_funct;
				break;
			case 'V':
				value = subp->data->V_value;
				func = V_funct;
				break;
			case 'W':
				value = subp->data->W_value;
				func = W_funct;
				break;
			case 'U':
				value = subp->data->U_value;
				func = U_funct;
				break;
			case 'S':
				value = subp->data->S_value;
				func = S_funct;
				break;
			case 'F':
				value = subp->data->F_value;
				func = F_funct;
				break;
			case 'M':
				value = subp->data->M_value;
				func = M_funct;
				break;
			case 'T':
				value = subp->data->T_value;
				func = T_funct;
				break;
			case 'I':
				value = subp->data->I_value;
				func = I_funct;
				break;
			case 'J':
				value = subp->data->J_value;
				func = J_funct;
				break;
			case 'K':
				value = subp->data->K_value;
				func = K_funct;
				break;
			case 'D':
				value = subp->data->D_value;
				func = D_funct;
				break;
			case 'H':
				value = subp->data->H_value;
				func = H_funct;
				break;
			case 'P':
				value = subp->data->P_value;
				func = P_funct;
				break;
			case 'R':
				value = subp->data->R_value;
				func = R_funct;
				break;
			case 'Q':
				value = subp->data->Q_value;
				func = Q_funct;
				break;
			case 'L':
				value = subp->data->L_value;
				func = L_funct;
				break;
			case 'O':
				value = subp->data->O_value;
				func = O_funct;
				break;
			case 'E':
				value = subp->data->E_value;
				func = E_funct;
				break;
			}
			//Consuma ]
			(*pnt)++;
			if (!(subp->data->function & func)) value = 0;
		}
		else if (((*pnt)[1] == 'R' || (*pnt)[1] == 'r') && '0' <= (*pnt)[2] && (*pnt)[2] <= '9') {
			//Valore specificato da registro R0-R9 es X[R0]

			(*pnt)++;	//Consuma '['
			//Legge indice registro (il puntatore deve puntare all'etichetta poichè viene pre-incrementato da GetFloat)
			float* reg = GetRegister(subp, Subprogram_GetFloat(pnt, subp, true));

			//Ora dovrebbe puntare a ']'
			if ((*pnt)[0] == ']')
				//Consuma ]
				(*pnt)++;

			if (reg)
				value = *reg;
		}
	}
	return value;
}

segment("pm_sdram") bool GetIntPair(const char* pnt, int ilabel, int* val1, int* val2) {
	float fval1, fval2;
	if (!GetFloatPair(pnt, ilabel, &fval1, &fval2)) return false;
	*val1 = (int)fval1;
	*val2 = (int)fval2;
	return true;
}

segment("pm_sdram") bool GetFloatPair(const char* pnt, int ilabel, float* val1, float* val2) {
	char label = (char)ilabel;
	if (ilabel < HMA)
		label = Vx[ilabel].Sa;

	while (*pnt != 0 && *pnt != ',' && *pnt != 0xff) {

		if (*pnt == label) {
			*val1 = Subprogram_GetFloat(&pnt, NULL, true);
			//Cerca il ;
			if (*pnt != ';') return false;
			*val2 = Subprogram_GetFloat(&pnt, NULL, true);
			return true;
		}
		pnt++;
	}
	return false;
}



segment("pm_sdram") int Subprogram_GetAbs(int id_subprogram, V9* out_pos, int* out_move_assi) {
	V9 pos = vabs;
	int move_assi = 0;
	SUBPROGRAM_DATA subp = { 0 };

	//Carica il sottoprogramma
	if (Subprogram_Load(&subp, id_subprogram)) return Fault;

	if (out_pos) pos = *out_pos;
	if (out_move_assi) move_assi = *out_move_assi;

	//Carica la funzione
	GetAbsFunction funct = Subprogram_GetAbsFunction(id_subprogram);
	if (funct == NULL) return Fault;

	int ret = 0;

	//Attiva esecuzione normale
	subp.esecuzione_attiva = true;

	do {
		ret = funct(&subp, &pos, &move_assi);

	} while (ret != 99);

	if (out_pos || out_move_assi) {
		if (out_pos) *out_pos = pos;
		if (out_move_assi) *out_move_assi = move_assi;
	}
	else {
		// aggiorna pos. assolute
		SetPosAbs9(move_assi, &pos);
		UpdatePosIso(move_assi);
	}

	return 0;
}

segment("pm_sdram") int Subprogram_GetAbsFromString(int id_subprogram, const char* program, V9* out_pos, int* out_move_assi) {
	V9 pos = vabs;
	int move_assi = 0;
	SUBPROGRAM_DATA subp = { 0 };

	//Carica il sottoprogramma
	if (Subprogram_LoadFromString(&subp, program)) return Fault;

	if (out_pos) pos = *out_pos;
	if (out_move_assi) move_assi = *out_move_assi;

	//Carica la funzione
	GetAbsFunction funct = Subprogram_GetAbsFunction(id_subprogram);
	if (funct == NULL) return Fault;

	int ret = 0;

	//Attiva esecuzione normale
	subp.esecuzione_attiva = true;

	do {
		ret = funct(&subp, &pos, &move_assi);

	} while (ret != 99);

	if (out_pos || out_move_assi) {
		if (out_pos) *out_pos = pos;
		if (out_move_assi) *out_move_assi = move_assi;
	}
	else {
		// aggiorna pos. assolute
		SetPosAbs9(move_assi, &pos);
		UpdatePosIso(move_assi);
	}

	return 0;
}


segment("pm_sdram") void SetPosAssiData(POS_ASSI_DATA* dst_data, const SUBPROGRAM_DATA* src_subp) {
	dst_data->function = (src_subp->function & (XYZABCVW_funct | F_funct));
	dst_data->X_value = src_subp->X_value;
	dst_data->Y_value = src_subp->Y_value;
	dst_data->Z_value = src_subp->Z_value;
	dst_data->A_value = src_subp->A_value;
	dst_data->B_value = src_subp->B_value;
	dst_data->C_value = src_subp->C_value;
	dst_data->V_value = src_subp->V_value;
	dst_data->W_value = src_subp->W_value;
	dst_data->F_value = src_subp->F_value;
}

segment("pm_sdram") void Subprogram_SetConditionCode(SUBPROGRAM_DATA* subp, int value) {

	if ((subp->flag & (SUBPRG_FLAG_COND_FLAG_OR | SUBPRG_FLAG_COND_FLAG_AND)) == 0)
		subp->condition_code = value;
	else if (subp->flag & SUBPRG_FLAG_COND_FLAG_AND)
		//AND
		subp->condition_code &= value;
	else
		//OR
		subp->condition_code |= value;
}

