//------------------------------------
//		Menuh.c
//------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "Bolina.h"
#include "Define.h"
#include "Structure.h"
#include "Prototype.h"
#include "Extern.h"
#include "RxTx.h"
#include "Reference.h"
#include "Flash(H2).h"

#include "msg_menu.c"
#include "msg_allarme.c"
#include "menu_JOG.c"
#include "menu_CU.c"
#include "menu_PRESET.c"

void POS_menu(void);
void VEL_menu(void);
void VEL_view_update(void);
void MAIN_menu(void);
void WAIT_menu(void);
void HOME_menu(void);
void SETTINGS_menu(void);

segment("pm_sdram") void Menu(int menu,int fase){
	if(menu != menu_corrente || menu_precedente1<0) menu_precedente1 = menu_corrente;
	menu_corrente = menu;
	menu_fase = fase;
	menu_param = 0;
}


segment("pm_sdram") void MenuParam(int menu,int fase,int param){
	if(menu != menu_corrente || menu_precedente1<0) menu_precedente1 = menu_corrente;
	menu_corrente = menu;
	menu_fase = fase;
	menu_param = param;
}



segment("pm_sdram") void Send_Msg(char* message) {

	strcpy(usb_buf,"\\war=");

	//Trasferisce il messaggio eliminando gli spazi multipli
	int	i = 0,j = 5;
	do{
		if(message[i]==' ' && j>5 && usb_buf[j-1] == ' '){
			i++;
			continue;
		}
		usb_buf[j]=message[i];
		i++;		
		j++;
	}while(message[i]!=0);
	usb_buf[j] = 0;
	
	strcat(usb_buf,"\r\n");
	Write_stringa(usb_buf,strlen(usb_buf));
}

// ----------------------------------------------------

segment("pm_sdram") int strcpy_s(char* destination,int dest_size,char* source){
	int i=0;
	while(source[i]!=0 && i<dest_size-1){
		destination[i]=source[i];
		i++;
	}
	destination[i]=0;
	return i;
}

//Predispongo un buffer di lunghezza doppia, per visualizzare messaggi fino a 64 caratteri facendo scorrere il testo
segment("dm_sdram") char msg_buf[65];
segment("dm_sdram") int msg_size = 0;
segment("dm_sdram") int msg_start_time;
segment("dm_sdram") int msg_time;
segment("dm_sdram") int msg_index = 0;

segment("pm_sdram") void Gestione_Menu(void) {

	static bool esecuzione = false;
	if(esecuzione) return;
	
	esecuzione = true;
	
	char	buffer[65];
	
	if(msg_richiesta) {				// richiesta msg attiva?
		msg_richiesta = 0;			// si, annulla la richiesta

		clear_lcd();

		msg_size = 0;
		//Faccio scorrere solo la seconda riga del messaggio
		msg_index = 0;
		if(msg_dato) {				// visualizza il msg con dato
			strcpy_s(buffer,65,(msg_testi[msg_numero-1])[lng]);
			msg_size = sprintf(msg_buf,buffer,msg_dato);
		}
		else 
			msg_size = strcpy_s(msg_buf,65,(msg_testi[msg_numero-1])[lng]);
		
		if(msg_size>32)
			//Visualizzo solo la prima riga e scorro il testo
			write_string_lcd(1,1,msg_buf,15);
		else
			//Altrimenti visualizzo il messaggio completo
			copy_string_lcd(1,1,msg_buf);
		
		if(msg_send) Send_Msg(msg_buf);

		msg_stato = 1;				// msg attivo
		msg_time = msg_start_time = time_counter;	// imposta tempo di visualizzazione
		esecuzione = false;
		return;
	}

	if(msg_stato) {					// msg attivo?
	
		if(msg_size>32 && time_counter-msg_time>(2.*sec/16)){
			//Ricircolo della seconda riga del messaggio	
			char buff[17];
			msg_index++;
			if(msg_index>=msg_size) msg_index = 0;
			int i = 0,j=msg_index;
			for(j=msg_index;j<msg_size && i<16;j++,i++){
				buff[i]=msg_buf[j];
			}
			//Inserisco " | " per dividere la fine del messaggio dall'inizio
			if(i<16) buff[i++] = ' ';
			if(i<16) buff[i++] = '|';
			if(i<16) buff[i++] = ' ';
			//Concateno la parte iniziale del messaggio fino a completare i 16 caratteri disponibili
			for(j=0;i<16;i++,j++){
				buff[i]=msg_buf[j];
			}
			buff[i] = 0;
			copy_string_lcd(1,1,buff);
			
			msg_time = time_counter;
		}

		switch(msg_vista){
		case 0:{
			// vista temporanea con attesa timer
			if(abs(msg_start_time-time_counter) > 1*sec) {
				msg_stato = 0;		// msg disattivo
				menu_fase = 0;		// per riproporre il menu corrente
				Fault_s = 0;
			}
			esecuzione = false;
			return;
	    }
		case 1:{
			// vista permanente
			if(data_entry) {		// s, qualche pulsante?
			
				//Verifica se ci sono allarmi da visualizzare
				if(data_entry==UP_key && GestioneVisualizzazioneAllarmi()){
					data_entry=0;
					esecuzione = false;
					return;
				}
				
				msg_stato = 0;		// s, msg disattivo
				menu_fase = 0;		// per riproporre il menu corrente
				

				Fault = Fault_p = 0;
				if(!(opt & opt_conferma))	data_entry =0;		//Consulto opzioni per veriticare se richiede conferma
			}
			esecuzione = false;
			return;
		}
		case 2:{
			// vista temporanea senza attesa
			if(abs(msg_start_time-time_counter) > 1*sec || data_entry) {
				msg_stato = 0;		// msg disattivo
				menu_fase = 0;		// per riproporre il menu corrente
				Fault_s = 0;
			}
			break;}
		}
	   
	}

	else {

		if(Fault) {
			Msg_to_User(Fault,1,0);
			msg_send = 1;
		}
		else if(Fault_p) {
			Msg_to_User(Fault_p,1,0);
			msg_send = 1;
		}
		else if(Fault_s) {
			Msg_to_User(Fault_s,0,0);
			msg_send = 1;
		}
	}

// --- RICHIESTE DA TASTIERINO ----------------------------


	if (data_entry) {

		if(menu_corrente == HOME_view) goto ll00;
		if(menu_corrente == CONFERMA_view) goto ll00;
		if(menu_corrente == MESSAGGIO_view) goto ll00;
		if(menu_corrente == MESSAGGIO_view) goto ll00;
		
		switch(data_entry) {
			case POS_key:
				//Se Jog attivo gli lascio la gestione della richiesta
				if(status & stato_test) break;
				//Se già in POS_view, ritorna con la selezione su X
				if(menu_corrente == POS_view) AXES_view = 0;
				Menu(POS_view,0);
				data_entry = 0;
				break;
				
			case VEL_key:
				Menu(VEL_view,0);
				data_entry = 0;
				break;

			case MENU_key:
				// se jog attivo, entro nel menu di jog
				if (status & stato_test) {
					if (!(opt & opt_mop)) {
						if(menu_corrente != JOG_view) {
							menu_corrente = JOG_view;
							menu_sel_row = menu_fase = data_entry = 0;
						}
					}
				}
				else {
					menu_corrente = MAIN_view;
					menu_sel_row = menu_fase = data_entry = 0;
				}
				break;

			case SPINDLE_key:
				request = rq_fresa;
				data_entry = 0;
				break;

			case JOG_key:
				request = rqtest;
				data_entry = 0;
				break;

			case STOP_key:
				request = rqhome;
				data_entry = 0;
				break;

			case PAUSE_key:
				request = rq_pause;
				data_entry = 0;
				break;

			case MINMOVE_key:
				//Azzera il contatore tacche voltantino
				Azzera_Volantino();
				vmm /=10.0;
				if (vmm < 0.0009) vmm=1.0;
				sprintf(msg_57[lng]+11,"%.3f",vmm);
				Msg_to_User(msg_mov_minimo,2,0);
				data_entry = 0;
				break;

			case PRESET_key:
				if(!(status & stato_test)){
					data_entry = 0;
					break;
				}
				if(cgm == TGM_MULTI || cgm == TGM_MULTI_PNEU) {
					menu_corrente = PRESET_view;
					menu_sel_row = menu_fase = 0;
				}
				break;
		}
	}


// --- GESTIONE MENU --------------------------------------


ll00:
	switch (menu_corrente) {

		case 0:
			WAIT_menu();
			break;

		case MAIN_view:
			MAIN_menu();
			break;

		case POS_view:
			POS_menu();
			break;

		case VEL_view:
			VEL_menu();
			break;

		case JOG_view:
			JOG_menu();
			break;

		case SETTINGS_view:
			SETTINGS_menu();
			break;

		case CU_view:
			CU_menu();
			break;

		case PRESET_view:
			PRESET_menu();
			break;

		case HOME_view:
			HOME_menu();
			break;

		case CONFERMA_view:
			CONFERMA_menu();
			break;
			
		case MESSAGGIO_view:
			MESSAGGIO_menu();
			break;
			
		case ATTESA_LOAD_ISO_view:
			ATTESA_LOAD_ISO_menu();
			break;
	}
	
	menu_move_axis = 0;
	if(menu_corrente == POS_view)
		menu_move_axis++;
	
	esecuzione = false;
}


// -------------------------------------------------------------------------
//			menu ATTESA
//

segment("pm_sdram") void WAIT_menu(void) {

	if (!menu_fase) {
		menu_fase++;
		clear_lcd();
		if (status & stato_pausa) copy_string_lcd(2,1,msg_61[lng]);	// pausa
		else copy_string_lcd(2,1,msg_56[lng]);						// attesa
	}
}

// --------------------------------------------
//			menu ATTESA_LOAD_ISO_menu
//

segment("pm_sdram") void ATTESA_LOAD_ISO_menu(void) {

	if(!menu_fase) {
		menu_fase++;
		clear_lcd();
		copy_string_lcd(1,1,txt_attesa_load_iso[lng]);						// attesa
	}
}


// -------------------------------------------------------------------------
//			menu HOME
//

segment("pm_sdram") void HOME_menu(void) {

	if(!menu_fase) {
		menu_fase++;
		clear_lcd();
		copy_string_lcd(1,1,txt_home[lng]);		// attesa
	}
	
	if(!data_entry) return;

	if(data_entry == ENTER_key) request = rq_home_confermato;
	else request = -1;
	data_entry = 0;
}




// --------------------------------------------
//			menu CONFERMA UPDATE pos
//
segment("dm_sdram") int axes_to_update = 0;
segment("pm_sdram") void CONFERMA_menu(void) {
	if(!menu_fase) {
		Azzera_Menu();
		axes_to_update = menu_param;
		
		if(axes_to_update==Z_funct){
			//Aggiornamento H
			menu[menu_last_row].testo=txt_aggH[lng];
			menu_last_row++;
		}
		
		//Aggiornamento posizione
		menu[menu_last_row].testo=txt_aggpos[lng];
		menu_last_row++;
		

		menu_fase++;
		menu_sel_row=0;
		
		clear_lcd();
		copy_string_lcd(1,1,menu[menu_sel_row].testo);
		if(menu[menu_sel_row].testo2!=NULL) copy_string_lcd(2,1,menu[menu_sel_row].testo2);	
	}
	
	if(!data_entry) return;

	switch(data_entry){
	case ENTER_key:
		data_entry = 0;
		if(axes_to_update==Z_funct && menu_sel_row==0)
			request = rq_agg_h;
		else
			SetCurrentOrigin(axes_to_update);
		break;
		
	case UP_key:
		data_entry = 0;
		menu_sel_row++;
		if (menu_sel_row>=menu_last_row) menu_sel_row=0;
		clear_lcd();
		copy_string_lcd(1,1,menu[menu_sel_row].testo);
		if(menu[menu_sel_row].testo2!=NULL) copy_string_lcd(2,1,menu[menu_sel_row].testo2);
		return;
	}
	
	Menu(POS_view,0);
	data_entry = 0;
}


// --------------------------------------------
//			menu VISUALIZZA MESSAGGIO
//

segment("pm_sdram") void MESSAGGIO_menu(void) {

	if(!menu_fase) {
		menu_fase++;
		clear_lcd();
		copy_string_lcd(1,1,txt_messaggio[lng]);	
	}
	
	if(!data_entry) return;

	if(menu_precedente1<0) menu_precedente1 = VEL_view;
	Menu(menu_precedente1,0);
	
	//Rimuovo azzeramento data_entry in quanto utilizzatto
	//dai sottoprogrammi M200 nei caricamenti! Nel caso fosse stato messo con criterio,
	//effettuare azzeramento solo se data_entry!=STOP_key
	//data_entry = 0;
}

// ----------------------------------------------------------------------
// MAIN_menu															-
// visualizza il menu pricipale 										-
// su cmd [^] cambia la riga selezionata								-
// su cmd [E] permette la selezione
// ----------------------------------------------------------------------
enum{
	MENU_HOMING,
	MENU_PARAMETRI,
	MENU_RESET_TLC,
	MENU_RESET_USB,
};
segment("pm_sdram") void MAIN_menu(void) {

	if (!menu_fase) {
		menu_fase++;
		menu_last_row=0;
		
		menu[menu_last_row].testo=m00_testo_06[lng];	// assi in home
		menu[menu_last_row++].cmd=MENU_HOMING;
		
		if (!(opt & opt_mop)){
			menu[menu_last_row].testo=m00_testo_01[lng];	// parametri
			menu[menu_last_row++].cmd=MENU_PARAMETRI;
		}
		
		menu[menu_last_row].testo=menu_reset_tlc[lng];	// reset telecomando
		menu[menu_last_row++].cmd=MENU_RESET_TLC;
		
		//menu[menu_last_row].testo=menu_reset_usb[lng];	// reset USB
		//menu[menu_last_row++].cmd=MENU_RESET_USB;
		
		menu_sel_row=0;

l001:	clear_lcd();
		copy_string_lcd(2,1,menu[menu_sel_row].testo);
	}

	if (!data_entry) return;

	switch(data_entry) {

	case UP_key:
		data_entry = 0;
		menu_sel_row++;
		if (menu_sel_row>=menu_last_row) menu_sel_row=0;
		goto l001;

	case ENTER_key:
		data_entry = 0;
		switch (menu[menu_sel_row].cmd) {
		case MENU_HOMING:
			request = rq_gohome;
			break;

		case MENU_PARAMETRI:
			Menu(SETTINGS_view,0);
			break;
			
		case MENU_RESET_TLC:
			Init_FSB();
			Init_lcd();
			goto l001;
			
		case MENU_RESET_USB:
			Init_USB();
			goto l001;

		}
		break;
	}
}


segment("pm_sdram") void SETTINGS_menu(void) {

	char*	s;

	if (!menu_fase) {
		menu_fase++;

		menu[0].testo=m00_testo_02[lng];		// salva parametri
		menu[1].testo=m00_testo_03[lng];		// legge parametri
		menu_sel_row=0; menu_last_row=1;

l001:	clear_lcd();
		copy_string_lcd(2,1,menu[menu_sel_row].testo);
		return;
	}

	if (!data_entry) return;

	switch(data_entry) {

		case UP_key:
			data_entry = 0;
			menu_sel_row++;
			if (menu_sel_row>=menu_last_row) menu_sel_row=0;
			goto l001;

		case ENTER_key:
			data_entry = 0;
			switch (menu_sel_row) {
				case 0:
					if(!SalvaParametri(AREA_PARAMETRI_EXT,true))
						Fault_s = msg_parm_saved;
					break;

				case 1:
				
					if(req_agg_flash){
						if(SalvaParametri(AREA_PARAMETRI_EXT, 0)){
							break;
						}
					}
					if(!LeggiParametri())
						Fault_s = msg_parm_restored;
					break;
			}
			break;
	}
}


//----------------------------------------------------------------------------

// kb_stato viene aggiornato da Comunica_FSB()
// quando kb_last differisce da kb_stato significa che e' stato premuto
// un nuovo tasto oppure e' stato rilasciato

segment("pm_sdram") void Lettura_KB(void) {
	static bool attesa_rilascio_kb = false;
	
	static int last_time_reset = 0;
	if(kb_stato == (UP_key|MENU_key)){
		if(time_counter-last_time_reset>1*sec && !scrivi_lcd){
			last_time_reset = time_counter;
			Reset_lcd();
		}
	}
	else last_time_reset = time_counter;
	
 	if(abs(time_counter-time_kb) < 1500) return;	// delay di lettura
	time_kb=time_counter;

	if(kb_stato == kb_last) return;				// se lo stato non è cambiato

	kb_last = kb_stato;

	if(attesa_rilascio_kb) {							// se attendevo il rilascio del tasto
		if(kb_last) return;						// devo leggere nessun tasto
		attesa_rilascio_kb = false;
		return;				// l'ultimo tasto è stato rilasciato
	}

	if(!kb_last) return;							// se nessun tasto è stato premuto

	attesa_rilascio_kb = true;
	data_entry = kb_last;
}

segment("pm_sdram") void Lettura_Console(void) {
	int stato_console;
	static int last_stato_console=0;
	static bool attesa_rilascio_console = false;
	
	if(abs(time_counter-time_console) < 1500) return;	// delay di lettura
	time_console=time_counter;

	stato_console = 0;
	if(GET_START_CONSOLE) stato_console|=0x01;
	if(GET_PAUSA_CONSOLE) stato_console|=0x02;

	if(stato_console == last_stato_console) return;				// se lo stato non è cambiato

	last_stato_console = stato_console;

	if(attesa_rilascio_console) {								// se attendevo il rilascio del tasto
		if(stato_console != 0) return;				// devo leggere nessun tasto
		attesa_rilascio_console = false;
		return;					// l'ultimo tasto è stato rilasciato
	}

	if(stato_console == 0) return;					// se nessun tasto è stato premuto

	attesa_rilascio_console = true;

	//Gestione dei pulsanti console allo stesso modo dei pulsanti telecomando
	if(stato_console & 0x01)
		data_entry=STOP_key;
	
	if(stato_console & 0x02)
		data_entry=PAUSE_key;
}

segment("pm_sdram") void Azzera_Menu(void){
	menu_last_row = 0;
	memset(menu,0,NUM_MAX_MENU*sizeof(MENU));
}



// --- fine menuh.c

