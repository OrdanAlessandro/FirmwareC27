//---------------------------------------------------------
//
//						JOG HANDLER
//
//---------------------------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <float.h>

#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "Bolina.h"
#include "RxTx.h"
#include "Reference.h"
#include "Flash(H2).h"


//---------------------------------------------------------------------
segment("pm_sdram") int Jog_handler(void) {

	int	err, i, m;
	float	* p, ftmp;

	vmm = 1.000;			// valore minimo movimento
	Azzera_Volantino();
	row_menu_cu = 0;

	if(cgm != TGM_MULTI && cgm != TGM_MULTI_PNEU)
		nts = ntc;
	else
		nts = ntc = 1;
	
	JogClearOffset();

	Jog_Selezione_Asse();
	
	JogStart();			// attiva il movimento manuale

	do {
		Polling();

		Jog_control();
		
		
		if(Check_Allarmi(chk_emergenza | 
						 chk_drive | 
						 chk_encoder |
						 chk_user |
						 chk_spindle|
						 chk_rpm,
						 0))
		{			
			return Fault;
		}
		
		switch(request_alm){
			case rq_pause_alarm:
				//resta in JOG
				request_alm = 0;
				break;
		}
		
		if(sw_request){
			switch(sw_request){
			case srq_cmd_jog:
				//Richiede Jog da Jog, se home noto ==> non fa nulla
				if(status & pos_home){
					sw_result=1;
					sw_request=srq_null;
				}
				else{
					//Altrimenti deve ripassare per home ==> termino il JOG
					request = rqtest;
				}
				break;
			case srq_cmd_idle_status:
			case srq_cmd_null_status:
			case srq_cmd_start:
			case srq_cmd_start_procedure:
			case srq_cmd_stop:
			case srq_cmd_stop_as_is:
			case srq_cmd_gohome:
			case srq_cmd_check_tool:
			case srq_cmd_preset_tool:
				//Termino il JOG
				request = rqtest;
				break;
			case srq_cmd_pause:
			case srq_cmd_continue:
			case srq_cmd_load_iso:
				sw_result=1;
				sw_request=srq_null;
				break;
			}	
		}


		//Se cambio menu azzero volantino
		if(menu_precedente!=menu_corrente){
			menu_precedente=menu_corrente;
			Azzera_Volantino();
		}
		
		if(!menu_move_axis || Verifica_Pulsante_Abilitazione()){
			flag_move=0;
			Jog_Vl=0;
		}
		else
			Volantino(2500);

		if((!Verifica_Pulsante_Abilitazione()) && (request == rqhome)) {
			Msg_to_User(msg_stop_operatore,1,0);
			return(Fault);
		}

		if(Jog_Request()) return 0;
		Jog_Data_Entry();
		Jog_Test_Request();

		if(Fault) {
			ctrl_sens = 0;
			Arresto();
			JogEnd();

			flag_vl=0;			// abilita volantino
			return(Fault);
		}

	} while (1);
}


// --------------------------------------------------------------


segment("pm_sdram") void Jog_Data_Entry(void) {

	if(!data_entry) return;
	
	switch(data_entry) {
		case POS_key:
			//Azzera asse visualizzato su X se premuto sullo stesso menu
			if(menu_corrente == POS_view && V_nro!=0){
				Attendi_Arresto_Asse();
				V_nro=AXES_view=0;
				Jog_Selezione_Asse();
			}
			Menu(POS_view,0);
			break;

		case UPDATE_key:	// RICHIESTA DI AGGIORNAMENTO POSIZIONE INIZIALE
			if(opt & opt_mop) 
				Fault_s = msg_funz_indisponibile;
			else {
				if(!(status & pos_home)) 
					Fault_s = msg_non_consentito;
				else 
					MenuParam(CONFERMA_view,0,1<<V_nro);
			}
			break;

		case UP_key:			// cambio asse
			Attendi_Arresto_Asse();
			V_nro++;
			Jog_Selezione_Asse();
			break;

		case PRESET_key:		// preset utensile
			Attendi_Arresto_Asse();
			if(cgm == TGM_MONO){
				data_entry = 0;
				if(!Check_Stato(chk_selettore | chk_pos_home | chk_rpm0))
					testrq = rq_preset;
			}
			else Menu(PRESET_view,0);
			break;

		case CU_key:			// cambio utensile
			if(cgm == TGM_ATC) { 
				Attendi_Arresto_Asse();
				Menu(CU_view,0); 
			}
			else Fault_s = msg_funz_indisponibile;
			break;
	}

	data_entry = 0;
}


// --------------------------------------------------------------


segment("pm_sdram") int Jog_Request(void) {

	float	* p, ftmp;

	if(!request) return 0;

	int m = request;
	request = 0;

	switch (m) {
		case rq_fresa:			// on/off fresa
			Attendi_Arresto_Asse();
			
			if(!Verifica_Pulsante_Abilitazione()) {
				SPD_reverse = 3;
				if(stato_Spindle) Spindle_off();
				else Spindle_on();
			}
			break;

		case rq_agg_h:{		// aggiorna h per ottenere Zo = 0
			float preset = 0;
			
			if(jog_preset!=0)
				preset = jog_preset;
			else if (cgm == TGM_ATC)
				preset = Mag_Utensili[ntc].preset;
			else if(cgm == TGM_MULTI || cgm == TGM_MULTI_PNEU){
				int i = nts-1;
				if(i<0 || i>2) i=0;
				preset = MMandrino[i].preset;
			}
			else if(cgm == TGM_MONO)
				preset = zpi;
				
			if(preset!=0)
				zam = preset - Vx[Az].Cpos * Vx[Az].Fix + ((float)Vx[Az].Ngiri * Vx[Az].Pv);
			
			Send_Fparm(zam, RxTx_zam);
			Menu(POS_view,0);
			Fault_s = msg_pos_iniz_agg;
	
			break;}
			
		case rq_agg_pos:		// aggiorna la pos. iniziale dell'asse selezionato

			SetCurrentOrigin(1<<V_nro);
			Menu(POS_view,0);
			break;

		case rqtest:		// fine jog
			if(Alarms & Alm_selettore){
				sw_request = srq_null;
				Fault_s = msg_selettore_settings;
			}
			else {
				Attendi_Arresto_Asse();

				Gruppo_Mandrino(GM_ALLARME);
			
				Jog_Sequence(M_FINE_JOG);
				
				JogEnd();
				ResetContatoreSicurezza();
				flag_vl=0;					// abilita volantino
				return 1;
			}
			break;
			
			
		case rq_emergenza:
			Fault=1;		// per gestire un allarme dopo aggiornamento motori
			break;
	}
	return 0;
}



// --------------------------------------------------------------


segment("pm_sdram") void Jog_Test_Request(void) {
	POS_ASSI_DATA data;

	int i;

	if(testrq) {	

		int m = testrq;
		testrq = 0;

		switch (m) {
			
			case rq_fresa:			// on/off fresa
				Attendi_Arresto_Asse();
			
				if(!Verifica_Pulsante_Abilitazione()) {
					SPD_reverse = 3;
					if(stato_Spindle) Spindle_off();
					else Spindle_on();
				}
				break;
				
			case rq_ricerca_foro:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					
					if(cgm == TGM_ATC && ntc != 7){
						Fault_s = msg_caricare_t7;
						break;
					}
						
					if((probe_flag & probe_pneumatico) && !CHK_PROBE_DW){
						PROBE_DW;
						Delay_Msec(1000);
					}
					double x = Vx[Ax].Cpos * Vx[Ax].Fix;
					double y = Vx[Ay].Cpos * Vx[Ay].Fix;
					float xpt = 0,ypt = 0;
					int err = RicercaForoProbe(x,y,0.3,0,max_ricerca,&xpt,&ypt,probe_tolleranza_ricerca_centro,1,0);
					if(err == 0){
						//Muove al centro
						ClearPosAssiData(&data);
						data.function = X_funct|Y_funct;					
						data.X_value = xpt;					
						data.Y_value = ypt;
						if(PosAssi(&data))
							break;	
							
						MenuParam(CONFERMA_view,0,X_funct|Y_funct);	
					}
					else if(Fault == msg_err_ricerca_foro){
						//Segnalo messaggio ma revoco errore
						Msg_to_User(Fault,PERMANENT_VIEW,0);
						msg_send = 1;
						Fault=0;
					}
					if(!Fault) JogStart();
				}
				break;
				
				
			case rq_ricerca_cilindro:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					
					if(cgm == TGM_ATC && ntc != 7){
						Fault_s = msg_caricare_t7;
						break;
					}
						
					if((probe_flag & probe_pneumatico) && !CHK_PROBE_DW){
						PROBE_DW;
						Delay_Msec(1000);
					}
					
					//Ricerca H per stabilire una quota di discesa laterale, la quota Z di partenza è considerata di sicurezza
					double z_limite = Vx[Az].Cpos * Vx[Az].Fix + 20;
					int err = Preset(false,0,z_limite,false);
					if(err){
						//Segnalo messaggio ma revoco errore
						if(Fault==msg_err_max_discesa || Fault==msg_err_op_sospesa){
							Msg_to_User(Fault,1,0);
							msg_send = 1;
							Fault=0;
							JogStart();
						}
						break;
					}
					
					double x = Vx[Ax].Cpos * Vx[Ax].Fix;
					double y = Vx[Ay].Cpos * Vx[Ay].Fix;
					double z = Vx[Az].Cpos * Vx[Az].Fix;
					float xpt = 0,ypt = 0;
					err = RicercaCilindroProbe(x,y,z,dzs+1.50,1,max_ricerca,0,&xpt,&ypt,0.005,1);
					
					if(err == 0){
						xpi = xpi_R = xpt;
						ypi = ypi_R = ypt;
						Send_Pos_Iniziali();
						if(opt & opt_ssp) {	// salva sempre pos iniziali
							SalvaParametri(AREA_PARAMETRI_EXT,false);
							Send_Iparm(Rrd_pi, RxTx_cmd);
						}
						Fault_s = msg_pos_iniz_agg;
					}
					else if(Fault == msg_err_ricerca_cilindro){
						//Segnalo messaggio ma revoco errore
						Msg_to_User(Fault,1,0);
						msg_send = 1;
						Fault=0;
					}
					if(!Fault) JogStart();
				}
				break;
				
				
					case rq_contatto_Z_tastatore3d:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					
					if(Probe3D_DownOn())
						//Errore
						break;
					
					float save_z = Vx[Az].Cpos * Vx[Az].Fix;
					//Preset su contatto tastatore 3D: effettua pos assi lungo il movimento previsto
					//per il vettore, quindi si arresta appena viene raggiunto il contatto e arretra in uscita contatto

					ClearPosAssiData(&data);
					
					float save_perc = Percent;
					if(Percent>100) Percent = 100;
					
					data.function = Z_funct;					
					data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + 100;
					if(data.Z_value>Vx[Az].Ls) data.Z_value = Vx[Az].Ls;
					data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
					
					int save_probe3d_attivo = probe3d_attivo;
					probe3d_attivo &= ~probe3d_chk_contatto;//Ricerca contatto ON
	
					if(Probe3D_RicercaContatto(&data)){
						//Segnalo messaggio ma revoco errore
						Msg_to_User(Fault,PERMANENT_VIEW,0);
						msg_send = 1;
						Fault=0;
					}
					else{
						//Visualizzo la quota individuata!
						float z = probe3d_preset - Vx[Az].Cpos*Vx[Az].Fix - zam;
						int len = snprintf(txt_messaggio[lng],32,messaggio_esito_contatto[lng],z);
						txt_messaggio[lng][len]='\0';
						Menu(MESSAGGIO_view,0);
						//Invio messaggio a Skipper
						float x = Vx[Ax].Cpos*Vx[Ax].Fix-xpi-JogGetOffsetX();
						float y = Vx[Ay].Cpos*Vx[Ay].Fix-ypi-JogGetOffsetY();
						int i = snprintf(usb_buf,SIZEOF_USB_BUF,"\\jcc=%.3f,%.3f,%.3f\r",x,y,z);
						Write_stringa(usb_buf,i);
						
					}
									
					//Si solleva
					Percent = save_perc;
					posZ = save_z;
					Pos_assi(zmove_c);
					
					probe3d_attivo = save_probe3d_attivo;

					if(!Fault) JogStart();
				}
				break;
			case rq_ricerca_foro_tastatore3d:{
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					
					//Se indicata una torretta e la torretta corrente non è quella indicata, la preleva
					if(probe3d_tool>0 && (ntc != probe3d_tool || sdc == 0)){
						Fault_s = msg_caricare_t7;
						break;

					}
					Probe3D_DownOn();
				
					if(Fault) break;
					
					//Ricerca Z
					ClearPosAssiData(&data);
					
					float save_perc = Percent;
					if(Percent>100) Percent = 100;

					V3 pos,centro={0};
					pos.x = Vx[Ax].Cpos * Vx[Ax].Fix;
					pos.y = Vx[Ay].Cpos * Vx[Ay].Fix;
					pos.z = Vx[Az].Cpos * Vx[Az].Fix;
					
					DatiRicercaContatto params={0};
					
					params.ripetizioni = 3;
					params.feedrate = 2000;
					params.z_ricerca = pos.z;
					params.raggio_iniziale = 0;
					params.raggio_finale = max_ricerca;
					params.muovi_al_centro = true;
					
					RicercaForoProbe3D(pos,params,&centro,NULL);
					
					if(Fault){
						if(Fault == msg_err_ricerca_foro || Fault == msg_mancato_contatto){
							//Segnalo messaggio ma revoco errore
							Msg_to_User(Fault,PERMANENT_VIEW,0);
							msg_send = 1;
							Fault=0;
						}
					}
					else{
						MenuParam(CONFERMA_view,0,X_funct|Y_funct);			
					}
					
					if(!Fault) JogStart();
				}
				break;}
				
				
			case rq_ricerca_cilindro_tastatore3d:{
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					
					//Se indicata una torretta e la torretta corrente non è quella indicata, la preleva
					if(probe3d_tool>0 && (ntc != probe3d_tool || sdc == 0)){
						Fault_s = msg_caricare_t7;
						break;

					}
					Probe3D_DownOn();
				
					if(Fault) break;
					
					//Ricerca Z
					ClearPosAssiData(&data);
					
					float save_perc = Percent;
					if(Percent>100) Percent = 100;
					
					float save_z = Vx[Az].Cpos * Vx[Az].Fix;
					data.function = Z_funct;					
					data.Z_value = save_z + 20;
					if(data.Z_value>Vx[Az].Ls) data.Z_value = Vx[Az].Ls;
					data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
					
					int save_probe3d_attivo = probe3d_attivo;
					probe3d_attivo &= ~probe3d_chk_contatto;//Ricerca contatto ON
					
					
					if(Probe3D_RicercaContatto(&data)){
						//Segnalo messaggio ma revoco errore
						Msg_to_User(Fault,PERMANENT_VIEW,0);
						msg_send = 1;
						Fault=0;
						break;
					}
					
					float z_contatto = Vx[Az].Cpos * Vx[Az].Fix;
					
					//Si solleva
					ClearPosAssiData(&data);
					data.function = Z_funct;					
					data.Z_value = save_z;
					if(PosAssi(&data))
						break;
					
					
					V3 pos,centro={0};
					pos.x = Vx[Ax].Cpos * Vx[Ax].Fix;
					pos.y = Vx[Ay].Cpos * Vx[Ay].Fix;
					pos.z = Vx[Az].Cpos * Vx[Az].Fix;
					
					DatiRicercaContatto params={0};
					
					params.ripetizioni = 3;
					params.feedrate = 2000;
					params.z_ricerca = z_contatto+4;
					params.raggio_iniziale = max_ricerca;
					params.raggio_finale = 0;
					params.muovi_al_centro = true;
					
					RicercaCilindroProbe3D(pos,params,&centro,NULL);
					
					if(Fault){
						if(Fault == msg_err_ricerca_cilindro || Fault == msg_mancato_contatto){
							//Segnalo messaggio ma revoco errore
							Msg_to_User(Fault,PERMANENT_VIEW,0);
							msg_send = 1;
							Fault=0;
						}
					}
					else
						MenuParam(CONFERMA_view,0,X_funct|Y_funct);			
					
					if(!Fault) JogStart();
				}
				break;}
				
			case rq_calcolo_h:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					
					if(cgm == TGM_ATC && ntc != 7){
						Fault_s = msg_caricare_t7;
						break;
					}
						
					if((probe_flag & probe_pneumatico) && !CHK_PROBE_DW){
						PROBE_DW;
						Delay_Msec(1000);
					}
					
					double z_limite = Vx[Az].Cpos * Vx[Az].Fix + 20;
					//SPRAY1_ARIA_ON;
					int err = Preset(false,0,z_limite,false);
					//Spray_off();
					if(!err){
						zam=GetProbePreset()-dzs;
						Send_Fparm(zam, RxTx_zam);
					}
					else if(Fault==msg_err_max_discesa || Fault==msg_err_op_sospesa){
						//Segnalo messaggio ma revoco errore
						Msg_to_User(Fault,1,0);
						msg_send = 1;
						Fault=0;
					}	
					
					if(!Fault) JogStart();
				}
				break;
				
			case rq_prelievo_tastatore3d:
				if(!Check_Stato(chk_selettore|chk_pos_home|chk_pressione) && (ntc!=probe3d_tool || !sdc)){
					if(sdc) CU_deposito_utensile(ntc);
					if(Fault) break;
					nts = probe3d_tool;
					CU_prelievo_utensile(nts);
					if(!Fault) JogStart();
					Probe3D_DownOn();
					jog_ox = probe3d_offset_X;
					jog_oy = probe3d_offset_Y;
					jog_preset = probe3d_preset;
				}
				break;
				
			case rq_contatto_calibro:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					bool cage_dw = true;
					
					if(!CHECK_CAGE_DW){
						CageDw(true);
						if(!(probe_flag & probe_no_zero)) AzzeraEncoderCalibro(2000);
						else if(!DEFINED_CHK_CAGE_DW) Wait_Func(NULL,500);
						cage_dw = false;
					}
					float save_z = Vx[Az].Cpos * Vx[Az].Fix;
					//Preset su contatto calibro lineare: effettua pos assi lungo il movimento previsto
					//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
					POS_ASSI_DATA data;
					ClearPosAssiData(&data);
					
					float sd = 5;				//Spazio Decelerazione
					float acc = Vx[Az].mx_Acc;	//Accelerazione Z
					float vmax = sqrt(sd*2*acc);//S=V^2/2a ==> V=sqrt(S*2a)
					float save_perc = Percent;
					if(Percent>100) Percent = 100;
					
					data.function = F_funct;
					data.F_value = min(vmax,vxr);
					data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + 100;
					if(data.Z_value>Vx[Az].Ls) data.Z_value = Vx[Az].Ls;
					data.function |= Z_funct;					
					data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
					data.asm_routine = (char*)&CheckContattoCalibro;
					float save_pos_intermedia_cage = pos_intermedia_cage;
					pos_intermedia_cage = 0.2;
					
					flag_check_preset = 0;
					if(PosAssi(&data)){
						//Segnalo messaggio ma revoco errore
						Msg_to_User(Fault,1,0);
						msg_send = 1;
						Fault=0;
					}
					else if(!flag_check_preset){
						Msg_to_User(msg_err_max_discesa,1,0);
						msg_send = 1;
						Fault=0;
					}
					else{
						//Delay
						Wait_Func(NULL,100);
						//Visualizzo la quota individuata!
						float z = cage_Z - Vx[Az].Cpos*Vx[Az].Fix + pos_corrente_mm_cage - zam;
						int len = snprintf(txt_messaggio[lng],32,messaggio_esito_contatto[lng],z);
						txt_messaggio[lng][len]='\0';
						Menu(MESSAGGIO_view,0);
						//Invio messaggio a Skipper
						float x = Vx[Ax].Cpos*Vx[Ax].Fix-xpi-JogGetOffsetX();
						float y = Vx[Ay].Cpos*Vx[Ay].Fix-ypi-JogGetOffsetY();
						int i = sprintf(usb_buf,"\\jcc=%.3f,%.3f,%.3f\r",x,y,z);
						Write_stringa(usb_buf,i);
					}
				
					pos_intermedia_cage = save_pos_intermedia_cage;
					Percent = save_perc;
					posZ = save_z;
					Pos_assi(zmove_c);
					
					if(!cage_dw) CageUp(true);
					
					if(!Fault) JogStart();
				}
				break;
				
			case rq_preset_calibro:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					PresetCalibro(0,true);
					if(!Fault) JogStart();
				}
				break;
				
			case rq_custom_tool_on_off:
				if(!Check_Stato(chk_selettore)){
					int itool = menu[menu_sel_row].cmd >> 16;
					if(0<=itool && itool<NUM_CUSTOM_TOOL){
						if(stato_custom_tool[itool])
							//Spegne
							CustomToolOff(itool,false);
						else
							//Accende
							CustomToolOn(itool);
					}
					if(!Fault) JogStart();
				}
				break;
				
			case rq_custom_tool_preset:
				if(!Check_Stato(chk_selettore | chk_pos_home)){
					int itool = menu[menu_sel_row].cmd >> 16;
					CustomToolPreset(itool);
					if(!Fault) JogStart();
				}
				break;

			case rq_move_xy:		// XY in posizione iniziale
				StopMovimento();
				Jog_Sequence(M_POS_ASSI_JOG);
				break;

			case rq_jma:			// pos. assi
				StopMovimento();
				posX = xjpos;
				posY = yjpos;
				posZ = zjpos;
				posA = ajpos;
				posB = bjpos;
				Pos_assi(xmove_c | ymove_c | zmove_c | amove_c | bmove_c);
				goto contact_ok;

			case rq_jpreset:
				Preset(true, 0.0, 0.0,true);
				goto contact_ok;

			case rq_jxmeno:
				Bordo_Foro(Ax, -10);
				goto contact_ok;

			case rq_jxpiu:
				Bordo_Foro(Ax, 10);
				goto contact_ok;

			case rq_jymeno:
				Bordo_Foro(Ay, 10);
				goto contact_ok;

			case rq_jypiu:
				Bordo_Foro(Ay, -10);

			contact_ok:
				if(Fault) {
					Send_Iparm(99, RxTx_rid);
					if(Fault == msg_op_non_completata) Fault = 0;
				}
				else {
					Send_Pos_Assi(0);
					Send_Iparm(100, RxTx_rid);
				}
				break;

			case rq_preset:
			
				switch(cgm){
						
				case TGM_MONO:
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_rpm0))
						PresetMonoMandrino(NULL);
					if(!Fault) JogStart();
					break;
				case TGM_MULTI:
				case TGM_MULTI_PNEU:
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione)){
						if(nts>=1 && nts<=4 && (MMandrino[nts-1].abm & 0x11)==0x11)
							Preset_MMandrino(nts,NULL);
						else
							Fault_s = msg_funz_indisponibile;
						
						if(req_agg_flash)
							SalvaParametri(AREA_PARAMETRI_EXT,false);
						
						if(!Fault) JogStart();
					}
					break;
				default:
					Fault_s = msg_funz_indisponibile;
				}
				break;
				
			case rq_preset_all:
				switch(cgm){
				case TGM_MULTI:
				case TGM_MULTI_PNEU:
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione)){
						if((MMandrino[0].abm & 0x11)==0x11)
							Preset_MMandrino(1,NULL);
						if(!Fault && (MMandrino[1].abm & 0x11)==0x11)
							Preset_MMandrino(2,NULL);
						if(!Fault && (MMandrino[2].abm & 0x11)==0x11)
							Preset_MMandrino(3,NULL);
						if(!Fault && (MMandrino[3].abm & 0x11)==0x11)
							Preset_MMandrino(4,NULL);
						if(!Fault) JogStart();
						
						if(req_agg_flash)
							SalvaParametri(AREA_PARAMETRI_EXT,false);
					}
					break;
				default:
					Fault_s = msg_funz_indisponibile;
				}
				break;
				
			case rq_set_pneu_spindle:
				if(!Check_Stato(chk_selettore | chk_pressione)){
					DiacuLama_Off();
					Toggle_Pneu_Spindle(nts);
					if(!Fault) JogStart();
				}
				break;
				
// --------- CAMBIO UTENSILE


			case rq_clamp:
			case rq_load:
			case rq_unload:
			case rq_change:
			case rq_preset_cu:
			case rq_preset_cu_all:
			case rq_move_mag:
				if(cgm == TGM_ATC) CU_Jog_Function(m);
				break;


// --------- CAMBIO UTENSILE DIA


			case rq_cambio_ut_dia_96:
			case rq_cambio_ut_dia_97:
			case rq_cambio_ut_dia_98:
				i = m - rq_cambio_ut_dia_96 + 96;

				if(!(status & pos_home)) {
					Fault_s = msg_non_consentito;
					break;
				}

				Diacu_Cambio_Utensile(i);
				break;


			case rq_allinea_lastra1:
			case rq_allinea_lastra2:
			case rq_allinea_lastra3:
				i = m - rq_allinea_lastra1;
				Allinea_Lastre(i);
				break;


			case rq_mappa_lastra:
				Mappatura_Lastra();
				break;


// --------- CAMBIO ANELLO


			case rq_can_scarico:
				if(!(status & pos_home)) {
					Fault_s = msg_non_consentito;
					break;
				}
				if(!Subprogram_CheckRunning(&CaProgData)) {
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione)){
						DiacuLama_Off();
						Cambio_Anelli(M_SCARICO_ANELLO);
						if(!Fault) JogStart();
					}
				}
				break;

			case rq_can_carico:
				if(!(status & pos_home)) {
					Fault_s = msg_non_consentito;
					break;
				}
				if(!Subprogram_CheckRunning(&CaProgData)) {
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione)){
						DiacuLama_Off();
						Cambio_Anelli(M_CARICO_ANELLO);
						if(!Fault) JogStart();
					}
				}
				break;

			case rq_can_deposito:
				if(!(status & pos_home)) {
					Fault_s = msg_non_consentito;
					break;
				}
				if(!Subprogram_CheckRunning(&CaProgData)) {
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione)){
						DiacuLama_Off();
						Cambio_Anelli(M_DEPOSITO_ANELLO);
						if(!Fault) JogStart();
					}
				}
				break;

			case rq_can_prelievo:
				if(!(status & pos_home)) {
					Fault_s = msg_non_consentito;
					break;
				}
				if(!Subprogram_CheckRunning(&CaProgData)) {
					if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione)){
						DiacuLama_Off();
						Cambio_Anelli(M_PRELIEVO_ANELLO);
						if(!Fault) JogStart();
					}
				}
				break;

		}

		if(!Fault) JogStart();
	}
}


// --------------------------------------------------------------


segment("pm_sdram") void Jog_Selezione_Asse(void) {

	int tentativi = 0;
	
js00:

	if(tentativi++ > HMA){
		V_nro = 0;
		Fault = msg_nessun_asse;
		goto js01;
	}
	
	if(V_nro < 0 || V_nro > HMA-1) V_nro = 0;
	
	
	if(!VxAbi(V_nro)) {
		V_nro++;
		goto js00;
	}
	
js01:
	
	if(cgd == GD_DIALAMA) {
		// non accetta la selezione asse C se lama up
		if(V_nro == 5) {
			if(CHK_MSPINDLE_04_UP && DEFINED_MSPINDLE_04_DW) {
				V_nro++;
				goto js00;
			}
		}
	}
	

	//Azzera il contatore tacche voltantino
	Azzera_Volantino();
	
	//Aggiorna i limiti di movimento
	UpdateJogAxisLimit(V_nro);
	
	AXES_view = V_nro;
	V_addr = (char*)&Vx + V_nro * AVL;
	

	Menu(POS_view,0);
}


// --------------------------------------------------------------


segment("pm_sdram") void Volantino(int dlf) {

	int		cnt, i, m, nz;
	float 	tmp, Vtmp;

	if(flag_vl){
		// se sono in Jog da pannello di controllo
		if(time_counter-time_flag_vl>200*msec){
			Azzera_Volantino();
			flag_vl = 0;
		}
	}
	
	if(opt & opt_dvl) return;				// se volantino disabilitato

	timer2 = time_counter;
	m = abs(timer2-timer0);
	if(m < dlf) return;

	timer0 = time_counter;
	tacca = ntacche-ntacche_old;			// conteggio movimento del volantino
	
	//Se cambio menu azzero volantino
	if(menu_precedente!=menu_corrente){
		menu_precedente=menu_corrente;
		Azzera_Volantino();
	}
	
	// se sono in Jog da pannello di controllo
	if(flag_vl) return;	

	if(tacca) {							// se e' stato mosso
		cnt = tacca;
		tmp = cnt - 64;
		if(tmp > 0) cnt -=128;
		tmp = cnt + 64;
		if(tmp < 0) cnt +=128;
		ntacche_old = ntacche;

		if(cnt < 0) flag_move |=0x02;		// antiorario
		else flag_move &=0xfd;

		if(menu_move_axis) flag_move |=0x01;	// in movimento
		timer1=0;
	}
	else {
		cnt=0;
		timer1++;
		if(timer1==2) flag_move = 0;
	}
	
	if(!menu_move_axis) {				// se menu non prevede il movimento assi
		/*if(abs(ntacche) >= filtro_tacche_menu) {
			if(ntacche < 0) flag_move &=0xfd;		// antiorario
			else flag_move |=0x02;
			tacca = ntacche/filtro_tacche_menu;			// conteggio movimento del volantino
			ntacche = 0;
		}*/
		return;
	}
	
	
	Vtacche[indVt] = abs(cnt);			// agg. vettore tacche
	indVt++;
	if(indVt>=SIZE_VTACCHE) indVt=0;

	m =	nz = 0;
	for (i=0;i<SIZE_VTACCHE;i++) {				// sommatoria vettore tacche
		m += Vtacche[i];
		if(Vtacche[i]) nz++;
	}

	tmp = (float)m / SIZE_VTACCHE;
	Vtmp = (tmp*tmp) / 0.1;

	if(Vtmp > Vx[V_nro].mx_Vel) Vtmp = Vx[V_nro].mx_Vel;

	// se movimento libero in test.
	if(vmm>0.1) {
		if(nz<3) Jog_Vl = 0.0;				// filtro sul vettore tacche.
		else Jog_Vl = Vtmp;
	}
	else Jog_Vl=10;

	if(Verifica_Pulsante_Abilitazione())
		Jog_Vl=0;

	if(Alarms & Alm_selettore) {	
					// con selettore modale attivo
		if(Jog_Vl > 30.0) 
			Jog_Vl = 30.0;// riduce velocità a 30 mm/sec
	}
}


// --------------------------------------------------------------
// ritorna 0 se il consenso non e' richiesto oppure
// se e' premuto il pulsante di abilitazione
// ritorna 1 altrimenti

segment("pm_sdram") int Verifica_Pulsante_Abilitazione(void) {

	if(!(Alarms & Alm_selettore)) return 0;
	int ret = 0;
	if(IAX_port & 0x00c0)
		//pulsante di abilitazione non premuto
		ret=1;
		
	if(!ret && stato_vl) ntacche_old = ntacche;
	stato_vl = ret;
	ResetContatoreSicurezza();
	return ret;
}

// --------------------------------------------------------------


segment("pm_sdram") void Set_Mov_Min(void) {

	if(vmm>0.1)  {					// movimento libero in test.
		if(flag_host & 0x80) Jog_Vl = 60.0;
		else Jog_Vl = 27.0;
	}
	else Jog_Vl=10;
}


// --------------------------------------------------------------


segment("pm_sdram") void Attendi_Arresto_Asse(void) {

	flag_move=0;		// annulla rq di movimento
	Jog_Vl=0;			// velocità a 0

	do {
		Jog_control();

		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return;

	}while (Vx[V_nro].Iflag & c_move_in);
	
	//Alla fine azzera pure il contatore tacche volantino
	Azzera_Volantino();
}


//---------------------------------------------------
//-													-
//-			GESTIONE SEQUENZE DI JOG				-
//-													-
//---------------------------------------------------

extern char** msg_testi[];

segment("dm_sdram") SUBPROGRAM_DATA JogProgData;

int Seq_Jog(SUBPROGRAM_DATA *subp);

segment("pm_sdram") int	Jog_Sequence(int funct)	{
	
	return Subprogram_Start(funct,
		&JogProgData,
		Seq_Jog,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);
}


segment("pm_sdram") int Seq_Jog(SUBPROGRAM_DATA *subp) {

	int		i, m;
	char	*p;

	switch (subp->phase)	{

		case 0:
			return Subprogram_GetLine(subp);

// --------------------------------------------------------------


		case 701:		// movimento rapido assi XYZABCVWU
			if(status & pos_home) {
				m = 0;
				if(subp->function & X_funct) {
					m |= xmove_c;
					posX = subp->X_value;
				}

				if(subp->function & Y_funct) {
					m |= ymove_c;
					posY = subp->Y_value;
				}

				if(subp->function & Z_funct) {
					m |= zmove_c;
					posZ = subp->Z_value;
				}

				if(subp->function & A_funct) {
					m |= amove_c;
					posA = subp->A_value;
				}

				if(subp->function & B_funct) {
					m |= bmove_c;
					posB = subp->B_value;
				}

				if(subp->function & C_funct) {
					m |= cmove_c;
					posC = subp->C_value;
				}

				if(subp->function & V_funct) {
					m |= vmove_c;
					posV = subp->V_value;
				}

				if(subp->function & W_funct) {
					m |= wmove_c;
					posW = subp->W_value;
				}
				subp->save_vxr = vxr;
				if(subp->function & F_funct) vxr = subp->F_value / 60.0;

				Pos_assi(m);

				vxr = subp->save_vxr;
			}

			subp->phase = 0;
			break;


// --------------------------------------------------------------


		case 702:		// movimento rapido assi XYZABC in pos iniziale + delta
			if(status & pos_home) {
				m = 0;
				if(subp->function & X_funct) {
					m |= xmove_c;
					posX = xpi + subp->X_value+ JogGetOffsetX();
				}

				if(subp->function & Y_funct) {
					m |= ymove_c;
					posY = ypi + subp->Y_value + JogGetOffsetY();
				}

				if(subp->function & Z_funct) {
					m |= zmove_c;
					posZ = zpi + subp->Z_value;
				}

				if(subp->function & A_funct) {
					m |= amove_c;
					posA = api + subp->A_value;
				}

				if(subp->function & B_funct) {
					m |= bmove_c;
					posB = bpi + subp->B_value;
				}

				if(subp->function & C_funct) {
					m |= cmove_c;
					posC = cpi + subp->C_value;
				}

				subp->save_vxr = vxr;
				if(subp->function & F_funct) vxr = subp->F_value / 60.0;

				Pos_assi(m);
				vxr = subp->save_vxr;
			}

			subp->phase = 0;
			break;
		
		case 703:		// homing su sensore induttivo se home non noto
			if(status & pos_home){
				subp->phase = 0;
				break;
			}
			for (i=0; i<HMA; i++) Vx[i].Iflag = 0;
			IntFA= (char*)&GoHome_int;	// interrupt function address
			Ve = vlh;
			if(subp->function & F_funct) Ve = subp->F_value / 60.0;
			if(subp->function & X_funct) AsseinHome(Ax);
			if(subp->function & Y_funct) AsseinHome(Ay);
			if(subp->function & Z_funct) AsseinHome(Az);
			if(subp->function & A_funct) AsseinHome(Aa);
			if(subp->function & B_funct) AsseinHome(Ab);
			if(subp->function & C_funct) AsseinHome(Ac);
			if(subp->function & W_funct) AsseinHome(Aw);
			subp->phase += 1000;
			break;

		case 1703:
			for (i=0; i<HMA; i++) {
				if(Vx[i].Iflag & c_move_in) return 0;
			}
			// fissa l'errore di posizione
			if(subp->function & X_funct)
				Home_Azzera_Pos_Assi(Ax);
			
			if(subp->function & Y_funct)
				Home_Azzera_Pos_Assi(Ay);
			
			if(subp->function & Z_funct)
				Home_Azzera_Pos_Assi(Az);
			
			if(subp->function & A_funct)
				Home_Azzera_Pos_Assi(Aa);
			
			if(subp->function & B_funct)
				Home_Azzera_Pos_Assi(Ab);
			
			if(subp->function & C_funct)
				Home_Azzera_Pos_Assi(Ac);
			
			if(subp->function & W_funct)
				Home_Azzera_Pos_Assi(Aw);
			
			subp->phase = 0;
			break;

			
// --------------------------------------------------------------

		case 711:		// check tavora rotante a 0 o 180°
			if((CHK_TRS0) || (CHK_TRS180)) subp->phase = 0;
			else Fault = msg_alm_pos_trs;
			break;	

		default:
			//Gestione comune sottoprogrammi
			if(Subprogram_Common(subp))
				break;
		
			Fault = msg_funz_indisponibile;
			break;
	}
	
	//Gestione del fault
	if(Fault) Subprogram_Fault(subp);

	return Fault;
}	

segment("pm_sdram") void UpdateJogAxisLimit(int axis_index){
	
	//Calcola limite movimento per l'asse corrente in funzione della posizione di tutti gli assi
	lim_inf_jog = 0;
	lim_sup_jog = 0;
	//Disabilita limiti
	lim_jog_flag = 0;
	
	float lim_inf = -FLT_MAX,lim_sup=FLT_MAX;
	if(CalcolaLimitiMovimento(axis_index,jog_ox,jog_oy,jog_preset,&lim_inf,&lim_sup)){
		//Se limite inferiore valido, lo abilita
		if(lim_inf != -FLT_MAX){
			lim_inf_jog = (int)(lim_inf * Vx[axis_index].Fxi);
			lim_jog_flag |= 0x1;
		}
		if(lim_sup != FLT_MAX){
			lim_sup_jog = (int)(lim_sup * Vx[axis_index].Fxi);
			lim_jog_flag |= 0x2;
		}
	}
}
segment("pm_sdram") void Azzera_Volantino(void) {

	int i;
	memset(Vtacche, 0 ,SIZE_VTACCHE*sizeof (int));
	indVt = 0;
	ntacche_old = ntacche;	// conteggio movimento del volantino
	timer0 = time_counter;
	flag_move = 0;
}




segment("pm_sdram") void JogStart(void){
	int i;
	
	flag_move = 0;

	for (i=0; i<HMA; i++)
		Vx[i].Iflag = 0;

	IntFA = (char*)&Jog_int;
}


//-------------------------------------------------------------------

segment("pm_sdram") void JogEnd(void){
	int i;
	
	flag_move = 0;;

	for (i=0; i<HMA; i++)
		Vx[i].Iflag = 0;

	StopMovimento();
}


segment("pm_sdram") void JogClearOffset(){
	jog_device = 0;
	jog_ox = 0;
	jog_oy = 0;
	jog_preset = 0;	
}


segment("pm_sdram") float JogGetOffsetX(){
	float offset_x = jog_ox;
	return offset_x;
}


segment("pm_sdram") float JogGetOffsetY(void){
	float offset_y = jog_oy;
	return offset_y;
}

segment("pm_sdram") void JogResetDevices(void) {
	DiacuLama_Off();
	if(cgm == TGM_ATC) Muovi_Magazzino(M_CHIUDE_MAGUT,true);	
}


// --- eof

