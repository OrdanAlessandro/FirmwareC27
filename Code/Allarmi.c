//-------------------------------------------
//-											-
//-				Allarmi.c					-
//-											-
//-------------------------------------------

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Bolina.h"

#include "Define.h"
#include "Prototype.h"
#include "Structure.h"
#include "Extern.h"
#include "RxTx.h"
#include "Reference.h"

extern char** msg_testi[];

segment("pm_sdram") void Arresto(void) {
	
	static bool esecuzione = false;
	if(esecuzione) return;
	esecuzione=true;
	
	if(csl == CSL_F25) F25_BARRIERA_CLOSE;
	
	//TEST FUNZIONANTE DI ARRESTO CONTROLLATO IN RUN e HOMING
	if(IntFA == (char*)&Run_int || IntFA == (char*)&GoHome_int){
		
		//Accelerazione in livelli/ciclo da utilizzare per l'arresto di emergenza
		acc_arresto = 20000; 				//mm/s^2 ==> arresto in da 500mm/s in circa 6mm
		//Calcola il massimo tempo di attesa all'arresto: tempo di arresto dalla massima velocità impostata a 500mm/s
		float max_attesa = 500./acc_arresto;
		acc_arresto /= 50000;				//mm/(s*ciclo)

		//Comanda l'arresto del movimento corrente
		arresta_movimento = true;

		//Richiama Check allarmi per verificare la condizione di 
		//allarme corrente
		Check_Allarmi(chk_emergenza|chk_selettore|chk_user,0);
			
		//Salva Fault corrente
		int save_Fault = Fault;
		//Annulla Fault per consentire attesa
		Fault = 0;
		//Fissa comunque un timeout per non restare in attesa in caso di problemi
		int timeout = time_counter+max_attesa*sec;
		
		if(IntFA == (char*)&Run_int && flag_run_int) {
			//Attesa fine sequenza in corso.
			do {			
				//Controlla solo emergenza e stop da operatore			
				if(Check_Allarmi(chk_emergenza|chk_user,0)) break;
			} while(Va>0 && flag_run_int && time_counter<timeout);
		}
		else if(IntFA == (char*)&GoHome_int){
			//Attesa fine sequenza in corso
			int assi_in_movimento = 0,i;
			do {			
				//Controlla solo emergenza e stop da operatore			
				if(Check_Allarmi(chk_emergenza|chk_user,0)) break;
				assi_in_movimento = 0;
				for (i=0; i<HMA; i++)
					if(Vx[i].Iflag & c_move_in) assi_in_movimento++;
			} while(assi_in_movimento>0 && time_counter<timeout);
		}
		//Ripristina eventuale Fault originale
		if(save_Fault) Fault = save_Fault;
	}
	//Ferma eventuali sottoprogrammi non bloccanti attivi
	Arresto_Sottoprogrammi_NonBloccanti();
	
	//Ferma ogni movimento
	StopMovimento();
	
	esecuzione=false;
}

// -----------------------------------------------------
// controlla i valori di velocità

segment("pm_sdram") int Check_Speed(void) {
	if(!Fault) {
		if((vxr == 0) || (vzr == 0) || (Percent == 0)) {
			Fault_s = msg_check_velocita;
			return(Fault_s);
		}
	}
	return Fault;
}

// -------------------------------------------


segment("pm_sdram") void GestioneAllarmi(void) {
	static bool filtro_startup = true;
	int i;
	
	//Filtro determinati allarmi alla prima accensione
	if(filtro_startup && time_counter>2*sec) filtro_startup = false;

	char *p;	

// --- CONTROLLO EMERGENZA
	
	if(CHK_EMERGENZA || CHK_EMERGENZA_AUX){
		Alarms |= Alm_emergenza;
		
		//Salva il tempo dell'ultima emergenza
		time_emergenza = time_counter;
	}
	else{
		Alarms &= ~Alm_emergenza;
	}

	if(CHK_24V) Alarms |= Alm_24V;
	else Alarms &= ~Alm_24V;
	
	if(CHK_5V) Alarms |= Alm_5V;
	else Alarms &= ~Alm_5V;
	
	
// --- SELETTORE MODALE

	
	if(CHK_SELETTORE) {
		if(!filtro_Selettore.count_on) filtro_Selettore.test_time_on = time_counter;
		filtro_Selettore.count_on++;
		filtro_Selettore.count_off = 0;
		if(!filtro_startup && (time_counter-filtro_Selettore.test_time_on > 10*msec) && filtro_Selettore.count_on>10){
			if(!(Alarms & Alm_selettore)){
				Fault_s = msg_selettore_settings;
				filtro_Selettore.time_on = time_counter;
			}
			Alarms |= Alm_selettore;
			ArrestoInerziali();
			filtro_Selettore.status = 0;
		}	
	}	
	else {
		if(!filtro_Selettore.count_off) filtro_Selettore.test_time_off = time_counter;
		filtro_Selettore.count_off++;
		filtro_Selettore.count_on = 0;
		if(!filtro_startup && (time_counter-filtro_Selettore.test_time_off > 10*msec) && filtro_Selettore.count_off>10){
			if(Alarms & Alm_selettore){
				Fault_s = msg_selettore_normal;
				filtro_Selettore.time_off = time_counter;
				filtro_Selettore.status = 1;
			}
			Alarms &= ~Alm_selettore;
		}
	}

	if(!(Alarms & Alm_selettore)){
		if(filtro_Selettore.status==1 && time_counter>filtro_Selettore.time_off+500*msec){
			ResetContatoreSicurezza();
			filtro_Selettore.status=0;
		}
	}
	
// --- CONTROLLO ENCODER


	int encoders_status_loc = encoders_status;
	
	//Maschera allarmi encoder degli assi non presenti o disabilitati
	for(i=0;i<HMA;i++){
		if(!VxAbi(i))
			encoders_status_loc &= ~(1 << i);
	}

	//Maschero allarmi encoder degli assi in modalità spindle
	if(stato_W_spindle)
		encoders_status_loc &= ~W_funct;
		
	//Maschero allarmi encoder in base alla maschera runtime
	encoders_status_loc &= ~ace_runtime;
	
	//Maschera in base alle abilitazioni globali
	encoders_status_loc &= ace;
	
	if(encoders_status_loc){
		char label_asse = ' ';
		//Carica l'etichetta del primo asse in allarme
		for(i=0;i<HMA;i++){
			if(VxAbi(i) && (encoders_status_loc & (1 << i))){
				label_asse = Vx[i].Sa;
				break;	
			}
		}
		
		Alarms |= Alm_encoder;
		*((msg_testi[msg_alm_encoder-1])[lng]+5) = label_asse;
	}
	else 
		Alarms &= ~Alm_encoder;
	
	
// --- PRESSIONE IMPIANTO

	
	if(CHK_ALM_PRESSIONE) {
		if(time_Pressione > 500) Alarms |= Alm_pressione;
		else time_Pressione++;
	}
	else {
		Alarms &= ~Alm_pressione;
		time_Pressione = 0;
	}

	
// --- CONTROLLO DEL VUOTO

	if(acs & Pompa_vuoto){
		if(flv & flv_pompa_automatica){
			//Pompa automatica, controlla direttamente segnale CHKALLARME
			if(CHK_ALM_VUOTO)
				Alarms|=Alm_vuoto;
			else
				Alarms &= ~Alm_vuoto;
		}
		else{
			//Pompa controllata da CN
			if(stato_ControlloVuoto == SCV_ALLARME)
				Alarms|=Alm_vuoto;
			else
				Alarms &= ~Alm_vuoto;
		}
	}
	else
		Alarms &= ~Alm_vuoto;
	
	
// --- INVERTER

		
	if(CHK_ALM_INVERTER) {
		if(time_Inverter > 500) Alarms |= Alm_inverter;
		else time_Inverter++;
	}
	else {
		Alarms &= ~Alm_inverter;
		time_Inverter = 0;
	}
	
// --- CONTROLLO STATO MANDRINO

	if(stato_Spindle && !(stato_V_spindle||stato_W_spindle)){
		//Lo stato logico del mandrino è ON, corrisponde allo stato fisico?
		if(time_mandrino_on==0) time_mandrino_on=time_counter;
		if(time_counter-time_mandrino_on > 1000*msec){
			//Dopo 500ms inizia a controllare lo stato del mandrino
			if(CHK_RPM0) Alarms|=Alm_mandrino_on;
		}	
	}
	else{
		Alarms &= ~Alm_mandrino_on;
		time_mandrino_on = 0;
	}

// --- FLUSSO


	if(CHK_ALM_FLUSSO) {
		if(time_Flusso > 500) Alarms |= Alm_flusso;
		else time_Flusso++;
	}		
	else {
		Alarms &= ~Alm_flusso;
		time_Flusso = 0;
	}
	
		
// --- TEMPERATURA

	
	if(CHK_ALM_TEMPERATURA) {
		if(time_Temperatura > 500) Alarms |= Alm_temperatura;
		else time_Temperatura++;
	}			
	else {
		Alarms &= ~Alm_temperatura;
		time_Temperatura = 0;
	}

	
// --- SPRAY


	if(CHK_ALM_LIVELLO_SPRAY) {
		if(time_Spray > 500) Alarms |= Alm_spray;
		else time_Spray++;
	}			
	else {
		Alarms &= ~Alm_spray;
		time_Spray = 0;
	}

	
// --- VELOCITA'

	
	if((vxr == 0) || (vzr == 0) || (Percent == 0)) Alarms |= Alm_velocita;
	else Alarms &= ~Alm_velocita;

	
// --- AZIONAMENTI

	int drives_status = 0;
	if(CHK_ALLARME_X && Vx[Ax].Pa) drives_status |= 0x01;	
	if(CHK_ALLARME_Y && Vx[Ay].Pa) drives_status |= 0x02;	
	if(CHK_ALLARME_Z && Vx[Az].Pa) drives_status |= 0x04;	
	if(CHK_ALLARME_A && Vx[Aa].Pa) drives_status |= 0x08;	
	if(CHK_ALLARME_B && Vx[Ab].Pa) drives_status |= 0x10;	
	if(CHK_ALLARME_C && Vx[Ac].Pa) drives_status |= 0x20;	
	if(CHK_ALLARME_V && Vx[Av].Pa) drives_status |= 0x40;	
	if(CHK_ALLARME_W && Vx[Aw].Pa) drives_status |= 0x80;
	
	if(CHK_ALLARME_LAMA)
		Alarms |= Alm_lama;
	else 
		Alarms &= ~Alm_lama;
		
	//Unmasked
	if(drives_status & maz) {
		if(cnt_allarme_azionamenti_unmasked > 500)
			Alarms |= Alm_drive_unmasked;
		else cnt_allarme_azionamenti_unmasked++;
	}
	else {
		Alarms &= ~Alm_drive_unmasked;
		cnt_allarme_azionamenti_unmasked = 0;
	}
	
	//Masked (allarme mascherato da condizione di selettore modale)
	
	//Se non sono in emergenza (in cui ho allarmi azionamenti a iosa)
	if((Alarms & Alm_emergenza) == 0){
		// valuta selettore modale: attivo o non ancora trascorso il timeout di riaccensione? 
		if(CHK_SELETTORE || (Alarms & Alm_selettore) || abs(time_counter-filtro_Selettore.time_off) < 3 * sec) {
			//Maschero gli azionamenti inerziali
			int i;
			for(i=0;i<HMA;i++){
				if(Vx[i].Pa && BitTest(Vx[i].Fm,fm_inerziale))
					drives_status &= ~(1 << i);
			}
		}
	}
	
		//Maschero azionamenti aventi controllo disabilitato
	drives_status &= maz;
	
	//Maschero azionamenti aventi il controllo runtime disabilitato
	drives_status &= (~maz_runtime);
	
	
	if(drives_status) {
		if(cnt_allarme_azionamenti > 500){
			char label_asse = ' ';
			int alm_flag = drives_status & maz;
			int i;
			//Carica l'etichetta del primo azionamento in allarme
			for(i=0;i<HMA;i++){
				if(Vx[i].Pa && (alm_flag & (1 << i))){
					label_asse = Vx[i].Sa;
					break;	
				}
			}
			Alarms |= Alm_drive;
			//Salva il tempo dell'ultimo allarme azionamenti
			time_azionamenti = time_counter;
			*((msg_testi[msg_alm_azionamenti-1])[lng]+5) = label_asse;	
		}
		else cnt_allarme_azionamenti++;
	}
	else {
		Alarms &= ~Alm_drive;
		cnt_allarme_azionamenti = 0;
	}

		
// --- TIMEOUT CARICO
	if((status & (stato_load|stato_run|stato_pausa|stato_emergenza)) == (stato_load|stato_run)){
		
		if(timeout_attesa_carico>0){
			//Sono in ciclo e attesa carico
			if(time_LoadWait==0)
				//Prima volta che ci passo
				time_LoadWait = time_counter;
			else if(time_counter - time_LoadWait > timeout_attesa_carico*sec)
				//Timer scaduto, setto il bit
				Alarms2 |= Alm2_load_timeout;		
		}
	}
	else{
		//Non in attesa carico, resetto il bit
		time_LoadWait = 0;	
		Alarms2 &= ~Alm2_load_timeout;
	}
		
	if(Alarms != Alarms_old) {	// se gli allarmi sono cambiati
		Alarms_old = Alarms;
		Send_Iparm(Alarms, RxTx_alm);
	}
	if(Alarms2 != Alarms2_old) {	// se gli allarmi sono cambiati
		Alarms2_old = Alarms2;
		Send_Iparm(Alarms2, RxTx_al2);
	}
		
}


// --------------------------------------------------
//IN: 	flag:	composizione degli allarmi da verificare
//OUT:	Fault: 	settato all'allarme corrente
//		request:in caso si allarme viene settato a emergenza o pausa a seconda del tipo di allarme
//		return:	0 se tutto ok o allarme con richiesta di pausa, altrimenti 1
segment("pm_sdram") int Check_Allarmi(int flag_emergenza,int flag_pausa) {
	int	allarme = 0;
	
	if(!(flag_emergenza & skip_polling)) Polling();
	
	if(Fault && !(flag_emergenza & skip_fault))
		//Lascia il fault attuale
		return 1;
		
	int i;
	for(i=0;i<2;i++){
		
		int flag = ((i==0)?flag_emergenza:flag_pausa);
	
		//Se non deve controllare nulla, prosegue
		if(flag==0) continue;
		
		if(flag & chk_emergenza) {
			if(Alarms & Alm_emergenza){
				allarme = msg_alm_sicurezza;
				//Disabilito sgn allarme encoder se passo da emergenza!
				CheckEncoderOff();
			}
			
			if(!allarme && (Alarms & Alm_24V))
				allarme = msg_alm_24v;
				
			if(!allarme && (Alarms & Alm_5V))
				allarme = msg_alm_5v;
				
		}
		
		//Il selettore non ha flag di abilitazione
		if(!allarme && (flag & chk_selettore)) {
			if(Alarms & Alm_selettore) allarme = msg_selettore_settings; 
		}
		

		if(!allarme && (flag & chk_drive)) {
			if(!(cka & cka_azionamenti)) {
				if(Alarms & Alm_drive) allarme = msg_alm_azionamenti;
			}
		}
		
		if(!allarme && (flag & chk_encoder)) {
			if(!(cka & cka_encoder)) {
				if(Alarms & Alm_encoder){
					allarme = msg_alm_encoder;
					CheckEncoderOff();
				}
			}
		}	
	
		if(!allarme && (flag & chk_inverter)) {
			if(!(cka & cka_inverter)) {
				if(Alarms & Alm_inverter) allarme = msg_alm_inverter;  
				if(stato_V_spindle && (Alarms & Alm_lama)) allarme = msg_alm_lama;
			}
		}
		
		if(!allarme && (flag & chk_user)) {
			if((request == rqhome) || (request == rqstop))
				allarme = msg_stop_operatore;
		}

		
		if(!allarme && (flag & chk_vuoto)) {
			//Gestione dell'allarme perdita vuoto: l'allarme può essere abilitato/disabilitato globalmente, oppure
			//attivato in fase di ciclo ISO da sottoprogramma
			if(!(cka & cka_vuoto) || (flag_alm_iso & chk_vuoto)) {
				if(Alarms & Alm_vuoto) allarme = msg_alm_vuoto;
			}
		}
		
		if(!allarme && (flag & chk_pressione)) {
			if(!(cka & cka_pressione)){
				if(Alarms & Alm_pressione) allarme = msg_alm_pressione;
			}
		}	
		
		
		//Non ha abilitazione
		if(!allarme && (flag & chk_sensore)) {
			if(ctrl_sens) {
				if(CHK_SENSORE_PRESET) {
					ctrl_sens = 0;
					allarme = msg_alm_sensori;
				}
			}
		}
		

		if(flag & chk_spindle) {
			if(stato_Spindle) {
				if(!(cka & cka_inverter)){
					if(Alarms & Alm_inverter) allarme = msg_alm_inverter;
				}
				if(Alarms & Alm_flusso) {
					if(!(cka & cka_flusso)) allarme = msg_alm_flusso;
				}
				if(Alarms & Alm_temperatura) {
					if(!(cka & cka_temperatura)) allarme = msg_alm_temperatura;
				}
				if((flag & chk_rpm) && (Alarms & Alm_mandrino_on)){
					//Condizione di discrepanza stato mandrino ON
					if(!(cka & cka_rpm)) allarme = msg_errore_stato_mandrino;
				}
				
				if(stato_V_spindle){
					if(!(cka & cka_inverter)){
						if(Alarms & Alm_lama) allarme = msg_alm_lama;
					}
				}
		
			}
			
			//Controllo l'attivazione dei refrigeranti liquido e i rispettivi allarmi livello
			if(!(cka & cka_spray)){
				//Allarmi spray attivi
				
				if(CHECK_SPRAY1_LIQUIDO_ON && (Alarms & Alm_spray)) allarme = msg_alm_liquido_spray;
			}			
		}
	

		if(allarme && (i==0 || i==1 && (opt & opt_no_pause_alarm))) {
			Arresto();
			Fault = allarme;
			request_alm = request = rq_emergenza;
			return 1;
		}
		
		if(allarme && i==1) {
			Fault_p = allarme;
			request_alm = rq_pause_alarm;
			return 0;
		}
	}	
	
	return 0;			
}
	
	
segment("pm_sdram") int GestioneVisualizzazioneAllarmi(void){
	static bool funzione_attiva = false;
	if(funzione_attiva) return 1;
	funzione_attiva = true;
	
	//Se non ci sono Fault attivi non fa nulla
	if(Fault==0) return 0;

	//Se c'è un Fault attivo è richiesta la visualizzazioned degli allarmi successivi
	static int next_alarm = 0;
	int current_alarm = next_alarm;
	int otherFault = Fault;
	
	do{
		
		if(next_alarm<32){
			//Analizza il flag Alarms
			
			int alm = 1<<next_alarm;
			if(Alarms & alm){
				switch(alm){
				case Alm_emergenza:	//0x00000001
					otherFault = msg_alm_sicurezza;
					break;
				case Alm_24V:		//0x00000002
					otherFault = msg_alm_24v;
					break;
				case Alm_5V:		//0x00000004
					otherFault = msg_alm_5v;
					break;
				case Alm_selettore:	//0x00000008
					otherFault = msg_selettore_settings;
					break;
				case Alm_drive:		//0x00000010
					otherFault = msg_alm_azionamenti;
					break;
				case Alm_pressione:	//0x00000020
					otherFault = msg_alm_pressione;
					break;
				case Alm_inverter:	//0x00000040
					otherFault = msg_alm_inverter;
					break;
				case Alm_flusso:	//0x00000080
					otherFault = msg_alm_flusso;
					break;
				case Alm_temperatura://0x00000100
					otherFault = msg_alm_temperatura;
					break;
				case Alm_spray:		//0x00000200
					otherFault = msg_alm_liquido_spray;
					break;
				case Alm_velocita:	//0x00000400
					//NON DEFINITO UN ALLARME
					break;
				case Alm_vuoto:		//0x00000800
					otherFault = msg_alm_vuoto;
					break;
				case Alm_encoder:	//0x00001000
					otherFault = msg_alm_encoder;
					break;
				case Alm_robot:		//0x00100000
					otherFault = msg_alm_robot;
				case Alm_mandrino_on ://0x00800000
					otherFault = msg_errore_stato_mandrino;
					break;
				case Alm_check_tastatura://Verifica tastatura fallita
					//NON DEFINITO UN ALLARME
					break;
				case Alm_comunicazione_plc:
					otherFault = msg_problemi_plc;
					break;
				}
			}
		}
		else{
			//Analizza il flag Alarms2
			int alm = 1<<(next_alarm - 32);
			if(Alarms2 & alm){
				switch(alm){
				case Alm2_robot_timeout:
					break;
				case Alm2_robot_missing_op:
					break;
				case Alm2_load_timeout:
					otherFault = msg_alm_timeout_carico;
					break;
				}
			}
		}
		
		next_alarm++;
		if(next_alarm>63)next_alarm=0;
	}while(otherFault==Fault && current_alarm!=next_alarm);
	
	funzione_attiva = false;
	
	if(otherFault != Fault){
		Fault = otherFault;
		Msg_to_User(Fault,1,0);
	}
	
	return Fault;
}
/*
segment("pm_sdram") int GestioneVisualizzazioneAllarmi(void){
	static bool funzione_attiva = false;
	if(funzione_attiva) return 1;
	funzione_attiva = true;
	
	//Se non ci sono Fault attivi non fa nulla
	if(Fault==0) return 0;

	//Se c'è un Fault attivo è richiesta la visualizzazioned degli allarmi successivi
	static int next_alarm = 1;
	int current_alarm = next_alarm;
	Fault = 0;
	do{
		Check_Allarmi(next_alarm,0);
		next_alarm<<=1;
		if(next_alarm>chk_all)next_alarm=1;
	}while(!Fault && current_alarm!=next_alarm);
	
	funzione_attiva = false;
	
	if(Fault)
		Msg_to_User(Fault,1,0);
	
	
	return Fault;
}
*/
segment("pm_sdram") void CheckEncoderOn(int flagAxes) {

	// se il controllo è richiesto
	if(!(cka & cka_encoder)) 
		ace |= (flagAxes & XYZABCVW_funct);			// lo attivo
	else
		ace = 0;						// lo disattivo
}


segment("pm_sdram") void CheckEncoderOff(void) {
	ace = 0;			// lo disattivo
}



//Ritorna stato OK con 0 o stato non OK con valore != 0
segment("pm_sdram") int Check_Stato(int flag) {

	if(flag & chk_selettore) {
		if(Alarms & Alm_selettore) {
			Fault_s = msg_selettore_settings; 
			return(Fault_s);
		}
	}
	
	if(flag & chk_pos_home) {
		if(!(status & pos_home)) {
			Fault_s = msg_non_consentito;
			return(Fault_s);
		}
	}	
	
	if(flag & chk_pressione) {
		if(Alarms & Alm_pressione) {
			Fault_s = msg_alm_pressione; 
			return(Fault_s);
		}
	}	
	
	if(flag & chk_rpm0) {
		if(stato_Spindle || !CHK_RPM0) {
			Fault_s = msg_mandrino_acceso;
			return(Fault_s);
		}
	}	
		
	if(Verifica_Pulsante_Abilitazione()) return 1;
	

	return Fault;
}
			
segment("pm_sdram") void ArrestoInerziali(void){
	Spindle_off();
	icb = icc = icv = icw = 0;
	stato_V_spindle = 0;
	stato_W_spindle = 0;
}
		
segment("pm_sdram") void SetFaultType(int type,int fault_code,int dato){
	
	msg_vista = 1;			//Imposta vista permanente	
		
	switch(type){
	case FLT_WARNING:
		Fault_s = fault_code;	
		msg_vista = 0;			//Imposta vista temporizzata
		break;
	case FLT_PAUSE:
		Fault_p = fault_code;	
		break;
	default:
		Fault = fault_code;
		break;
	}
	
	msg_numero = fault_code;//Imposta numero del messaggio
	msg_dato = dato;		//Eventuale dato da formattare nel messaggio
	msg_richiesta = 1;		//Imposta richiesta visualizzazione del messaggio
	msg_send = 1;			//Imposta trasmissione del messaggio al PC
	data_entry = 0;
}


segment("pm_sdram") void SetFault(int fault_code,int dato){
	msg_numero = fault_code;//Imposta numero del messaggio
	Fault = fault_code;		//Imposta Fault
	msg_vista = 1;			//Imposta vista permanente
	msg_dato = dato;		//Eventuale dato da formattare nel messaggio
	msg_richiesta = 1;		//Imposta richiesta visualizzazione del messaggio
	msg_send = 1;			//Imposta trasmissione del messaggio al PC
	data_entry = 0;
}


segment("pm_sdram") void SetFaultFormat(int fault_code,int inizio,char* format,...){
	
	char *messaggio = msg_testi[fault_code-1][lng];
	int size = 32;
	if(inizio){
		size-=inizio;
		messaggio+=inizio;
	}
	if(size>0){
		va_list ap;
		va_start(ap,format);
		vsnprintf(messaggio,size,format,ap);
		va_end(ap);
	}
	
	msg_numero = fault_code;//Imposta numero del messaggio
	Fault = fault_code;		//Imposta Fault
	msg_vista = 1;			//Imposta vista permanente
	msg_dato = 0	;		//Eventuale dato da formattare nel messaggio
	msg_richiesta = 1;		//Imposta richiesta visualizzazione del messaggio
	msg_send = 1;			//Imposta trasmissione del messaggio al PC
	data_entry = 0;
}

segment("pm_sdram") void SetFaultFormatType(int type,int fault_code,int inizio,char* format,...){
	
	char *messaggio = msg_testi[fault_code-1][lng];
	int size = 32;
	if(inizio){
		size-=inizio;
		messaggio+=inizio;
	}
	if(size>0){
		va_list ap;
		va_start(ap,format);
		vsnprintf(messaggio,size,format,ap);
		va_end(ap);
	}
	
	
	msg_vista = 1;			//Imposta vista permanente
	
	switch(type){
	case FLT_WARNING:
		Fault_s = fault_code;
		msg_vista = 0;			//Imposta vista temporanea	
		break;
	case FLT_PAUSE:
		if(opt & opt_no_pause_alarm)
			Fault = fault_code;	
		else
			Fault_p = fault_code;
		break;
	default:
		Fault = fault_code;		
		break;
	}
	
	msg_numero = fault_code;//Imposta numero del messaggio
	msg_dato = 0	;		//Eventuale dato da formattare nel messaggio
	msg_richiesta = 1;		//Imposta richiesta visualizzazione del messaggio
	msg_send = 1;			//Imposta trasmissione del messaggio al PC
	data_entry = 0;
}

