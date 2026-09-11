//-------------------------------------------------------------
//	Main.c
//-------------------------------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <sysreg.h>

#include "Bolina.h"
#include "Define.h"
#include "Prototype.h"
#include "Structure.h"
#include "Extern.h"
#include "RxTx.h"
#include "Reference.h"
#include "Flash(H2).h"

#include "Main_funct.c"

// ------------------------------------------------------------
//
//							STATO NULLO
//
// ------------------------------------------------------------

segment("pm_sdram") int main ( void ) {

	int		i, sal;
	
 	Start_Up();
	Menu(0,0);

sNULLO:

	SetStato(STATO_NULLO);

	Delay_Msec(500);
	ResetContatoreSicurezza();

	consenso_CN = timeout_pausa = 0;
	request_alm = request = status = 0; old_status=-1;
	Gestione_Led(led_home,0);
	Gestione_Led(led_pausa,0);
	
	while(1) {
		Polling();
		
		Aggiornamento_FW();

		if(request) {
			if(!lettura_parametri){
				//Errore lettura parametri, non esce dallo stato nullo
				Fault_s = msg_err_lettura_parm;
			}
			else{
				switch (request) {
					case rqhome:
					case rq_gohome:
						goto sGOHOME;
					case rqtest:
						goto sJOG;
				}
			}
			request = 0;
		}
		
		if(sw_request){
			switch(sw_request){	
			case srq_cmd_null_status: //GESTITO QUI
			case srq_cmd_stop:
			case srq_cmd_stop_as_is:
			case srq_cmd_pause:
			case srq_cmd_continue:
			case srq_cmd_load_iso:
				sw_result=1;
				sw_request=srq_null;
				break;
			case srq_cmd_preset_tool:
			case srq_cmd_check_tool:
			case srq_cmd_gohome:
			case srq_cmd_start:
			case srq_cmd_start_procedure:
			case srq_cmd_jog:
			case srq_cmd_idle_status:
				Fault = 0;
				goto sGOHOME;
			}	
		}	
	}


//---------------------------------------------------------------------
//
//								STATO di GO HOME
//
//---------------------------------------------------------------------

sGOHOME:

	SetStato(STATO_GOHOME);
	
	request_alm = request = 0;
	Gestione_Led(led_home, 0);
	
	if(csl == CSL_F25) F25_BARRIERA_CLOSE;

	if(Gruppo_Mandrino(GM_ALLARME)){
		sw_request = srq_null;
		goto sEMERGENZA;
	}

	Menu(POS_view, 0);
	status |= stato_gohome;
	msg_vista = msg_numero = 0;
	
	HomeAccessori();

	if(Home_Sequence(M_HOMING)){
		sw_request = srq_null;
		goto sEMERGENZA;
	}

	status = pos_home;
	CheckEncoderOn(XYZABCVW_funct);		// attiva controllo encoder
	
	ACCESSORI_ON;			// accensione degli accessori
	flag_acs = 0;			// reset flag di spegnimento degli accessori alla fine della lavorazione

	//Riabilita i sottoprogrammi di IDLE
	if(IdleProgDataValid1==0) IdleProgDataValid1 = -1;
	if(IdleProgDataValid2==0) IdleProgDataValid2 = -1;
	
	if(sw_request){
		switch(sw_request){
		case srq_cmd_idle_status:
		case srq_cmd_null_status:
		case srq_cmd_check_tool:
		case srq_cmd_preset_tool:
		case srq_cmd_start:
		case srq_cmd_start_procedure:
		case srq_cmd_load_iso:
		case srq_cmd_jog:
			break;
		case srq_cmd_stop:
		case srq_cmd_stop_as_is:
		case srq_cmd_gohome:		//GESTITO QUI!
		case srq_cmd_pause:
		case srq_cmd_continue:
			sw_result=1;
			sw_request = srq_null;
			break;
		}	
	}
	
//---------------------------------------------------------------------
//
//								STATO INATTIVO
//
//---------------------------------------------------------------------

sINATTIVO:

	SetStato(STATO_INATTIVO);
		
	consenso_CN = request_alm = request = 0;
	status &= 0x0001;
	status |= stato_inattivo;
	kb_led = 0;						// spegne led del terminale
	OUT1_port |= 0x0300;			// spegne led della console
	Gestione_Led(led_home, 1);
	Menu(0,0);
	Probe3D_UpOff();
	
	while(1) {
		Polling();
		
		Aggiornamento_FW();
		
		if(Check_Allarmi(chk_emergenza,0)) goto sEMERGENZA;	// se emergenza attiva, cambia stato
		
		if(request) {
			switch (request) {

				case rqtest:
					goto sJOG;

				case rq_gohome:
					goto sGOHOME;

				case rq_emergenza:
					goto sEMERGENZA;

				case rqrun:
				case rqhome:
					request = 0;
					
					if(Alarms & Alm_selettore) Fault_s = msg_selettore_settings;
					if(Alarms & Alm_velocita) Fault_s = msg_check_velocita;
					if(!(flag_fifo_iso & iso_present)) Fault_s = msg_dati_assenti;
					if(flag_fifo_iso & iso_recycled)   Fault_s = msg_dati_incompleti;
					if(!Fault_s) {
						status &= clear_stato_inattivo;	// fine stato inattivo
						goto sRUN;
					}
			}
			request = 0;
		}
		
		if(sw_request){
			switch(sw_request){
			case srq_cmd_idle_status:	//GESTITO QUI!
				sw_result=1;
				sw_request = srq_null;
				break;
			case srq_cmd_preset_tool:	//GESTITO QUI!
				PresetUtensileStandard(sw_request_param);
				if(!Fault) sw_result=1;						//Completato con successo
				else sw_result=-1;							//Errore
				sw_request = srq_null;
				if(Fault) request = rq_emergenza;
				break;
			case srq_cmd_check_tool:	//GESTITO QUI!
				ControlloIntegritaUtensile(sw_request_param,0.1,false);
				if(!Fault) sw_result=1;						//Completato con successo
				else if(Fault==msg_check_tool || Fault==msg_verifica_utensili){
					sw_result=2;	//Utensile non integro
					Fault_s = Fault;
					Fault = 0;
				}
				else sw_result=-1;							//Errore
				sw_request = srq_null;
				if(Fault) request = rq_emergenza;
				break;
			case srq_cmd_start:
				request = rqrun;
				sw_result=1;
				sw_request = srq_null;
				break;
			case srq_cmd_start_procedure:
				sw_result=1;
				sw_request=srq_null;
				//Chiamata a procedura ISO
				Init_Var_Eldata();
				Init_Data_Vettori();
				if(Init_Pnt_Fifo_Procedure_Iso(sw_request_param)) break;
				if(Alarms & Alm_selettore) Fault_s = msg_selettore_settings;
				if(Alarms & Alm_velocita) Fault_s = msg_check_velocita;
				if(!(flag_fifo_iso & iso_present)) Fault_s = msg_dati_assenti;
				if(flag_fifo_iso & iso_recycled)   Fault_s = msg_dati_incompleti;
				if(Fault_s) break;
				status &= clear_stato_inattivo;	// fine stato inattivo
				msg_vista = msg_numero=0;
				Menu(VEL_view, 0);
				status |= stato_run+stato_ciclo;
				goto sRUN_01;
				
			case srq_cmd_stop:
			case srq_cmd_pause:
			case srq_cmd_continue:
			case srq_cmd_load_iso:
			case srq_cmd_stop_as_is:	//GESTITO QUI
				sw_result=1;
				sw_request=srq_null;
				break;
			case srq_cmd_gohome:
				Fault = 0;
				goto sGOHOME;
			case srq_cmd_null_status:
				sw_result=1;
				sw_request=srq_null;
				goto sNULLO;
			case srq_cmd_jog:		//GESTITO QUI
				request = rqtest;
				sw_result=1;
				sw_request = srq_null;
				break;
			}	
		}
	}


//---------------------------------------------------------------------
//
//								STATO di ALLARME
//
//---------------------------------------------------------------------


sEMERGENZA:

	SetStato(STATO_EMERGENZA);

	Arresto();
	consenso_CN = sw_request = request_alm = request = kb_led = 0;
	sw_result = -1;
	flag_arresto_sequenza = 0;//Revoca eventuale flag rine sequenza
	status = stato_emergenza;
	time_alarm = time_counter;
	Menu(0,0);
	Probe3D_UpOff();
	
	Gruppo_Mandrino(GM_ALLARME);

	if(flag_acs) ACCESSORI_OFF;	// spegnimento degli accessori

	while(1) {
		Polling();

		if(abs(time_counter - time_alarm) > sec) {
			time_alarm = time_counter;
			kb_led ^= led_home;
			LED_START_TOGGLE;
		}

		if(request) {
			switch (request) {
				case rqhome:
				case rq_gohome:
					goto sGOHOME;
				case rqtest:
					goto sJOG;
			}
			request = 0;
		}
		
		if(sw_request){
			switch(sw_request){
			case srq_cmd_stop:
			case srq_cmd_stop_as_is:
			case srq_cmd_pause:
			case srq_cmd_continue:
			case srq_cmd_load_iso:
				sw_result=1;
				sw_request=srq_null;
				break;
			case srq_cmd_jog:
			case srq_cmd_start:
			case srq_cmd_start_procedure:
			case srq_cmd_gohome:
			case srq_cmd_check_tool:
			case srq_cmd_preset_tool:
			case srq_cmd_idle_status:
				if(TestGoHomeConditions(1000)){
					Fault = 0;
					goto sGOHOME;
				}
				else sw_request = srq_null;
				break;
			case srq_cmd_null_status:
				sw_result=1;
				sw_request=srq_null;
				goto sNULLO;
			}	
		}
	}


//---------------------------------------------------------------------
//
//								STATO di JOG
//
//---------------------------------------------------------------------

sJOG:

	SetStato(STATO_JOG);
	
	consenso_CN = request_alm = request = testrq = data_entry = 0;
	status |= stato_test;
	Gestione_Led(led_home, 0);
	msg_vista = msg_numero = 0;
	E_neb = neb;

	Jog_handler();
	
	//Testa richieste sw su uscita da jog
	if(sw_request){
		switch(sw_request){
		case srq_cmd_jog:
		case srq_cmd_idle_status:
			if(status & pos_home)
				//Passo ad inattivo che poi riporterà a Jog
				goto sINATTIVO;
			//Home non noto, passa a emergenza
			goto sEMERGENZA;
			
		case srq_cmd_stop:
		case srq_cmd_stop_as_is:
		case srq_cmd_pause:
		case srq_cmd_continue:
		case srq_cmd_load_iso:
			sw_result=1;
			sw_request=srq_null;
			break;
		case srq_cmd_check_tool:
		case srq_cmd_preset_tool:
		case srq_cmd_start:
		case srq_cmd_start_procedure:
		case srq_cmd_gohome:
			Fault = 0;
			goto sGOHOME;
			
		case srq_cmd_null_status:
			sw_result=1;
			sw_request=srq_null;
			goto sNULLO;
		}	
	}
	
	if(Fault) goto sEMERGENZA;

	testrq = 0;
	status &= clear_stato_test;

	if(status & stato_inattivo) goto sINATTIVO;

	Menu(0,0);
	goto sNULLO;


//---------------------------------------------------------------------
//
//								STATO di RUN
//
//---------------------------------------------------------------------

sRUN:
	if(Check_Req_Allineamento()) goto sINATTIVO;

	Start_Engraving_Time();
	
	Clear_Var_Eldata();
	
	StartRun();

sRUN_00:
	timeout_pausa=0;
	request_alm = request = 0;
	status |= stato_run+stato_ciclo;
	Gestione_Led(led_home, 0);

	Init_Pnt_Fifo_Iso();
	Init_Var_Eldata();
	Init_Data_Vettori();

	msg_vista = msg_numero=0;
	Menu(VEL_view, 0);


// avanzamento processo -------------------------


sRUN_01:
	//Riparte da qui con le ripetizioni XY e da fine pausa
	SetStato(STATO_RUN);
	
	while(1) {

		Polling();
		elabora_dati_iso();
		esegue_dati_iso();
		Engraving_Time();


// controllo allarmi ----------------------------

		Check_Allarmi(chk_emergenza |
					  chk_selettore |
					  chk_drive|
					  chk_encoder|
					  chk_user|
					  chk_inverter,
					  chk_vuoto|
					  chk_spindle|
					  chk_rpm|
					  chk_pressione);
					  
		if(request) {
			switch (request) {
				case rq_pause:
					goto sPAUSA;
					
				case rq_emergenza:
					Arresto();
					goto sRUN_EMERGENZA;
					
				case rq_stop_run:
					request = 0;
					ciu = 0;				// reset ev. controllo integrità utensile
					//Revoca eventuale flag rine sequenza
					flag_arresto_sequenza = 0;
					
					Send_Lastre();
					//Interrompe la ricezione file
					TerminaTrasmissioneFile();
					goto sRUN_02;
			}
			request = 0;
		}
		
		if(sw_request){
			switch(sw_request){
			case srq_cmd_idle_status:
			case srq_cmd_null_status:
			case srq_cmd_jog:
			case srq_cmd_start:
			case srq_cmd_start_procedure:
			case srq_cmd_stop:
			case srq_cmd_gohome:
			case srq_cmd_check_tool:
			case srq_cmd_preset_tool:
			case srq_cmd_pause:
				goto sPAUSA;
			case srq_cmd_continue:
				sw_result=1;
				sw_request=srq_null;
				break;
			case srq_cmd_load_iso:
				goto sPAUSA_LOAD_ISO;
			case srq_cmd_stop_as_is:	//GESTITO QUI
				if(Stato_di_Pausa(1))
					goto sRUN_EMERGENZA;
				Gruppo_Mandrino(GM_PAUSA);
				FineRun(); //Da srq_cmd_load_iso
				goto sINATTIVO;
			}	
		}
		
		if(request_alm) {
			switch(request_alm){
			case rq_pause_alarm:{
				timeout_pausa=0;
				if(timeout_powerdown) timeout_pausa = time_counter+timeout_powerdown*60*sec;
				goto sPAUSA;}
			}
			request_alm = 0;
		}
		
		//Aggiunto per bloccare l'esecuzione se viene lanciato un Fault non gestito da request!
		if(Fault){
			Arresto();
			goto sRUN_EMERGENZA;
		}


// controllo fine processo ----------------------


		if(!(status & stato_run)) {		// se fine stato di run

			//Revoca eventuale flag rine sequenza
			flag_arresto_sequenza = 0;
			
			//Completa la trasmissione delle quote calibro
			CompletaTrasmissioneDatiCalibro();
					
			if(Ripetizioni_XY()) {
				Init_Pnt_Fifo_Iso();
				Init_Data_Vettori();
				
				flagAllineaLastre |= FLG_ALLINEA_LASTRE_DISABLE_LOAD;

				status |= stato_run+stato_ciclo;
				goto sRUN_01;
			}

			if(Multi_Incisione()) goto sRUN_00;

sRUN_02:	
			FineRun(); //Da fine run senza errori
			Gruppo_Mandrino(GM_ARRESTO_ACS);

			if(csl != CSL_F25){
				posZ = 0.0;						// porta Z a zero
				if(Pos_assi(zmove_c))
					goto sEMERGENZA;
			}
			
			Controllo_Integrita_Utensile();

			if(flag_acs) ACCESSORI_OFF;

			Machine_Time();

			status &= clear_stato_run;		// fine stato di RUN
			status &= ~stato_ciclo;			// fine stato di CICLO
			old_status = -1;				// forza la tx di status
			goto sINATTIVO;
		}
	}


//---------------------------------------------------------------------
//
//								STATO di PAUSA
//
//---------------------------------------------------------------------


sPAUSA:
	request_alm = request = 0;
	status |= stato_pausa;

	if(Stato_di_Pausa(1)) goto sRUN_EMERGENZA;

	Gestione_Led(led_pausa, 1);		// accensione led pausa.

	if(csl != CSL_F25 && (opt & opt_no_svp)==0){
		posZ = 0.0;						// porta Z a zero
		if(Pos_assi(zmove_c)) goto sRUN_EMERGENZA;
	}
	
	Gruppo_Mandrino(GM_PAUSA);


// stato di pausa -------------------------------


sPAUSA_01:
	Menu(0,0);
	
	SetStato(STATO_PAUSA);

	while(1) {
		Polling();


		if(Check_Allarmi(chk_emergenza,0)){		// se emergenza attiva, cambia stato
			Gestione_Led(led_pausa, 0);
			goto sRUN_EMERGENZA;
		}

		//Gestione timeout pausa
		if(timeout_pausa){
			if(time_counter>timeout_pausa){
				//Scaduto il timeout, termino l'esecuzione
				timeout_pausa=0;
				//POWER_DOWN;
				Gestione_Led(led_pausa, 0);
				Fault = msg_timeout_pausa;
				goto sRUN_EMERGENZA;
			}
		}
		
// stato di pausa: controllo richieste ----------

				
		if(request) {
			switch (request) {

				case rqhome:		// se pulsante di start, cambia stato
					request = 0;
					timeout_pausa=0;
					Gruppo_Mandrino(GM_ARRESTO_ACS);
					FineRun();//Da PAUSA-STOP
					Gestione_Led(led_pausa, 0);
					Send_Iparm(-1, RxTx_bch);// invio \bch=-1 per sospendere eventuale batch
					goto sINATTIVO;

				case rq_pause:		// se non è attivo lo stato di RUN, cambia stato
					if(!(status & stato_run)) {
						Gestione_Led(led_pausa, 0);
						goto sRUN_EMERGENZA;
	  	    		}
					goto sPAUSA_02;
			}
			request = 0;
		}
		
		if(sw_request){
			switch(sw_request){
			case srq_cmd_idle_status:
			case srq_cmd_null_status:
			case srq_cmd_jog:
			case srq_cmd_start:
			case srq_cmd_start_procedure:
			case srq_cmd_stop:
			case srq_cmd_stop_as_is:
			case srq_cmd_gohome:
			case srq_cmd_check_tool:
			case srq_cmd_preset_tool:
				request = rqhome;
				break;
			case srq_cmd_pause:
				sw_result=1;
				sw_request=srq_null;
				break;
			case srq_cmd_continue:
				if(!(status & stato_run)) {
					Gestione_Led(led_pausa, 0);
					goto sRUN_EMERGENZA;
  	    		}
				goto sPAUSA_02;
			case srq_cmd_load_iso:
				goto sPAUSA_LOAD_ISO;
			}	
		}
	
		
		switch(request_alm){
			case rq_pause_alarm:
				//E' già in pausa non deve fare altro
				request_alm = 0;
				break;
		}
	}

// fine stato di pausa --------------------------

sPAUSA_02:
	timeout_pausa=0;
	request_alm = request = 0;
	
	if(Alarms & Alm_selettore) Fault_s = msg_selettore_settings;
	if(Alarms & Alm_velocita) Fault_s = msg_check_velocita;
	if(Fault_s) goto sPAUSA_01;
	
	ACCESSORI_ON;	// accensione degli accessori

	Gruppo_Mandrino(GM_START);
	if(Spindle_Check_Delay()) 
		goto sRUN_EMERGENZA;

	if(csl != CSL_F25 && (opt & opt_no_svp)==0){
		posZ = (float)Vx2[Az].Ppos * Vx[Az].Fix;	// abbassamento Z
		if(Pos_assi(zmove_c)) 
			goto sRUN_EMERGENZA;
	}
	
	Stato_di_Pausa(0);

	status &= clear_stato_pausa;
	status |= stato_run+stato_ciclo;
	Gestione_Led(led_pausa, 0);		// spegne led pausa

	Menu(VEL_view, 0);
	goto sRUN_01;

	
//---------------------------------------------------------------------
//
//								STATO di PAUSA-LOAD ISO
//
//---------------------------------------------------------------------


sPAUSA_LOAD_ISO:

	//Se arriva qui allora il ciclo è comunque finito! Scrive se necessario i record produzione di ciclo
	//NB non richiama FineRun poichè quella chiamata fa anche altro che forse non deve fare nel passaggio LOAD_ISO...
	
	if(opt & opt_abil_timer_produzione){
		//Gestisce invio dati parziali di produzione dovuti a interruzione ciclo
		//NB: non invia se nessun pezzo è stato prodotto!
		OnCycleCompleted(true); //sPAUSA_LOAD_ISO
	}
	ProductionTimer_Clear(&pieceTimers);	//sPAUSA_LOAD_ISO
	ProductionTimer_Clear(&cycleTimers);	//sPAUSA_LOAD_ISO

	request_alm = request = 0;
	status &= clear_stato_run;
	status |= stato_inattivo;
	
	if(Stato_di_Pausa(1))
		//Se ha fallito l'ingresso in pausa, va in emergenza
		goto sRUN_EMERGENZA;

	Gestione_Led(led_pausa, 1);		// accensione led pausa

	Spray_off();
	Spindle_off();
	Multiple_Spindle_On(0);
	Diacu_Arresto();
	
	Menu(ATTESA_LOAD_ISO_view,0);

	SetStato(STATO_PAUSA_LOAD_ISO);
	
	while(1) {
		Polling();
		
		if(Alarms & Alm_emergenza) {	// se emergenza attiva, cambia stato
			Gestione_Led(led_pausa, 0);
			goto sRUN_EMERGENZA;
		}
		
		if(request) {
			switch (request) {
				
			case rqhome:
				//Arresto richiesto da utente
				request = 0;
				Gruppo_Mandrino(GM_ARRESTO);
				Gestione_Led(led_pausa, 0);
				Send_Iparm(-1, RxTx_bch);// invio \bch=-1 per sospendere eventuale batch
				goto sINATTIVO;

			}
			request = 0;
		}
		
		if(sw_request){
			switch(sw_request){
			case srq_cmd_start:
				//Ha ricaricato il file ISO! Riparte dall'inizio in  sRUN_00
				sw_result=1;
				sw_request=srq_null;
				status &= clear_stato_pausa;
				status &= clear_stato_inattivo;
				status |= stato_run+stato_ciclo;
				Gestione_Led(led_pausa, 0);
				goto sRUN_00;
				
			case srq_cmd_start_procedure:
				sw_result=1;
				sw_request=srq_null;
				//Chiamata a procedura ISO
				Init_Var_Eldata();
				Init_Data_Vettori();
				if(Init_Pnt_Fifo_Procedure_Iso(sw_request_param)){
					request = rq_emergenza;
					goto sRUN_EMERGENZA;
				}
				status &= clear_stato_pausa;
				status &= clear_stato_inattivo;
				status |= stato_run+stato_ciclo;
				Gestione_Led(led_pausa, 0);
				msg_vista = msg_numero=0;
				Menu(VEL_view, 0);
				goto sRUN_01;
				
			case srq_cmd_idle_status:
			case srq_cmd_null_status:
			case srq_cmd_jog:
			case srq_cmd_stop:
			case srq_cmd_stop_as_is:
			case srq_cmd_gohome:
			case srq_cmd_check_tool:
			case srq_cmd_preset_tool:
			case srq_cmd_continue:
				request = rqhome;
				break;
			case srq_cmd_pause:
			case srq_cmd_load_iso:
				sw_result=1;
				sw_request=srq_null;
				break;
			}	
		}
		
	}
	
sRUN_EMERGENZA:
	FineRun();	//Da sRUN_EMERGENZA
	goto sEMERGENZA;
	
}
//fine Main
