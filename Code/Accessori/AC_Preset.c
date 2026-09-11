//-------------------------------------------
//-											-
//-				AC_Preset.c					-
//-											-
//-------------------------------------------
segment("pm_sdram") int Preset(bool rip, float Zup, float Zlimite,bool aziona_spray) {
// se rip = true ripete il preset per misure < 0.0025
// se Zup # 0 valore di risalita Z dal punto di preset
// se Zlimite # 0 controlla max discesa

	float posZ_precedente = 0.0;
	float posZ_uscita = Vx[Az].Cpos * Vx[Az].Fix;
	int nro_rip = 0;
	int kb_stato_prec = kb_stato;
		
	//Se lo spray è già acceso non lo spegne
	bool spegni_spray = !CHECK_SPRAY1_ARIA_ON;
	
lp01:
	Jog_preset_start();

	if(aziona_spray && opp) SPRAY1_ARIA_ON;

	do {
		if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_drive | 
						 chk_encoder | 
						 chk_user,
						 0)) return Fault;

		if(kb_stato && kb_stato!=kb_stato_prec) {
			Vx[Az].Iflag = 0;
			Fault = msg_err_op_sospesa;
		}
		else if(!kb_stato)
			//Se rilascio pulsante invalido stato precedente
			kb_stato_prec = 0;

		if(Zlimite) {
			float posZ_corrente = Vx[Az].Cpos * Vx[Az].Fix;
			if(posZ_corrente >= Zlimite) {
				Vx[Az].Iflag = 0;
				Fault = msg_err_max_discesa;
			}
		}

	}while (Vx[Az].Iflag & c_move_in);

	if(aziona_spray && spegni_spray) Spray_off();
	
	StopMovimento();

	if(!Fault) {

		if(Vx[Az].Iflag & c_preset_ok)	{	// se il preset	e' stato completato
			dzs = Vx[Az].Cpos * Vx[Az].Fix;
			Send_Fparm(dzs, RxTx_dzs);

			if(rip) {						// se deve essere ripetuto
				if(fabs(dzs - posZ_precedente) > (tpu / 10.0)) {

					posZ_precedente = dzs;

					posZ = dzs - 0.5;		// Z up
					if(Pos_assi(zmove_c)) return(Fault);

					nro_rip++;
					if(nro_rip < 5) goto lp01;
					Fault = msg_err_sensore_preset;
				}
			}
		}
	}

	if(Zup) posZ_uscita = dzs + Zup;

	posZ = posZ_uscita;			// ripristina Z
	return(Pos_assi(zmove_c));
}


// --------------------------------------------------------------
// presetta l'utensile con sensore in posizione pxs, pys, zps
// ritorna 0 se il preset è stato completato correttamente

segment("pm_sdram") int Preset_Utensile(float pxs, float pys) {
	
	int		cnt=0;
	float	pos_preset, pos_precedente=0.0;
	
	if(Check_Allarmi(chk_emergenza | 
					 chk_selettore,
					 chk_spindle)) return Fault;
					 
	Check_Speed();

	if(pxs != 0.0 || pys != 0.0) {
		StopMovimento();
		posZ = 0.0;			// Z in posizione 0
		if(Pos_assi(zmove_c)) return(Fault);

		posX = pxs;			// XY in posizione di preset
		posY = pys;
		if(Pos_assi(xmove_c | ymove_c)) return(Fault);
	}

	// se la pos Z del sensore non e' nulla, abbassa Z in rapido
	if(zsp	!= 0.0)	{
		ctrl_sens = 1;
		posZ = zsp;
		if(Pos_assi(zmove_c)) return(Fault);
	}

	if(!Preset(true, 0.0, mdz,true)) {
		dzs += asp;
		Send_Fparm(dzs, RxTx_dzs);
	}

	posZ = 0.0;			// Z in	posizione 0
	if(Pos_assi(zmove_c)) return(Fault);
	return(Fault_s);
}


// ----------------------------------------------
//Passando la variabile opt_preset la zpi non viene modificata!
segment("pm_sdram") int PresetMonoMandrino(float *opt_preset) {

	DiacuLama_Off();

	posZ = 0.0;				// Z in posizione 0
	if(Pos_assi(zmove_c)) return Fault;

	float Pc = (float)Vx[Aa].Cpos * Vx[Aa].Fix;
	if(fabs(Pc) > 10.0) {
		posY = 0.0;			// Y in posizione 0
		if(Pos_assi(ymove_c)) return Fault;
	}
	
	posA = 0.0;			// A in posizione 0
	if(Pos_assi(amove_c)) return Fault;
	
	posW  = 0.0;	// W in posizione 0
	if(Pos_assi(wmove_c)) return Fault;

	if(Preset_Utensile(xsp,ysp)) return Fault;

	if(opt_preset)
		*opt_preset = dzs;
	else{
		zpi_R = zpi = dzs;
		SalvaParametri(AREA_PARAMETRI_EXT,false);	
		Send_Fparm(zpi, RxTx_zpi);
	}
	return Fault;
}


segment("pm_sdram") int Preset_MMandrino(int nro,float *opt_preset) {

	int i = nro-1;
	// se il mandrino è abilitato
	if(!(MMandrino[i].abm & 0x01)) { Fault=msg_err_ab_mandrino; return Fault; }

	// se il preset è abilitato
	if(!(MMandrino[i].abm & 0x10)) { Fault=msg_err_ab_mandrino; return Fault; }

	DiacuLama_Off();
	
	Set_Pneu_Spindle(0);

	posZ = 0.0;				// Z in posizione 0
	if(Pos_assi(zmove_c)) return Fault;

	float Pc = (float)Vx[Aa].Cpos * Vx[Aa].Fix;
	if(fabs(Pc) > 10.0) {
		posY = 0.0;			// Y in posizione 0
		if(Pos_assi(ymove_c)) return Fault;
	}
	
	posA = 0.0;			// A in posizione 0
	if(Pos_assi(amove_c)) return Fault;
	
	posW  = 0.0;	// WU in posizione 0
	if(Pos_assi(wmove_c)) return Fault;

	if(Set_Pneu_Spindle(i+1)) return Fault;

	if(Preset_Utensile(xsp+MMandrino[i].xpos, ysp+MMandrino[i].ypos)) return Fault;

	if(opt_preset)
		*opt_preset = dzs;
	else{
		MMandrino[i].preset = MMandrino_R[i].preset = dzs;
		Send_MMandrino(i);
		Send_Iparm(Rrd_msp, RxTx_cmd);
		req_agg_flash++;	
	}
	
	return(Set_Pneu_Spindle(0));
}


//---------------------------------------------------
//-													-
//-  		CONTROLLO AUTOMATICO ALTEZZA			-
//-													-
//---------------------------------------------------
segment("pm_sdram") int Controllo_Automatico_H(int code) {

	int	m, k;

	posZ = 0.0;		// Z in posizione 0
	if (Pos_assi(zmove_c)) return(Fault);

	if (code == 12) {m=0; k=2;}
	if (code == 34) {m=2; k=4;}

	for (; m<k; m++) {
		
		if (daa_data[m].flag) { // posizione abilitata?

			// porto gli assi in posizione di controllo
			posX = daa_data[m].xpos;
			posY = daa_data[m].ypos;
			if (Pos_assi(xmove_c | ymove_c)) return(Fault);

			// se la pos Z del sensore non e' nulla, abbassa Z in rapido
			if (probe_zrapido != 0.0) {
				ctrl_sens = 1;
				posZ = probe_zrapido;
				if(Pos_assi(zmove_c)) return(Fault);
			}

			if(Preset(false, 0.0, probe_zlimite,true)) return(Fault);
			
			// aggiungi altezza del sensore di misura
			daa_data[m].hvalue = -(dzs + GetProbePreset());
		}
	}

	return(Fault);
}




segment("pm_sdram") int PresetCalibro(int gestione_pneumatismo,bool save_flash){
	/*
	gestione_pneumatismo==0 ==> lascia pneumatismo abbassato
	gestione_pneumatismo==1 ==> solleva pneumatismo
	gestione_pneumatismo==2 ==> mantieni lo stato precedente
	*/
	
	int m=0;
	float sd = 5;				//Spazio Decelerazione
	float acc = Vx[Az].mx_Acc;	//Accelerazione Z
	float vmax = sqrt(sd*2*acc);//S=V^2/2a ==> V=sqrt(S*2a)
	POS_ASSI_DATA data;
	if(Percent>100) Percent = 100;
	float save_pos_intermedia_cage = pos_intermedia_cage;
	bool attende_calibro_up = false;
		
	if(!((probe_flag & probe_lineare) && (pcal_flag & 0x01))){
		Fault = msg_funz_indisponibile;
		return(Fault);
	}
	
	if(Check_Stato(chk_selettore | chk_pos_home)) return(Fault);
	
	if(Alarms & Alm_velocita){
		Fault_s = msg_check_velocita;
		return(Fault);
	}

	//Posizioni di preset
	//pcal_x
	//pcal_y
	//pcal_a
	//pcal_b
	
	//Z rapido
	//pcal_zr

	//Z limite
	//pcal_zl
	
	//Altezza sensore preset rispetto 0 macchina
	//pcal_h
	
	StopMovimento();
	posZ = 0.0;			// Z in posizione 0
	if(Pos_assi(zmove_c)) return Fault;

	// AB in posizione di preset
	m=0;
	posA = pcal_a;
	posB = pcal_b;
	if(pcal_a && VxAbi(Aa)) m|=amove_c;
	if(pcal_b && VxAbi(Ab)) m|=bmove_c;
	if(m && Pos_assi(m)) return Fault;
	
	// XY in posizione di preset
	posX = pcal_x;			
	posY = pcal_y;
	if(Pos_assi(xmove_c | ymove_c)) return Fault;	
	
	bool calibro_abbassato = CHECK_CAGE_DW;

	//Se il pneumatismo non è già abbassato aspetta un po' di più per assicurarsi che non ci siano rimbalzi!
	if(!CHECK_CAGE_DW){
		CageDw(true);
		if(!DEFINED_CHK_CAGE_DW) Wait_Func(NULL,2000);
	}
	else
		CageDw(true);
	
	
	//17/03/2021 azzero sempre l'encoder calibro quando effettuo il preset! In questo modo lasciando disabilitato l'azzeramento su UP/DW ed effettuando il preset ad ogni
	//accensione della macchina dovrei riuscire a risolvere il problema del soffietto impreciso!
	
	//15/05/2024 se definito il reference per il reset, non effettua l'azzeramento su UP/DW ma ricalibra il contatore
	if(DEFINED_SET_CAGE_RESET_ON)
		LetturaEncoderCalibro(2000);
	else
		ClearEncoderCalibro(0);
	
	// se la pos Z del sensore non e' nulla, abbassa Z in rapido
	if(pcal_zr	!= 0.0)	{
		
		ClearPosAssiData(&data);
		data.function = F_funct;
		data.F_value = vzr;
		data.Z_value = pcal_zr;
		data.function |= Z_funct;
		data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
		data.asm_routine = (char*)&CheckContattoCalibro;
		pos_intermedia_cage = 0.2;
		flag_check_preset = 0;
		if(PosAssi(&data)){
			request = rq_emergenza;
			goto fine_preset_calibro;
		}
		if(flag_check_preset){
			//Ha toccato il materiale!
			Fault = msg_err_sensore_preset;
			request = rq_emergenza;
			goto fine_preset_calibro;
		}
	}

	//Effettua il preset
	ClearPosAssiData(&data);
	data.function = F_funct;
	data.F_value = vzr;
	
	//Dato uno spazio di decelerazione di 5mm valuta la massima velocità del movimento:
	
	if(data.F_value>vmax) data.F_value = vmax;
	
	if(pcal_zl<=Vx[Az].Cpos * Vx[Az].Fix){
		Fault = msg_err_max_discesa;
		request = rq_emergenza;
		goto fine_preset_calibro;
	}
	
	data.Z_value = pcal_zl;
	data.function |= Z_funct;
	data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
	data.asm_routine = (char*)&CheckContattoCalibro;

	pos_intermedia_cage = 0.2;
	
	flag_check_preset = 0;
	if(PosAssi(&data)){
		request = rq_emergenza;
		goto fine_preset_calibro;
	}
	
	if(!flag_check_preset){
		Fault = msg_err_max_discesa;
		request = rq_emergenza;
		goto fine_preset_calibro;
	}
	
	//Preset OK, attende stabilizzazione lettura
	Wait_Func(NULL,500);
	
	//Salva il preset
	cage_Z = Vx[Az].Cpos*Vx[Az].Fix - pos_corrente_mm_cage + pcal_h;
	
	if(save_flash){
		cage_Z_R = cage_Z;
		SalvaParametri(AREA_PARAMETRI_EXT,false);
	}
		
	m=sprintf(usb_buf,"\\%s=%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
			cmd_usb_tot[RxTx_cal],
			cage_axis,
			cage_X,
			cage_Y,
			cage_Z,
			cage_zrapido,
			cage_zlimite,
			cage_pos_allarme,
			cage_delay);
	
	Write_stringa(usb_buf,m);
	
fine_preset_calibro:

	
	if(gestione_pneumatismo==1 || gestione_pneumatismo==2 && calibro_abbassato){
		//solleva il calibro
		CageUp(false);
		attende_calibro_up=true;
	}

	posZ = 0.0;			// Z in	posizione 0
	Pos_assi(zmove_c);
	pos_intermedia_cage = save_pos_intermedia_cage;
	
	int time_start = time_counter;
	
	//Attende eventuale pneumatismo alzato
	if(attende_calibro_up) CageUp(true);
	
	return(Fault);
}



// -------------------------------------------------------------------------
//	Effettua il preset utensile in base alla tipologia di gruppo mandrino presente
//  se tool==0 usa l'utensile corrente, se tool==-1, presetta tutti gli utensili
//	altrimenti l'utensile indicato
segment("pm_sdram") int PresetUtensileStandard(int tool) {
	

	switch(cgm){
	case TGM_MONO:
		PresetMonoMandrino(NULL);
		break;
		
	case TGM_ATC:
		if(tool>0){
			//Cambia l'utensile
			if(tool != ntc) {
				//Deposita se necessario
				if(sdc && CU_deposito_utensile(ntc)) return Fault;
				if(CU_prelievo_utensile(tool)) return Fault;
			}	
		}
		if(tool==0 || tool == ntc){
			if(!sdc) return(Fault=msg_cono_non_inserito);
			//Presetta utensile corrente
			if(CU_preset_utensile(ntc,NULL)) return Fault;
		}
		else if(tool<0)
			//Preset magazzino
			CU_Preset_All();
		break;
		
	case TGM_MULTI:
	case TGM_MULTI_PNEU:
		//Presetta tutti gli utensili
		
		//Alzo Z
		posZ = 0.0;
		if(Pos_assi(zmove_c)) return Fault;

		//Effettuo preset
		int preset_cambiati = 0;
		float soglia = 0.1;
	
		if((tool<=0 || tool==1) && (MMandrino[0].abm & 0x01) && (MMandrino[0].abm & 0x10))
			//Preset T1 abilitato
			Preset_MMandrino(1,NULL);
		if((tool<=0 || tool==2) && (!Fault) && (MMandrino[1].abm & 0x01) && (MMandrino[1].abm & 0x10))
			//Preset T2 abilitato
			Preset_MMandrino(2,NULL);
		if((tool<=0 || tool==3) && (!Fault) && (MMandrino[2].abm & 0x01) && (MMandrino[2].abm & 0x10))
			//Preset T3 abilitato
			Preset_MMandrino(3,NULL);
			
		if(req_agg_flash)
			SalvaParametri(AREA_PARAMETRI_EXT,false);
			
		if(Fault){
			request = rq_emergenza;
			return Fault;
		}
	
		//Alzo Z
		posZ = 0.0;
		if(Pos_assi(zmove_c)) return Fault;
		break;
	}
	
	return Fault;
}




// --- eof
