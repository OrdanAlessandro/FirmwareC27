//-------------------------------------------
//-											-
//-				ACCESSORI					-
//-											-
//-------------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "Bolina.h"
#include "RxTx.h"
#include "Reference.h"
#include "Flash(H2).h"

//-------------------------------------------


#include "AC_Preset.c"
#include "AC_Spindle.c"
#include "AC_Lastra.c"
#include "AC_cambio_ut.c"
#include "AC_probe.c"
#include "AC_diamantatrice.c"
#include "AC_lama.c"
#include "AC_carica_lastra.c"
#include "AC_cambio_anelli.c"
#include "AC_Satinatrice.c"
#include "AC_Custom_tool.c"
#include "AC_pompa_vuoto.c"
#include "AC_iF25.c"
#include "AC_Probe3D.c"


segment("pm_sdram") bool ToggleVar(int *prec_val,int nuovo_val){
	if(*prec_val==nuovo_val)
		//Il valore non è cambiato
		return false;
	//Il valore è cambiato!
	*prec_val = nuovo_val;
	//Ritorna lo stato logico del nuovo valore
	return nuovo_val!=0;
}


segment("pm_sdram") int CheckTermineAvvitatura(POS_ASSI_DATA *data){
	int termine = !GET_AVVITATORE_ATTIVO;
	return termine;
}


segment("pm_sdram") void GestioneAccessori(void){
	
	if(csl == CSL_F25)
		Lux_iF25();
	
	if(acs & Pompa_vuoto){
		
		
		if(!(flv & flv_pompa_automatica)){
		
			//Pompa a vuoto presente
		
			//------------- Controllo input ==> modifica flag apertura canali vuoto -------------
	
			//Controlla gli input solo se non sono in emergenza
			if(!CHK_PULSANTE_EMERGENZA){
				//Gli input di controllo vuoto in realtà si intendono come controllo dei canali, i quali poi possono essere
				//controlli di vuoto o pressione in base alla propria configurazione!
				if(CHK_REQ_VUOTO){
					//Ripristina i canali, aprendo quelli abilitati senza cambiarne la tipologia
					RipristinoCanali();
				}
				else if(DEFINED_GET_TOGGLE_REQ_VUOTO){
					static int prec_val=-1;

					if(ToggleVar(&prec_val,GET_TOGGLE_REQ_VUOTO)){
						//Toggle attivo: agisce sui canali abilitati effettuando toggle
						//se entrambi i canali sono attivi ==> effettua il toggle del primo e ne copia lo stato sul secondo
						ToggleAperturaCanali(flv);
					}
				}
			}
			
			//------------- Controllo flag apertura canali ==> comando output -------------
	
			if(fcv & fcv_canale1_aperto){
				//Canale 1 aperto!
				if(flv & flv_pressione_ch1){
					//Apre valvola pressione, chiude valvola del vuoto
					VALVOLA_PRESSIONE1_ON;
					VALVOLA_VUOTO1_OFF;
				}
				else{
					//Apre valvola del vuoto, chiude valvola pressione	
					VALVOLA_VUOTO1_ON;
					VALVOLA_PRESSIONE1_OFF;
				}
			}
			else{
				//Canale 1 chiuso, chiude tutte le valvole
				VALVOLA_VUOTO1_OFF;
				VALVOLA_PRESSIONE1_OFF;
			}
			if(fcv & fcv_canale2_aperto){
				//Canale 2 aperto!
				if(flv & flv_pressione_ch2){
					//Apre valvola pressione, chiude valvola del vuoto
					VALVOLA_PRESSIONE2_ON;
					VALVOLA_VUOTO2_OFF;
				}
				else{
					//Apre valvola del vuoto, chiude valvola pressione	
					VALVOLA_VUOTO2_ON;
					VALVOLA_PRESSIONE2_OFF;
				}
			}
			else{
				//Canale 2 chiuso, chiude tutte le valvole
				VALVOLA_VUOTO2_OFF;
				VALVOLA_PRESSIONE2_OFF;
			}
	
			//------------- Gestione cambio di stato del controllo	-------------
	
			switch(stato_ControlloVuoto){
			case SCV_RIPRISTINO:
				//Maschera controllo soglia allarme per 3 secondi
				SetTimeout(time_Vacuum,3 * sec);
				//Passa allo stato attivo
				stato_ControlloVuoto = SCV_ATTIVO;
				break;
		
			case SCV_ATTIVO:
				//Controllo della soglia di allarme, solo al termine del timeout da ripristino o in caso di emergenza	
				if(TimeoutExpired(time_Vacuum) || CHK_PULSANTE_EMERGENZA) {
					if(CHK_ALM_VUOTO || CHK_SOGLIA2_VUOTO || CHK_PULSANTE_EMERGENZA){
						//Se vado sotto la soglia ==> Allarme
						stato_ControlloVuoto = SCV_INIT_ALLARME;
						break;
					}
				}
				//Controllo flag canali
				if( (fcv & (fcv_canale1_aperto|fcv_canale2_aperto)) == 0){
					//Entrambi i canali sono chiusi ==> passa allo stato non attivo
					stato_ControlloVuoto = SCV_DISATTIVO;
					break;
				}
				break;
	
			case SCV_DISATTIVO:
				//Controllo flag canali
				if( (fcv & (fcv_canale1_aperto|fcv_canale2_aperto)) != 0){
					//Almeno un canale è aperto ==> passa allo stato ripristino
					stato_ControlloVuoto = SCV_RIPRISTINO;
					break;
				}
				//Se l'opzione di allarme su canali chiusi è abilitata ==> passa allo stato di allarme
				if(!(flv & flv_no_allarme_su_off)){
					stato_ControlloVuoto = SCV_ALLARME;
					break;
				}
				break;
		
			case SCV_INIT_ALLARME:
				//Forza chiusura canali
				fcv &= ~(fcv_canale1_aperto|fcv_canale2_aperto);
				stato_ControlloVuoto = SCV_ALLARME;
				break;
		
			case SCV_ALLARME:
				//Setta flag di allarme in controllo allarmi
				//Controllo flag canali
				if( (fcv & (fcv_canale1_aperto|fcv_canale2_aperto)) != 0){
					//Almeno un canale è aperto ==> passa allo stato ripristino
					stato_ControlloVuoto = SCV_RIPRISTINO;
					break;
				}
				break;
			}
			
			//------------- Gestione accensione/spegnimento della pompa	-------------
	
			switch(stato_ControlloVuoto){
			case SCV_RIPRISTINO:
			case SCV_ATTIVO:
			default:
				//Controllo soglie di accensione/spegnimento
				if(DEFINED_CHK_SOGLIA1_VUOTO){
					if(CHK_SOGLIA1_VUOTO)
						POMPA_VUOTO_ON;
					else
						POMPA_VUOTO_OFF;	
				}
				break;
	
			case SCV_DISATTIVO:
			case SCV_INIT_ALLARME:
			case SCV_ALLARME:
				//Se pulsante di eme o flag spegnimento pompa o pompa senza valvola ==> pompa OFF
				if(CHK_PULSANTE_EMERGENZA || (flv & flv_spegni_pompa_su_off) || (flv & flv_no_valvola))
					POMPA_VUOTO_OFF;
				else{
					//Oppure mantiene il controllo soglie di accensione/spegnimento
					if(DEFINED_CHK_SOGLIA1_VUOTO){
						if(CHK_SOGLIA1_VUOTO)
							POMPA_VUOTO_ON;
						else
							POMPA_VUOTO_OFF;	
					}
					break;
				}
			}
		}
	}
	else if(flv & flv_mod_morsa){
		//In assenza dell'accessorio pompa predispone il funzionamento come controllo morse
		VALVOLA_VUOTO1_OFF;
		VALVOLA_VUOTO2_OFF;
		POMPA_VUOTO_OFF;
		
		static int prec_val=-1;
		//Il segnale toggle vuoto viene utilizzato per effettuare il toggle delle morse
		if(ToggleVar(&prec_val,GET_TOGGLE_REQ_VUOTO)){
			//Richiesta toggle vuoto, verifico lo stato della valvola 1 e le inverto entrambe
			if(!CHECK_VALVOLA_PRESSIONE1_ON){
				VALVOLA_PRESSIONE1_ON;
				VALVOLA_PRESSIONE2_OFF;
			}
			else{
				VALVOLA_PRESSIONE2_ON;
				VALVOLA_PRESSIONE1_OFF;
			}
		}
	}


// --- CONTROLLO MORSETTE AUTOMATICHE

	if(DEFINED_GET_APRI_MORSETTA1){
		if(GET_APRI_MORSETTA1)
			MORSETTA1_APRI;
		else
			MORSETTA1_CHIUDI;
	}
	else if(DEFINED_GET_TOGGLE_MORSETTA1){
		static int prec_val=-1;
		int val = GET_TOGGLE_MORSETTA1;
		if(prec_val!=val){
			prec_val=val;
			//toggle
			if(val){
				if(CHECK_MORSETTA1_APERTA) MORSETTA1_CHIUDI;
				else MORSETTA1_APRI;
			}
		}
	}
	if(DEFINED_GET_APRI_MORSETTA2){
		if(GET_APRI_MORSETTA2)
			MORSETTA2_APRI;
		else
			MORSETTA2_CHIUDI;
	}
	else if(DEFINED_GET_TOGGLE_MORSETTA2){
		static int prec_val=-1;
		int val = GET_TOGGLE_MORSETTA2;
		if(prec_val!=val){
			prec_val=val;
			//toggle
			if(val){
				if(CHECK_MORSETTA2_APERTA) MORSETTA2_CHIUDI;
				else MORSETTA2_APRI;
			}
		}
	}
	if(DEFINED_GET_APRI_MORSETTA3){
		if(GET_APRI_MORSETTA3)
			MORSETTA3_APRI;
		else
			MORSETTA3_CHIUDI;
	}
	else if(DEFINED_GET_TOGGLE_MORSETTA3){
		static int prec_val=-1;
		int val = GET_TOGGLE_MORSETTA3;
		if(prec_val!=val){
			prec_val=val;
			//toggle
			if(val){
				if(CHECK_MORSETTA3_APERTA) MORSETTA3_CHIUDI;
				else MORSETTA3_APRI;
			}
		}
	}
	if(DEFINED_GET_APRI_MORSETTA4){
		if(GET_APRI_MORSETTA4)
			MORSETTA4_APRI;
		else
			MORSETTA4_CHIUDI;
	}
	else if(DEFINED_GET_TOGGLE_MORSETTA4){
		static int prec_val=-1;
		int val = GET_TOGGLE_MORSETTA4;
		if(prec_val!=val){
			prec_val=val;
			//toggle
			if(val){
				if(CHECK_MORSETTA4_APERTA) MORSETTA4_CHIUDI;
				else MORSETTA4_APRI;
			}
		}
	}

// --- CONTROLLO PEDALE (pinza anelli / bypass pedale YUMI verso PLC)
	
	if(csl != CSL_F25){
		if(	stato_Pedale == -1)
			stato_Pedale = GET_PEDALE;
		else {
			int in_pedale = GET_PEDALE;				// lettura
			if(in_pedale != stato_Pedale) {			// se lettura = stato esce
				if(!in_pedale)
					CA_PINZA_ANELLI_TOGGLE;	// se lettura = 0 cambia pinza anelli
				if((acs & Caricatore_Yumi)!=0 && YUMI_GET_PRESENZA){
					//Vincolo il bypass pedale solo al cambio di stato dell'ingresso
					if(in_pedale) 
						BYPASS_PEDALE_ON;
					else
						BYPASS_PEDALE_OFF;	
				}
				stato_Pedale = in_pedale;				// stato = lettura
			}
		}
	}
	
	
// --- CONTROLLO YUMI
	
	if((acs & Caricatore_Yumi)!=0 && YUMI_GET_PRESENZA){
		
		//Produce in uscita l'AND tra le condizioni "cn pronto" e "plc pronto"
		if(!CHK_CONSENSO_PLC && consenso_CN)
			YUMI_CARICAMENTO_CONSENTITO_ON;
		else
			YUMI_CARICAMENTO_CONSENTITO_OFF;
			
		float posizione = Vx[Aa].Cpos * Vx[Aa].Fix;
		
		if(fabs(posizione) <0.001){
			//MORSA 1 in posizione esterna
			YUMI_MORSA1_PRESENTE;
			
			//Controllo morsa da Yumi
			if(DEFINED_YUMI_CMD_MORSA1_APRI){
				if(YUMI_CMD_MORSA1_APRI) 
					BYPASS_PEDALE_ON;
				else
					BYPASS_PEDALE_OFF;
			}
		}
		else{
			//MORSA 2 in posizione esterna
			YUMI_MORSA2_PRESENTE;
			
			//Controllo morsa da Yumi
			if(DEFINED_YUMI_CMD_MORSA2_APRI){
				if(YUMI_CMD_MORSA2_APRI) 
					BYPASS_PEDALE_ON;
				else
					BYPASS_PEDALE_OFF;
			}
		}
			
		// BYPASS SEGNALE BARRIERE
			
		if(YUMI_CHK_ALLARME)
			Alarms |= Alm_robot;
		else
			Alarms &= ~Alm_robot;
			
		if(DEFINED_GET_BARRIERE_INTRUSE){
			if(GET_BARRIERE_INTRUSE) 
				BYPASS_BARRIERE_INTRUSE_ON;
			else
				BYPASS_BARRIERE_INTRUSE_OFF;
		}	
	}
	
// --- CONTROLLO POSIZIONE DI SICUREZZA
	if(DEFINED_SAFETY_POSITION_REACHED_ON){
		bool inPosition = true;
		bool checked = false;
		
		if(checkSafetyPosition && (safety_position.flag & flag_safety_position_enabled)){
			V9 curPosition;
			int i;
			V9_GetPosAssi(&curPosition,XYZABCVW_funct);
		
			for(i=0;i<HMA;i++){
				int flagAxis = (X_funct<<i);
				//Se asse non presente non testa posizione
				if(!(Vx[i].Pa & pa_presenza)) continue;
				//Se posizione non utilizzata non la testa
				if(!(safety_position.flag & flagAxis)) continue;
				//Imposta check valido
				checked = true;
				//Posizione corrente
				float curPositionAxis = ((float*)&curPosition.x)[i];
				//Posizione target
				float safetyPositionAxis = ((float*)&safety_position.x)[i];
				//Tolleranza
				const float tolerance = 0.1;
			
				if(fabs(curPositionAxis - safetyPositionAxis)>tolerance){
					inPosition = false;
					break;
				}
			}
		}
		
		if(!checkSafetyPosition || !checked || !inPosition)
			SAFETY_POSITION_REACHED_OFF;
		else
			SAFETY_POSITION_REACHED_ON;
			
	}	
	
	
// --- CONDIZIONE DI ACCENSIONE DEI DISPOSITIVI INERZIALI ---

	if(stato_Spindle || stato_Satinatrice || stato_V_spindle){
		//SET_INERZIALI_ATTIVI_ON;
		status |= stato_inerziali_attivi;
	}
	else{
		//SET_INERZIALI_ATTIVI_OFF;
		status &= ~stato_inerziali_attivi;
	}
	
// --- CONTROLLO RICHIESTE HW
	if(REQ_GOHOME && !CHK_BIT(hw_request,srq_cmd_gohome)){
		sw_request = srq_cmd_gohome;
		SET_BIT(hw_request,srq_cmd_gohome);
	}
	else if(!REQ_GOHOME) CLR_BIT(hw_request,srq_cmd_gohome);
	
// --- Ciclo IDLE
	if(!Subprogram_CheckRunning(&IdleProgData1) && IdleProgDataValid1!=0){
		if(IdleProgDataValid1<0) IdleProgDataValid1 = Subprogram_CheckValid(M_IDLE_1);
		if(IdleProgDataValid1>0){
			Subprogram_Start(M_IDLE_1,&IdleProgData1,Seq_M200,skip_fault,0,NULL,false);
			IdleProgData1.invia_variazione_riga = false;
		}
	}
	if(!Subprogram_CheckRunning(&IdleProgData2) && IdleProgDataValid2!=0){
		if(IdleProgDataValid2<0) IdleProgDataValid2 = Subprogram_CheckValid(M_IDLE_2);
		if(IdleProgDataValid2>0){
			Subprogram_Start(M_IDLE_2,&IdleProgData2,Seq_M200,skip_fault,0,NULL,false);
			IdleProgData2.invia_variazione_riga = false;
		}
	}
	
	
	
	if(status!=0){
		//Non esegue il programma di IDLE nello stato nullo, ciò consente di evitare loop di messaggi in caso di errore nel programma già dell'avvio
		
		//Azzera il Fault nel tentativo di identificare un errore nell'esecuzione. Il codice di Fault corrente viene eventualmente ripristinato alla fine
		
		int save_Fault = Fault;
		Fault = 0;
		
		//Verifico se il programma sta girando prima di farlo avanzare, altrimenti pur con sottoprogramma fermo il Fault può venire
		//dall'allarme integrià calibro che viene settato in interrupt!
		if(Subprogram_CheckRunning(&IdleProgData1)){
			Subprogram_Avanza(&IdleProgData1);	
			if(Fault){
				//Si è verificato un errore, ferma il programma e lo imposta come non valido! La validità viene modificata dal ricaricamento
				//del programma o dal riavvio del FW
				Subprogram_Stop(&IdleProgData1);
				IdleProgDataValid1 = 0;	
				WriteHostMessage("\\war=Subprogram IDLE1 stopped for errors\r");
			}
		}
		
		
		Fault = 0;
		
		if(Subprogram_CheckRunning(&IdleProgData2)){
			Subprogram_Avanza(&IdleProgData2);
			if(Fault){
				//Si è verificato un errore, ferma il programma e lo imposta come non valido!La validità viene modificata dal ricaricamento
				//del programma o dal riavvio del FW
				Subprogram_Stop(&IdleProgData2);
				IdleProgDataValid2 = 0;
				WriteHostMessage("\\war=Subprogram IDLE2 stopped for errors\r");
			}
		}
		
		if(save_Fault != 0)
			Fault = save_Fault;
	}
		
}


segment("pm_sdram") bool GetPortaAperta(void){	
	bool porta_aperta = false;
	/*		
	if(DEFINED_CHK_PORTA_AUTOMATICA_APERTA)
		porta_aperta |= CHK_PORTA_AUTOMATICA_APERTA!=0;
	if(DEFINED_CHK_PROTEZIONI_APERTE)
		porta_aperta |= CHK_PROTEZIONI_APERTE!=0;
	
	if(!DEFINED_CHK_PORTA_AUTOMATICA_APERTA && !DEFINED_CHK_PROTEZIONI_APERTE)
		*/porta_aperta = (Alarms & Alm_emergenza)!=0 && !(Alarms & Alm_pulsante_emergenza);
		
	return porta_aperta;
}

segment("pm_sdram") bool GetPortaChiusa(void){	
	bool porta_chiusa = false;
	
	/*if(DEFINED_CHK_PORTA_AUTOMATICA_CHIUSA)
		porta_chiusa = CHK_PORTA_AUTOMATICA_CHIUSA!=0;
	if(DEFINED_CHK_PROTEZIONI_APERTE)
		porta_chiusa &= CHK_PROTEZIONI_APERTE==0;
		
	if(!DEFINED_CHK_PORTA_AUTOMATICA_CHIUSA && !DEFINED_CHK_PROTEZIONI_APERTE)
		*/porta_chiusa = (Alarms & (Alm_emergenza|Alm_selettore)) == 0;
		
	return porta_chiusa;		
}

segment("pm_sdram") void HomeAccessori(void){
	//Lettura encoder tastatore
	if((acs & Tastatore) && (probe_flag & probe_lineare) && 0<=cage_axis && cage_axis<HMA && DEFINED_SET_CAGE_RESET_ON)
		LetturaEncoderCalibro(0);
}

// eof
