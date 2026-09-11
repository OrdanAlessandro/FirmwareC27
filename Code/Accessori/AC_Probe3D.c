#include "..\Utility\V9.h"
#include "..\Utility\Circle3.h"


segment("pm_sdram") bool Probe3D_Present(){
	//Tastatori disabilitati
	if(!(acs & Tastatore))
		return false;
	//Probe 3D non presente
	if(!(probe3d_flag & probe3d_flg_exist))
		return false;
		
	return true;
}


segment("pm_sdram") void ApplyLimit(int axis,int direction,float *inout_val){
	
	
	float Ls = Vx[axis].Ls;
	float Li = Vx[axis].Li;
	
	//Nessun limite impostato
	if(Li == Ls) return;
	
	if(Vx[axis].Cfq<0){
		Ls = -Vx[axis].Li;
		Li = -Vx[axis].Ls;
	}

	if(direction>0){
		//Testa limite superiore
		if(*inout_val > Ls)
			*inout_val = Ls-0.001;
	}
	else if(direction < 0){
		//Testa limite inferiore
		if(*inout_val < Li)
			*inout_val = Li+0.001;
	}
}


segment("pm_sdram") int Probe3D_Up(bool check_sensor) {
	
	if(!(acs & Tastatore) || (probe3d_flag & probe3d_flg_exist)==0) return 0;	//Accessorio non presente
	
	if(probe3d_tool == 0 && DEFINED_PROBE3D_UP){
		
		PROBE3D_UP;
	
		if(check_sensor){
			int timeout = time_counter + 5000*msec;
		
			//Attende eventuale pneumatismo alzato
			if(!Fault && DEFINED_CHK_PROBE3D_UP){
				while(!CHK_PROBE3D_UP){
					if(Check_Allarmi(chk_emergenza | 
								 chk_selettore | 
								 chk_pressione | 
								 chk_user,
								 0)) break;
					if(time_counter>timeout){
						Fault = msg_allarme_pneumatica_probe;
						break;
					}
				}
			}
		}
	}
	
	return Fault;
}


segment("pm_sdram") int Probe3D_DownOn(void) {

	probe3d_attivo = 0;		//Da Probe3D_DownOn
	
	if(!Probe3D_Present()) return 0;	//Accessorio non presente
	
	//Abilita controllo integrità prima di UP/DW se richiesto
	if(probe3d_flag & probe3d_flg_integ_always_on)
		probe3d_attivo |= probe3d_chk_contatto;	//Abilita se probe3d_flg_integ_always_on
	
	//Verifica se l'uscita di down non era attiva
	bool aspetta_down = !CHKOUT_PROBE3D_DW;
	
	if(probe3d_tool == 0)
		PROBE3D_DW;
		
	//Attiva il sensore
	
	PROBE3D_ON;
	
	int timeout = time_counter + 5000*msec;
	if(DEFINED_CHK_PROBE3D_READY){
		while(!CHK_PROBE3D_READY){
			if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_pressione | 
						 chk_user,
						 0)) break;
			if(time_counter>timeout){
				Fault = msg_problemi_probe3d;
				break;
			}
		}
	}
	
	//Attende eventuale pneumatismo abbassato
	if(!Fault && probe3d_tool == 0 && DEFINED_PROBE3D_DW){
		//Se è definito il sensore di down aspetta la sua attivazione
		if(DEFINED_CHK_PROBE3D_DW){
			while(!CHK_PROBE3D_DW){
				if(Check_Allarmi(chk_emergenza | 
							 chk_selettore | 
							 chk_pressione | 
							 chk_user,
							 0)) break;
				if(time_counter>timeout){
					Fault = msg_allarme_pneumatica_probe;
					break;
				}
			}
			//Completato l'abbassamento se deve aspettare il down attende un po' per mascherare eventuali
			//attivazione del sensore dovute al colpo dato dalla battuta del pneumatismo
			if(aspetta_down)
				Wait_Func(NULL,500);
		}
		else if(aspetta_down)
			//Se il sensore di down non è definito aspetta 1.5 secondi per l'abbassamento
			Wait_Func(NULL,1500);
	}
		
	
	if(Fault){
		PROBE3D_OFF;
		return Fault;
	}
	
	probe3d_attivo = probe3d_chk_attivo|probe3d_chk_contatto; //da Probe3D_DownOn
	return 0;
}


segment("pm_sdram") int Probe3D_UpOff(void) {
	
	probe3d_attivo = 0;
	
	if(!Probe3D_Present()) return 0; //Accessorio non presente
		
	//Abilita controllo integrità prima di UP/DW se richiesto
	if(probe3d_flag & probe3d_flg_integ_always_on)
		probe3d_attivo |= probe3d_chk_contatto;	//Abilita se probe3d_flg_integ_always_on
	
	PROBE3D_OFF;
	
	Probe3D_Up(false);
	
	int timeout = time_counter + 5000*msec;
	if(DEFINED_CHK_PROBE3D_READY){
		while(CHK_PROBE3D_READY){
			if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_pressione | 
						 chk_user,
						 0)) break;
			if(time_counter>timeout){
				Fault = msg_problemi_probe3d;
				break;
			}
		}
	}
	
	//Attende eventuale pneumatismo alzato
	Probe3D_Up(true);
	
	return Fault;
}


segment("pm_sdram") int SetStopDaOperatoreSuPausa(POS_ASSI_DATA *data){
	//Controlla eventuali richieste da operatore, gestisce la pausa come stop!
	if(request == rq_pause) Fault = msg_stop_operatore;
	return Fault;
}

segment("pm_sdram") int Probe3D_RicercaContatto(POS_ASSI_DATA *data_in) {
	PROBING_DATA data;
	data.mdata = data_in;
	data.attesa_ripetizione_ms = 100;
	data.velocita_fine = 1;
	
	return Probe3D_RicercaContattoEx(&data);
}

segment("pm_sdram") int Probe3D_RicercaContattoEx(PROBING_DATA *data_in) {
	//Preset su contatto tastatore 3D: effettua pos assi lungo il movimento previsto
	//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
	
	POS_ASSI_DATA data_loc = *(data_in->mdata);
	POS_ASSI_DATA *data = &data_loc;
	
	float dist_uscita_sensore = 0.25;
	
	//Attesa prima di ripetere la tastatura la seconda volta
	int attesa_ripetizione_ms = data_in->attesa_ripetizione_ms;
	
	//Velocità mm/s di seconda ricerca contatto
	float velocita_fine = data_in->velocita_fine;
	
	//Posizione di partenza, utilizzata per l'uscita da sensore
	V9 start_pos;
	V9_Clear(&start_pos);
	V9_GetPosAssi(&start_pos,data->function);
	
	V9 end_pos;
	V9_Clear(&end_pos);
	end_pos.x = data->X_value;
	end_pos.y = data->Y_value;
	end_pos.z = data->Z_value;
	
	V9 v = V9_CreateDifference(&end_pos,&start_pos);
	//Annullo le coordinate che non partecipano al movimento prima di normalizzare
	V9_Clear2(&v,~data->function);
	V9_Normalize(&v);

	//Utilizza un vettore locale per impostare parametro di decelerazione da usare al contatto
	
	VETTORE_RICERCA_CONTATTO	Vloc={0};
	//Imposto accelerazione e accelerazione inversa
	float accel_arresto = 2000;
	//Massima compressione
	float max_compressione = 1;	//mm
	
	//Riduce la compressione e aumenta l'accelerazione per tastature Z
	if(data->Z_value!=0){
		max_compressione = 0.25;
		accel_arresto=5000;
	}
	
	//Accelerazione limite asse in livelli/ciclo^2
	float accel_arresto2 = (float)((double)accel_arresto * Fxi_spazio_riferimento / (50000.*50000.));
	
	//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
	Vloc.AccArresto = accel_arresto2 * Fix_velocita_riferimento;
	//Accelerazione utilizzata a denominatore per il calcolo dello spazio di accelerazione, mm/s^2
	Vloc.AccArresto_inv = 1/(2* accel_arresto2 * Fix_accelerazione_riferimento);
	
	VETTORE_RICERCA_CONTATTO	Vloc1 = Vloc;
	data->vect_addr = (VETTORE*)&Vloc;
	
	//Calcola la massima velocità per arresto controllato in al più un determinato spazio di frenata
	data->function |= F_funct;

	float max_vel = sqrt(max_compressione*2*accel_arresto);

	if(data->F_value==0)
		data->F_value = fminf(max_vel,vxi);
	else 
		data->F_value = fminf(data->F_value,max_vel);

	if(data->flag_emergenza == 0)
		data->flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;

	data->c_routine = &SetStopDaOperatoreSuPausa;
	data->asm_routine = (char*)&Tastatore3DRicercaContatto;
	
	//Disabilita allarme contatto probe
	int save_probe3d_attivo = probe3d_attivo;
	
	probe3d_attivo &= ~probe3d_chk_contatto; //Ricerca contatto ON
	
	for(;;){
	
		//Esegue il movimento di ricerca contatto
		flag_check_preset = 0;
		if(PosAssi(data))
			break;
	
		//Se non ha impostato il flag allora non c'è stato contatto!
		if(!flag_check_preset){
			Fault = msg_mancato_contatto;
			break;
		}
	
		//Se arriva qui ha trovato il contatto e ha effettuato arresto controllato. Deve invertire la direzione
		//del movimento ed effettuare un'uscita da sensore, la posizione di contatto è stata salvata su SpContatto
		data->X_value = Vx[Ax].Fix * (Vloc.xid+Vloc.SpContatto*Vloc.cosx) - v.x * dist_uscita_sensore;
		data->Y_value = Vx[Ay].Fix * (Vloc.yid+Vloc.SpContatto*Vloc.cosy) - v.y * dist_uscita_sensore;
		data->Z_value = Vx[Az].Fix * (Vloc.zid+Vloc.SpContatto*Vloc.cosz) - v.z * dist_uscita_sensore;
		data->vect_addr = NULL;
		data->asm_routine = NULL;
		data->F_value = vxr;
		data->function |= F_funct;
		
		//Attenzione! Anche se in origine avevo comandato il movimento XY, in presenza di movimento reale nullo
		//Vloc.xid e Vloc.yid non vengono calcolati. Di conseguenza qui rischiavo di eseguire un movimento a 0!
		if(!Vloc.cosx) data->function &= ~X_funct;
		if(!Vloc.cosy) data->function &= ~Y_funct;
		if(!Vloc.cosz) data->function &= ~Z_funct;
		
		if(PosAssi(data))
			break;
			
		//Attende prima di ripetere
		Delay_Msec(attesa_ripetizione_ms);
		
		//Se il probe 3D è ancora attivo ==> problema!
		if(CHK_PROBE3D_PRESET)
			Fault = msg_errore_contatto_imprevisto;

		//Ricerca sensore nuovamente a bassa velocità, disabilita % per non rallentare troppo se % già bassa
		data->X_value = end_pos.x;
		data->Y_value = end_pos.y;
		data->Z_value = end_pos.z;
		data->F_value = velocita_fine; //era 1mm/s
		data->function |= F_funct;
		data->asm_routine = (char*)&Tastatore3DRicercaContatto;
		Vloc = Vloc1;
		data->vect_addr = (VETTORE*)&Vloc;		
		data->disabilita_percentuale = true;
	
		flag_check_preset = 0;
		if(PosAssi(data))
			break;
			
		//Se non ha impostato il flag allora non c'è stato contatto!
		if(!flag_check_preset){
			Fault = msg_mancato_contatto;
			break;
		}

		//Uscita da sensore
		//L'uscita da sensore la effettua a bassa velocità e accelerazione nulla
		data->vect_addr = NULL;
		data->X_value = start_pos.x;
		data->Y_value = start_pos.y;
		data->Z_value = start_pos.z;
		data->F_value = velocita_fine/20.; //era 0.05mm/s
		data->function |= F_funct;
		data->asm_routine = (char*)&Tastatore3DUscitaContatto;		
		data->disabilita_accelerazione = true;	
		data->disabilita_percentuale = true;
		
		flag_check_preset = 0;
		if(PosAssi(data))
			break;
	
		//Se non ha impostato il flag allora non ha completato l'operazione correttamente
		if(!flag_check_preset)
			Fault = msg_mancato_contatto;
					
		break;
	}
	//Reimposta il flag probe3d_attivo
	probe3d_attivo = save_probe3d_attivo;
	
	return Fault;
}


/* 	Routine di ricerca contatto bordo cilindro ad un certo angolo.
	Condizioni iniziali: posizione al centro
	Condizioni finali: posizione al bordo a quota di svincolo
	
	Parametri:
		center posizione XY del centro teorico per il calcolo della ricerca, Z a svincolo
	
	Ritorna: out_point.x,out_point.y posizione del contatto
		0 se Ok
		Fault se errore

*/
segment("pm_sdram") int RicercaContattoBordoCilindroProbe3D(V3 center,double angleDeg,const DatiRicercaContatto *params,V3 *out_point){
	POS_ASSI_DATA data = {0};
	double angleRad = Deg2Rad(angleDeg);
	
	V3 dir={0};
	dir.x = cos(angleRad);
	dir.y = sin(angleRad);
	
	data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
	
	//Muove a raggio esterno
	data.X_value = center.x + dir.x*params->raggio_iniziale;
	data.Y_value = center.y + dir.y*params->raggio_iniziale;
	
	ApplyLimit(Ax,1,&data.X_value);
	ApplyLimit(Ay,1,&data.Y_value);	
	
	data.function = X_funct|Y_funct;
	if(PosAssi(&data)) return Fault;

	//Discesa
	data.Z_value = params->z_ricerca;
	data.function = Z_funct;
	if(PosAssi(&data)) return Fault;

	//Ricerca contatto
	data.X_value = center.x + dir.x*params->raggio_finale;
	data.Y_value = center.y + dir.y*params->raggio_finale;
	data.F_value = params->feedrate;
	data.function = X_funct|Y_funct|F_funct;

	probe3d_attivo &= ~probe3d_chk_contatto;//Ricerca contatto ON
	if(Probe3D_RicercaContatto(&data)) return Fault;

	if(out_point){
		out_point->x = Vx[Ax].Cpos * Vx[Ax].Fix;
		out_point->y = Vx[Ay].Cpos * Vx[Ay].Fix;
	}

	//Ritorno a raggio esterno
	data.X_value = center.x + dir.x*params->raggio_iniziale;
	data.Y_value = center.y + dir.y*params->raggio_iniziale;
	data.function = X_funct|Y_funct;
	if(PosAssi(&data)) return Fault;

	probe3d_attivo |= probe3d_chk_contatto;//Ricerca contatto OFF

	//Svincola Z
	data.Z_value = center.z;
	data.function = Z_funct;
	if(PosAssi(&data)) return Fault;
	
	return 0;
}


/*	Routine di ricerca del centro di un cilindro allineato a Z:
	Condizioni iniziali: NN
	Condizioni finali:
		- Assi fermi
		- Sonda alla posizione di partenza
		
	Parametri:
		ripetizioni quante volte ripetere la misura, di volta in volta centrandosi nel centro calcolato
		pos.x,pos.y posizione iniziale ricerca del centro
		pos.z quota di sicurezza per i posizionamenti
		feedrate: velocità ricerca in mm/min
		z_ricerca quota z di ricerca contatto
		avv_rapido: indicare 0 per nessun rapido, oppure in mm la distanza di avvicinamento
			in rapido laterale dalla seconda misurazione
		raggio_iniziale: raggio di partenza ricerca contatto	
		raggio_finale: raggio di massima ricerca contatto (raggio_finale<raggio_iniziale), indicare 0 per cercare fino a pos

	Ritorna: out_pos.x,out_pos.y posizione del centro misurate
		0 se Ok
		Fault se errore
*/

segment("pm_sdram") int RicercaCilindroProbe3D(V3 pos,DatiRicercaContatto params,V3 *out_center,float *out_radius){
	
	// salva la posizione iniziale
	double pos_iniX = Vx[Ax].Cpos * Vx[Ax].Fix;	
	double pos_iniY = Vx[Ay].Cpos * Vx[Ay].Fix;
	double pos_iniZ = Vx[Az].Cpos * Vx[Az].Fix;

	float radius = 0;
	int n;
	float save_Percent = Percent;
	POS_ASSI_DATA data = {0};
	V3 center = {0};
	V3 center_medio = {0};
	Circle3 circle;
	V3 Px1 = {0},Px2 = {0},Py1 = {0},Py2 = {0};
	
	if(Percent>100) Percent = 100;
	if(params.ripetizioni<1) params.ripetizioni = 1;
	
	for(n=0;n<params.ripetizioni && Fault==0;n++){

		if(n>0){
			//Reimposta la posizione di ricerca nel centro calcolato all'iterazione precedente	
			pos.x = center.x;
			pos.y = center.y;
		}

		//Abilita, se non lo era, l'allarme su contatto tastatore
		probe3d_attivo |= probe3d_chk_contatto; //Inizio RicercaCilindroProbe3D

		ClearPosAssiData(&data);

		data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
	
		//Svincola se la Z attuale è più bassa di quella di misura
		if(pos.z<pos_iniZ){
			//Svincola
			data.Z_value = pos.z;
			data.function = Z_funct;
			if(PosAssi(&data)) goto exit_function;
		}
		
		//Posiziona nel punto centrale di ricerca
		data.X_value = pos.x; data.Y_value = pos.y;
		data.function = X_funct|Y_funct;
		if(PosAssi(&data)) goto exit_function;
		
		if(params.angoli_specificati){
			V3 P1 = {0},P2 = {0},P3 = {0};
			//Ricerca contatto 1
			if(RicercaContattoBordoCilindroProbe3D(pos,params.angolo1,&params,&P1)) goto exit_function;
			//Ricerca contatto 2
			if(RicercaContattoBordoCilindroProbe3D(pos,params.angolo2,&params,&P2)) goto exit_function;
			//Ricerca contatto 3
			if(RicercaContattoBordoCilindroProbe3D(pos,params.angolo3,&params,&P3)) goto exit_function;
			
			if(!Circle3_Create3Point2(&circle,P1.x,P1.y,0,P2.x,P2.y,0,P3.x,P3.y,0)){
				Fault = msg_errore_calcolo_centro;
				goto exit_function;
			}
			center = circle.centro;
			center.z = 0;
		}
		else{
			//Ricerca contatto SX
			if(RicercaContattoBordoCilindroProbe3D(pos,180,&params,&Px1)) goto exit_function;
			//Ricerca contatto in DX
			if(RicercaContattoBordoCilindroProbe3D(pos,0,&params,&Px2)) goto exit_function;
		
			//Muove sul punto medio trovato al centro
			data.X_value = (Px1.x+Px2.x)/2;
			if(PosAssi(&data)) goto exit_function;
		
			//Ricerca contatto DW
			if(RicercaContattoBordoCilindroProbe3D(pos,270,&params,&Py1)) goto exit_function;
			//Ricerca contatto UP
			if(RicercaContattoBordoCilindroProbe3D(pos,90,&params,&Py2)) goto exit_function;
	
			//Calcolo del centro---------------------------------------------------------

			center.x = (Px1.x + Px2.x)/2;
			center.y = (Py1.y + Py2.y)/2;
			center.z = 0;
		}
		
		//Calcola la somma dalla seconda misura in poi
		if(n>0 && params.ripetizioni>2 && params.media_misure)
			V3_Sum(&center,&center_medio,&center_medio);
			
	}
	
	if(params.ripetizioni>2 && params.media_misure)
		V3_Divide(&center_medio,params.ripetizioni-1,&center);
	
//Posizionamento alla posizione di partenza o al centro ----------------------------------------
	if(params.muovi_al_centro){
		data.X_value = center.x;
		data.Y_value = center.y;
	}
	else{
		data.X_value = pos_iniX;
		data.Y_value = pos_iniY;
	}
	
	data.function = X_funct|Y_funct;
	if(PosAssi(&data)) goto exit_function;

	data.Z_value = pos_iniZ;
	data.function = Z_funct;
	if(PosAssi(&data)) goto exit_function;
	
	if(params.angoli_specificati){
		radius = circle.raggio;
	}
	else{
		//Calcola il raggio medio del foro dato il centro calcolato e i 4 punti misurati Px1, Px2, Py1, Py2
		radius = sqrt(pow(Px1.x-center.x,2)+pow(Px1.y-center.y,2));
		radius += sqrt(pow(Px2.x-center.x,2)+pow(Px2.y-center.y,2));
		radius += sqrt(pow(Py1.x-center.x,2)+pow(Py1.y-center.y,2));
		radius += sqrt(pow(Py2.x-center.x,2)+pow(Py2.y-center.y,2));
		radius/=4;
	}
	
	if(out_center) *out_center=center;
	if(out_radius) *out_radius=radius;

exit_function:

	if(save_Percent!=Percent && Percent==100)
		Percent = save_Percent;

	if(probe3d_attivo) probe3d_attivo |= probe3d_chk_contatto; //Fine RicercaCilindroProbe3D
	
	return Fault;
}




/* 	Routine di ricerca contatto bordo foro ad un certo angolo.
	Condizioni iniziali: posizione al centro
	Condizioni finali: posizione al punto di contatto
	
	Ritorna: out_point.x,out_point.y posizione del contatto
		0 se Ok
		Fault se errore

*/
segment("pm_sdram") int RicercaContattoBordoForoProbe3D(double angleDeg,const DatiRicercaContatto *params,V3 *out_point){
	V9 pos={0};
	POS_ASSI_DATA data = {0};
	
	V9_GetPosAssi(&pos,X_funct|Y_funct|Z_funct);
	double angleRad = Deg2Rad(angleDeg);
	
	V3 dir={0};
	dir.x = cos(angleRad);
	dir.y = sin(angleRad);
	
	data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;

	//Muove a raggio esterno
	data.X_value = pos.x + dir.x*params->raggio_iniziale;
	data.Y_value = pos.y + dir.y*params->raggio_iniziale;
	
	ApplyLimit(Ax,1,&data.X_value);
	ApplyLimit(Ay,1,&data.Y_value);	
	
	data.function = X_funct|Y_funct;
	if(PosAssi(&data)) return Fault;

	//Ricerca contatto
	data.X_value = pos.x + dir.x*params->raggio_finale;
	data.Y_value = pos.y + dir.y*params->raggio_finale;
	data.F_value = params->feedrate;
	data.function = X_funct|Y_funct|F_funct;

	probe3d_attivo &= ~probe3d_chk_contatto;//Disattiva allarme contatto
	
	if(Probe3D_RicercaContatto(&data)) return Fault;

	if(out_point){
		out_point->x = Vx[Ax].Cpos * Vx[Ax].Fix;
		out_point->y = Vx[Ay].Cpos * Vx[Ay].Fix;
	}

	//Ritorno a raggio esterno
	data.X_value = pos.x + dir.x*params->raggio_iniziale;
	data.Y_value = pos.y + dir.y*params->raggio_iniziale;
	data.function = X_funct|Y_funct;
	if(PosAssi(&data)) return Fault;
	
	probe3d_attivo |= probe3d_chk_contatto;//Attiva allarme contatto

	return 0;
}



/*	Routine di ricerca del centro di un foro allineato a Z:
	Condizioni iniziali: NN
	Condizioni finali:
		- Assi fermi
		- Sonda alla posizione di partenza
		
	Parametri:
		ripetizioni quante volte ripetere la misura, di volta in volta centrandosi nel centro calcolato
		pos.x,pos.y posizione iniziale ricerca del centro
		pos.z quota di sicurezza per i posizionamenti
		feedrate: velocità ricerca in mm/min
		z_ricerca quota z di ricerca contatto
		avv_rapido: indicare 0 per nessun rapido, oppure in mm la distanza di avvicinamento
			in rapido laterale dalla seconda misurazione
		raggio_iniziale: raggio di partenza ricerca contatto, indicare 0 per partire da pos
		raggio_finale: raggio di massima ricerca contatto (raggio_finale>raggio_iniziale)

	Ritorna: out_pos.x,out_pos.y posizione del centro misurate
		0 se Ok
		Fault se errore
*/

	

segment("pm_sdram") int RicercaForoProbe3D(V3 pos,DatiRicercaContatto params,V3 *out_center,float *out_radius){
	
	// salva la posizione iniziale
	double pos_iniX = Vx[Ax].Cpos * Vx[Ax].Fix;	
	double pos_iniY = Vx[Ay].Cpos * Vx[Ay].Fix;
	double pos_iniZ = Vx[Az].Cpos * Vx[Az].Fix;
	double radius = 0;
	
	V3 Px1={0};
	V3 Px2={0};
	V3 Py1={0};
	V3 Py2={0};
	V3 center={0};
	V3 center_medio = {0};
	Circle3 circle;
	
	int n;
	float save_Percent = Percent;
	float raggio_iniziale = params.raggio_iniziale;
	
	POS_ASSI_DATA data = {0};
	
	if(Percent>100) Percent = 100;
	if(params.ripetizioni<1) params.ripetizioni = 1;
	
	for(n=0;n<params.ripetizioni && Fault==0;n++){

		if(n>0){
			//Reimposta la posizione di ricerca nel centro calcolato all'iterazione precedente	
			pos.x = center.x;
			pos.y = center.y;
			
			//Calcola il raggio medio del foro dato il centro calcolato e i 4 punti misurati Px1, Px2, Py1, Py2
			radius = sqrt(pow(Px1.x-center.x,2)+pow(Px1.y-center.y,2));
			raggio_iniziale = radius;
			
			radius = sqrt(pow(Px2.x-center.x,2)+pow(Px2.y-center.y,2));
			raggio_iniziale = fmin(raggio_iniziale, radius);
			
			radius = sqrt(pow(Py1.x-center.x,2)+pow(Py1.y-center.y,2));
			raggio_iniziale = fmin(raggio_iniziale, radius);
			
			radius = sqrt(pow(Py2.x-center.x,2)+pow(Py2.y-center.y,2));
			raggio_iniziale = fmin(raggio_iniziale, radius);
			
			//Ricalcola il raggio iniziale per velocizzare la ricerca, tiene 1mm dal contatto
			raggio_iniziale = raggio_iniziale -1;
			if(raggio_iniziale<0) raggio_iniziale = 0;
			if(raggio_iniziale<params.raggio_iniziale) raggio_iniziale = params.raggio_iniziale;
		}

		//Abilita, se non lo era, l'allarme su contatto tastatore
		probe3d_attivo |= probe3d_chk_contatto;//Inizio RicercaForoProbe3D

		ClearPosAssiData(&data);

		data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
	
		//Svincola se la Z attuale è più bassa di quella di misura
		if(pos.z<pos_iniZ){
			//Svincola
			data.Z_value = pos.z;
			data.function = Z_funct;
			if(PosAssi(&data)) goto exit_function;
		}
	
		//Posiziona nel punto centrale di ricerca
		data.X_value = pos.x;
		data.Y_value = pos.y;
		data.function = X_funct|Y_funct;
		if(PosAssi(&data)) goto exit_function;
		
		//Discesa nel foro
		data.Z_value = params.z_ricerca;
		data.function = Z_funct;
		if(PosAssi(&data)) goto exit_function;
		
		if(params.angoli_specificati){
			V3 P1 = {0},P2 = {0},P3 = {0};
			//Ricerca contatto 1
			if(RicercaContattoBordoForoProbe3D(params.angolo1,&params,&P1)) goto exit_function;
			//Posiziona nel punto centrale di ricerca
			if(PosAssi(&data)) goto exit_function;
			//Ricerca contatto 2
			if(RicercaContattoBordoForoProbe3D(params.angolo2,&params,&P2)) goto exit_function;
			//Posiziona nel punto centrale di ricerca
			if(PosAssi(&data)) goto exit_function;
			//Ricerca contatto 3
			if(RicercaContattoBordoForoProbe3D(params.angolo3,&params,&P3)) goto exit_function;
			
			if(!Circle3_Create3Point2(&circle,P1.x,P1.y,0,P2.x,P2.y,0,P3.x,P3.y,0)){
				Fault = msg_errore_calcolo_centro;
				goto exit_function;
			}
			center = circle.centro;
			center.z = 0;
		}
		else{
			//Ricerca contatto SX
			if(RicercaContattoBordoForoProbe3D(180,&params,&Px1)) goto exit_function;
			//Posiziona nel punto centrale di ricerca
			if(PosAssi(&data)) goto exit_function;
			//Ricerca contatto in DX
			if(RicercaContattoBordoForoProbe3D(0,&params,&Px2)) goto exit_function;
		
			//Muove sul punto medio trovato al centro
			data.X_value = (Px1.x+Px2.x)/2;
			if(PosAssi(&data)) goto exit_function;
		
			//Ricerca contatto DW
			if(RicercaContattoBordoForoProbe3D(270,&params,&Py1)) goto exit_function;
			//Posiziona nel punto centrale di ricerca
			if(PosAssi(&data)) goto exit_function;
			//Ricerca contatto UP
			if(RicercaContattoBordoForoProbe3D(90,&params,&Py2)) goto exit_function;
	
			//Calcolo del centro---------------------------------------------------------

			center.x = (Px1.x + Px2.x)/2;
			center.y = (Py1.y + Py2.y)/2;
			center.z = 0;
		}
		
		//Calcola la somma dalla seconda misura in poi
		if(n>0 && params.ripetizioni>2 && params.media_misure)
			V3_Sum(&center,&center_medio,&center_medio);
	}
	
	if(params.ripetizioni>2 && params.media_misure)
		V3_Divide(&center_medio,params.ripetizioni-1,&center);
	
//Posizionamento alla posizione di partenza o al centro ----------------------------------------
	if(params.muovi_al_centro){
		data.X_value = center.x;
		data.Y_value = center.y;
	}
	else{
		data.X_value = pos_iniX;
		data.Y_value = pos_iniY;
	}

	data.function = X_funct|Y_funct;
	if(PosAssi(&data)) goto exit_function;

	data.Z_value = pos_iniZ;
	data.function = Z_funct;
	if(PosAssi(&data)) goto exit_function;
	
	if(params.angoli_specificati){
		radius = circle.raggio;
	}
	else{
		//Calcola il raggio medio del foro dato il centro calcolato e i 4 punti misurati Px1, Px2, Py1, Py2
		radius = sqrt(pow(Px1.x-center.x,2)+pow(Px1.y-center.y,2));
		radius += sqrt(pow(Px2.x-center.x,2)+pow(Px2.y-center.y,2));
		radius += sqrt(pow(Py1.x-center.x,2)+pow(Py1.y-center.y,2));
		radius += sqrt(pow(Py2.x-center.x,2)+pow(Py2.y-center.y,2));
		radius/=4;
	}
	
	
	if(out_center) *out_center = center;
	if(out_radius) *out_radius = radius;
	
exit_function:

	if(save_Percent!=Percent && Percent==100)
		Percent = save_Percent;

	if(probe3d_attivo) probe3d_attivo |= probe3d_chk_contatto;//Fine RicercaForoProbe3D
	
	return Fault;
}
