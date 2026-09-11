
//-------------------------------------------------------------
//	Main functions.c
//-------------------------------------------------------------


segment ("dm_sdram") float	save_Vmax_b;
segment ("dm_sdram") float  save_Vmax_c;
segment ("dm_sdram") float  save_Vmax_v;
segment ("dm_sdram") float  save_Vmax_w;
segment ("dm_sdram") float	save_Acc_c;
segment ("dm_sdram") float	save_Acc_v;
extern char** msg_testi[];


// ------------------------------------------------------------
segment("pm_sdram") void Start_Up(void) {

	int	i;
	
	blocca_flash = false;
	Alarms = Alarms2 = 0;
	ace_runtime = 0;
	maz_runtime = 0;
	
	//Azzera la memoria per evitare che parta il controllo interrupt di accessori non presenti prima che vengano caricati i parametri!
	Npar = (char*)&cksumm - (char*)&xpi +1;	// dati flash.
	memset((char*)&xpi,0,Npar);

	runOpt = 0;
	Motori_init();
	Init_seq_porte();
	Init_FSB();
	Init_serial_input();
	Init_lcd();

	sottoprogrammi = (SOTTOPROGRAMMA*)iso_prg;
	reference = (REFERENCE*)reference_io;

	memset(sottoprogrammi,0,SPAZIOXPGR);
	memset(reference,0,SPAZIOXREF);
	
	InitializeGlobalSubprograms();
	
	erase_blk = flash_prg = flash_write = flash_error =0;
	
	//Disabilita timer per evitare elaborazione interrupt su dati incopleti o errati
	sysreg_bit_clr(sysreg_IMASK,TMZHI);
	
	if(!(flash_error = LeggiParametri())) {
	lettura_parametri_ok:
		OUTB_port = rout2;
		OUT1_port = rout1 | 0x8000;
		Aggiorna_parametri_motori();
		lettura_parametri = 1;
	}
	else {
		//La lettura parametri non ha avuto successo. Ci sono tre possibili scenari:
		//1) Parametri persi ==> probabilmente intera memoria a -1, non c'è modo di recuperarli
		//2) Passaggio da formato vecchio a nuovo senza aggiunta di parametri (checksum legacy corretto)
		//3) Passaggio da formato vecchio a nuovo con aggiunta di parametri (checksum legacy errato)
		//4) Formato nuovo con aggiunta di parametri (checksum errato)
		
		//Come distinguere i diversi casi?
		//Il caso è il 4 <=> ho trovato la tabella corretta
		
		lng = 0;
		Msg_to_User(msg_err_lettura_parm,1,0);
		Azzera_parametri_motori();
		lettura_parametri = 0;
	}
	
	Leggi_Residenti();
	
	ClearFifoIso(false);
	
	//Riavvia il timer
	sysreg_bit_set(sysreg_IMASK,TMZHI);

	
	IdleProgDataValid1 = -1;
	IdleProgDataValid2 = -1;
	probe3d_attivo = 0;
	X_acs = ACS_NULL;
	menu_param = 0;
	jog_device = 0;
	
	file_path[0] = 0;
	
	//Abilitazioni timer produzione
	if(atp<0) atp = 0;
	
	pieces_counter = 0;	//Main
	cycle_pieces_counter = 0; //Main
	
	ProductionTimer_Clear(&pieceTimers); //Main
	ProductionTimer_Clear(&cycleTimers); //Main
	
	lim_jog_flag=0;
	opt_asm = opt;
	csl_asm = csl;
	SPD_flag = 0;
	time_Spindle = 0;
	Percent = 100;
	vmm=1.0;
	ipa = icf = sat_ic = 0;
	aal = fal = flag_acs = 0;
	if(rpl<0) rpl=0;
	if(nio<0 || nio>1) nio = 0;
	nio_asm = nio;
	if(nio) Plc_Connect();
	time_LoadWait = 0;
	if(nmt<0 || nmt>MAX_UTENSILI) nmt = 1;

	
	if(tpu <= 0.0) tpu = 0.1;
	if(sgA != -1.0) sgA=1.0;
	if(sgB != -1.0) sgB=1.0;
	if(sgC != -1.0) sgC=1.0;
	if(sgV != -1.0) sgV=1.0;
	if(sgW != -1.0) sgW=1.0;
	
	dyi = 0.0;

	nro_min_vettori_seq = 900; 
	nro_min_vettori_exe = 1000; 
	
	for (i=0; i<10; i++) Lastre[i] = 0;
	// reset allinamento eseguito
	for (i=0; i<3; i++) Lastra[i].flag &= ~flg_lastra_eseguito;

	if(!(Map_enable == 0xaa)) opt &= ~opt_Map;

	Azzera_Volantino();

	//VERIFICA PARAMETRI CARICATI: assegna valori di default corretti
	//nel caso di errore lettura parametri

	if(probe_tolleranza_ricerca_centro<=0 || probe_tolleranza_ricerca_centro>1) probe_tolleranza_ricerca_centro = 0.01;
	if(cage_pos_allarme<=0 || cage_pos_allarme>1000) cage_pos_allarme = 9;
	if(!nmt) nmt = 7;
	if(ntc <=0) ntc = 1;
	if(neb<0) neb=0;
	ccl = 0;
	flag_debug = 0;
	if(acs & Carica_lastra) ccl = CL_PORTELLO;
	if(acs & Carica_lastra2) ccl = CL_NO_PORTELLO;
	if(acs & Carica_lastra3) ccl = CL_RULLI;
	cage_fifo_in = cage_fifo_out = 0;
	if(timeout_attesa_carico<0) timeout_attesa_carico=0;
	
		//Se la variabile non è mai stata inizializzata
	if(flv & (~flv_mask)) flv = flv_abil_ch1;	//Imposta la pompa come singolo canale e lo abilita!
	
	//Se nessuno dei due canali è abilitato, ne abilita almeno uno!
	if((flv & (flv_abil_ch1|flv_abil_ch2)) == 0) flv |= flv_abil_ch1;
	
	memset(sw_register,0,NUM_SW_REGISTER);
	memset(old_sw_register,0,NUM_SW_REGISTER);
	
	if(nus<20||nus>23) nus=0;
		
	//Controllo per NAN
	CheckNAN(cage_delay,0);
	CheckNAN(tpu,0.1);
	CheckNAN(fvrs,0);
	CheckNAN(probe_massima_ricerca,0);
		
	if(IsNAN(t99_X) || IsNAN(t99_Y)){
		t99_X=0;
		t99_Y=0;
		t99_flag=0;
	}	
		
	if(cage_delay<0) cage_delay = 0;

	//Imposta dimensione del buffer al delay
	calReadDataSize = cage_delay * ((float)msec/CAL_READ_PERIOD);
	if(calReadDataSize>CAL_READ_DATA_SIZE)
		calReadDataSize=0;
		
	
	for(i=0;i<4;i++){
		if(daa_data[i].flag == -1 || IsNAN(daa_data[i].xpos) || IsNAN(daa_data[i].ypos) || IsNAN(daa_data[i].hvalue))
			memset(&daa_data[i],0,sizeof(DAA));
	}
	
	if(custom_tool[NUM_CUSTOM_TOOL-1].offset_x!=custom_tool[NUM_CUSTOM_TOOL-1].offset_x){
		memset(custom_tool,0,sizeof(CUSTOM_TOOL)*NUM_CUSTOM_TOOL);
		for(i=0;i<NUM_CUSTOM_TOOL;i++)
			snprintf(custom_tool[i].nome,17,"TOOL %d",40+i);
	}
	
	if(upa<0 || upa>nmt) upa=7;
	upa_iso = upa;
	
	if(custom_par[NUM_CUSTOM_PAR-1].value!=custom_par[NUM_CUSTOM_PAR-1].value){
		memset(custom_par,0,sizeof(CUSTOM_PARAMETER)*NUM_CUSTOM_PAR);
	}
	stato_Pedale = -1;
	if(probe_massima_ricerca<1) probe_massima_ricerca = 0;
	
	
	order_id[0] = 0;
	vrs = DATA_LOADER;
	
		//Controllo data versione: funzione implementata nella release 20190802
	if(fvrs != DATA_LOADER){
		if(fvrs<20220513){
			//Aggiunto parametro probe_tool. In presenza di offset XY!=0 lo setta di default 0 (usa valore probe_Z)
			if(probe_X==0 && probe_Y==0) probe_tool = 0;
		}
		if(fvrs<20220622){
			if(sABC==1){
				//Con la nuova versione FW viene gestita separatamente la mappatura degli assi di rotazione
				sABC = sABC_A2B+sABC_B2A;
			}
		}
		
		//Abilitazioni timer produzione
		if(fvrs<20231020)
			atp = 0;
			
		if(fvrs<20240508){
			Asx = Asx_R = 0;	// pos asse A asta SX
			Adx = Adx_R = 0;	// pos asse A asta DX
			Bsx = Bsx_R = 0;	// pos asse B asta SX
			Bdx = Bdx_R = 0;	// pos asse B asta DX
			Hsx = Hsx_R = 0;	// spessore materiale asta SX
			Hdx = Hdx_R = 0;	// spessore materiale asta DX
			Apc = Apc_R = 45;	// pos di carico A
			Bpc = Bpc_R = 0;	// pos di carico B
			Ypc = Ypc_R = 0;	// pos di carico Y
			Zpc = Zpc_R = 0;	// pos di carico Z
		}
		
		
		if(fvrs<20241212)
			timeout_attesa_carico=0;
			
						
		if(fvrs<20250604){
			t99_X=0;
			t99_Y=0;
			t99_flag=0;
		}
		
		if(fvrs<20251003)
			probe_massima_ricerca = 0;
			
			
		if(fvrs<20260302)
			memset(&safety_position,0,sizeof(safety_position));
			
		if(fvrs<20241105){
			memset(collision_box,0,NUM_COLLISION_BOX*sizeof(COLLISION_BOX));
			memset(collision_box_R,0,NUM_COLLISION_BOX*sizeof(COLLISION_BOX));
		}
	}
	fvrs_R = fvrs = DATA_LOADER;
}


segment("pm_sdram") int Controllo_Integrita_Utensile(void) {

	if(acu & acu_abilita_cu) {
		if(ciu) {
			if(0<ntc && ntc<=nmt){
				float old_preset = Mag_Utensili[ntc].preset;
				float new_preset=0;
				if(CU_preset_utensile(ntc,&new_preset)) {
					ciu = 0;			// reset controllo integrità utensile
					return Fault;
				}
				if(fabs(new_preset - old_preset) > 0.100) {
					Mag_Utensili[ntc].integro = 1;
					if(!(acs & Carica_lastra)) Lastre[ciu] = 1;		// lastra da non lavorare più
					Send_Mag(ntc);
					Send_Lastre();
				}
			}
			ciu = 0;				// reset controllo integrità utensile
		}
	}
	return 0;
}


// -------------------------------------------------------------------------
//	Effettua il controllo integrita utensile in base alla tipologia di gruppo mandrino presente
//	se tool==0 usa l'utensile corrente, se tool==-1, controlla tutti gli utensili
//	altrimenti l'utensile indicato
segment("pm_sdram") int ControlloIntegritaUtensile(int tool,float tolleranza_integrita,bool setta_integrita) {
	float new_preset=0;
	
	switch(cgm){
	case TGM_MONO:{
		float old_preset = zpi;
		if(PresetMonoMandrino(&new_preset))
			return Fault;
			
		if(fabs(new_preset - old_preset) > tolleranza_integrita) {
			((msg_testi[msg_verifica_utensili-1])[lng])[16] = '\0';
			strcat(((msg_testi[msg_verifica_utensili-1])[lng]),"T1 ");
			Fault = msg_verifica_utensili;
			Send_Iparm(-1, RxTx_bch);
		}
		break;}
		
	case TGM_ATC:
	
		if(tool>0){
			//Cambia l'utensile
			if(tool != ntc || sdc==0) {
				//Deposita se necessario
				if(sdc && CU_deposito_utensile(ntc)) return Fault;
				if(CU_prelievo_utensile(tool)) return Fault;
			}	
		}
		//Se preset della torretta corrente o preset della torretta selezionata o preset del magazzino
		if(tool<=0 || tool == ntc){
			if(!sdc) return(Fault=msg_cono_non_inserito);
			//Presetta utensile corrente
			float old_preset = Mag_Utensili[ntc].preset;
			if(CU_preset_utensile(ntc,&new_preset)){
				return Fault;
			}
			if(fabs(new_preset - old_preset) > tolleranza_integrita) {
				if(setta_integrita){
					Mag_Utensili[ntc].integro = 1;
					Send_Mag(ntc);
				}
				sprintf((msg_testi[msg_check_tool-1])[lng],"T%.2d", ntc);
				((msg_testi[msg_check_tool-1])[lng])[3]=' ';
				Fault = msg_check_tool;
				Send_Iparm(-1, RxTx_bch);
				return Fault;
			}
		}
		//Se preset del magazzino
		if(tool<0){
			//Presetta il magazzino	
			int save_torre = -1;
			int torretta;
			if(sdc)
				// se vi e' presenza cono: il preset della torretta corrente lo ha già effettuato
				// salva il nro	della torretta corrente
				save_torre = ntc;						
			
			//Presetta le altre torrette
			for (torretta=1; torretta<=nmt; torretta++) {
				if(!Mag_Utensili[torretta].stato) continue;			// se la torretta e' vuota
				if(torretta	== save_torre) continue;				// se e' gia' stata presettata
				if(sdc) if(CU_deposito_utensile(ntc)) return Fault;	// e deposita
				if(CU_prelievo_utensile(torretta)) return Fault;	// preleva
				//Presetta utensile
				float old_preset = Mag_Utensili[ntc].preset;
				if(CU_preset_utensile(ntc,&new_preset)){
					return Fault;
				}
				if(fabs(new_preset - old_preset) > tolleranza_integrita) {
					Mag_Utensili[ntc].integro = 1;
					Send_Mag(ntc);
					sprintf((msg_testi[msg_check_tool-1])[lng],"T%.2d", ntc);
					((msg_testi[msg_check_tool-1])[lng])[3]=' ';
					Fault = msg_check_tool;
					Send_Iparm(-1, RxTx_bch);
					return Fault;
				}
			}
		}

		break;
		
	case TGM_MULTI:
	case TGM_MULTI_PNEU:{
		
		//Alzo Z
		posZ = 0.0;
		if(Pos_assi(zmove_c)) return Fault;


		//Effettuo preset
		int preset_cambiati = 0;

		if((tool<=0 || tool == 1) && (MMandrino[0].abm & 0x01) && (MMandrino[0].abm & 0x10)){
			//Preset T1 abilitato
			float old_preset = MMandrino[0].preset;
			if(Preset_MMandrino(1,&new_preset)) return Fault;
			if(fabs(old_preset-new_preset)>tolleranza_integrita) preset_cambiati|=0x01;
		}

		if((tool<=0 || tool == 2) && (!Fault) && (MMandrino[1].abm & 0x01) && (MMandrino[1].abm & 0x10)){
			//Preset T2 abilitato
			float old_preset = MMandrino[1].preset;
			if(Preset_MMandrino(2,&new_preset)) return Fault;
			if(fabs(old_preset-new_preset)>tolleranza_integrita) preset_cambiati|=0x02;
		}

		if((tool<=0 || tool == 3) && (!Fault) && (MMandrino[2].abm & 0x01) && (MMandrino[2].abm & 0x10)){
			//Preset T3 abilitato
			float old_preset = MMandrino[2].preset;
			if(Preset_MMandrino(3,&new_preset)) return Fault;
			if(fabs(old_preset-new_preset)>tolleranza_integrita) preset_cambiati|=0x04;
		}

		if(Fault){
			request = rq_emergenza;
			return Fault;
		}
	
		//Alzo Z
		posZ = 0.0;
		if(Pos_assi(zmove_c)) return Fault;
		
		//Se il preset è cambiato termino l'esecuzione!
		if(preset_cambiati){
			//Crea il messaggio di avviso
			((msg_testi[msg_verifica_utensili-1])[lng])[16] = '\0';
			if(preset_cambiati & 0x01) strcat(((msg_testi[msg_verifica_utensili-1])[lng]),"T1 ");
			if(preset_cambiati & 0x02) strcat(((msg_testi[msg_verifica_utensili-1])[lng]),"T2 ");
			if(preset_cambiati & 0x04) strcat(((msg_testi[msg_verifica_utensili-1])[lng]),"T3 ");
		
			Fault = msg_verifica_utensili;	
			return Fault;
		}
		break;}
	}
	
	return Fault;
}

// -------------------------------------------------------------------------


segment("pm_sdram") void Start_Engraving_Time(void) {

	time1= time_counter;
	ore_time = minuti_time = secondi_time = micro_time = 0;
}


// -------------------------------------------------------------------------


segment("pm_sdram") void Engraving_Time(void) {

	time2 = time_counter;
	if(status & stato_pausa) {
		time1=time2;
		return;
	}
	micro_time += abs(time2-time1);
	time1=time2;

	if(micro_time >= sec) {
		micro_time-=sec;
		secondi_time++;
		if(secondi_time == 60) {
			secondi_time = 0;
			minuti_time++;
			if(minuti_time == 60) {
				minuti_time = 0;
				ore_time++;
			}
		}
	}
}


// -------------------------------------------------------------------------


segment("pm_sdram") void Machine_Time(void) {

	TTM += (secondi_time + minuti_time * 60 + ore_time *3600);
	TTM_R = TTM;
	req_agg_flash++;
}

//--------------------------------------------------------------------------

segment("pm_sdram") void Delay_Msec(int millisec) {

	int time = time_counter;

	do {
		Polling();
	} while (abs(time_counter-time) < (millisec*msec));
}

// -------------------------------------------------------------------------
segment ("dm_sdram") int	save_flag;
//segment ("dm_sdram") int	save_OUT1;
//segment ("dm_sdram") int	save_OUTB;
segment ("dm_sdram") int	save_Sp;
segment ("dm_sdram") int	save_DIA;
segment ("dm_sdram") unsigned char *save_vect_addr;
segment ("dm_sdram") float	save_Ve;
segment ("dm_sdram") int save_flag_arresto_sequenza;
segment ("dm_sdram") float	save_angolo_iniziale_diasincro;
segment ("dm_sdram") int	save_num_colpi_diasincro;
segment ("dm_sdram") int	save_speed_diasincro;

segment("pm_sdram") int Stato_di_Pausa(int mode) {

	switch (mode) {
		case 0:
			//OUT1_port |= save_OUT1;			// ripristina nebulizzatori
			//OUTB_port |= save_OUTB;
			
			flag_arresto_sequenza = save_flag_arresto_sequenza;
			
			vect_addr=save_vect_addr;
			Ve = save_Ve;
			Sp = save_Sp;
			IntFA= (char*)&Run_int;
			flag_run_int = save_flag;		// in esecuzione
			break;

		case 1:

			
			//save_OUT1 = OUT1_port & 0x82;	// salva lo stato dei nebulizzatori
			//save_OUTB = OUTB_port & 0x10;
			
			save_Ve = Ve;
			Ve = 0.0;						// velocità nulla

			if(flag_run_int) {
				do {						//attesa fine sequenza in corso.
					if(Check_Allarmi(chk_emergenza|
									 chk_selettore|
									 chk_drive|
									 chk_encoder|
									 chk_user,
									 0)) return Fault;
		
					if(!flag_run_int) break;
				} while(Va>0.1);
			}
			
			StopMovimento();

			Vx2[Az].Ppos = Vx[Az].Cpos;		// salva pos corrente dell'asse Z

			save_vect_addr = vect_addr;		// salva puntatori
			save_Sp = Sp;
			save_flag = flag_run_int;
			save_flag_arresto_sequenza = flag_arresto_sequenza;
			flag_arresto_sequenza = 0;
			break;
	}

	return 0;
}


// -------------------------------------------------------------------------


segment("pm_sdram") int Ripristino_da_Emergenza(void) {

	int	i, j, m;
	float *addr;


//	if(!(opt & opt_rpe)) return 0;		// se abilitato

	while(1) {
		Polling();

		if(Check_Allarmi(chk_emergenza,0)) {		// se emergenza attiva,

			if(request == rqhome) return 1;

			if(abs(time_counter - time_alarm) > sec) {
				time_alarm = time_counter;
				kb_led ^= led_home;
				LED_START_TOGGLE;
			}
		}
		else {

			Delay_Msec(1000);

			ace = 0;				// reset controllo encoder

			m=0;
			addr = (float*)&posX;

			for (i=0;i<HMA; i++) {
				if(Vx[i].Pa) {		// verifica presenza asse

					if(BitTest(Vx[i].Pe,pe_presenza_enc)) {	// verifica presenza encoder

						// salva la posizione corrente dell'asse
						*addr = Vx[i].Cpos * Vx[i].Fix;

						// fissa la posizione corrente dell'asse = a quella dell'encoder
						Vx[i].Cpos = (float)Vx[i].Epos * Vx[i].Fie * Vx[i].Fxi;

						m |= 0x01 << i;
						addr++;
					}
				}
			}

			if(Pos_assi(m))
				return(Fault);

			CheckEncoderOn(XYZABCVW_funct);

			return 0;

		}
	}
}


//--------------------------------------
// ritorna 1 su stop da operatore

segment("pm_sdram") int Delay(int dly) {

	int time=time_counter;

	while (abs(time-time_counter) < dly * msec) {
		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return 1;
	}
	return 0;
}



//-------------------------------ASSE V come MANDRINO

segment("pm_sdram") void V_Avvio(float velocita_rpm,float tempo_avvio_sec) {
	
		
	if(DEFINED_DIA_MOTORE){
		icf = (int) (kfresa * ((float)velocita_rpm)/MAX_VEL_DIALAMA);
		ANALOGICA_SPINDLE(icf);
		Delay(400);
		DIA_MOTORE_ON;
		//Se già accesa, esce
		if(stato_V_spindle) return;
		//Altrimenti aspetta
		stato_V_spindle = 1;
		Wait_Func(NULL,tempo_avvio_sec*1000);
		return;
	}
	
	Fault = msg_non_implementato;
}

// -------------------------------------------------------------------------

segment("pm_sdram") void TerminaTrasmissioneFile(void){
	int i=sprintf(usb_buf,"\\ttf=1\r\n");
	Write_stringa(usb_buf,i);
}

// -------------------------------------------------------------------------


segment("pm_sdram") void ImpostaEncoderCalibro(double value){
	if(!(acs & Tastatore)) return;
	if(!(probe_flag & probe_lineare)) return;
	
	if(value!=0){
		pos_corrente_cage=value/conversione_in_mm_cage;
		pos_corrente_mm_cage = value;
	}
	else{
		pos_corrente_cage= 0;		// azzera pos encoder
		pos_corrente_mm_cage = 0;
	}
}


//Imposta il valore del contatore encoder calibro lineare
segment("pm_sdram") void SetEncoderCalibro(double value){
	if(!(acs & Tastatore)) return;
	if(!(probe_flag & probe_lineare)) return;

	int cage_axis = Ac;
	float cage_res_mm = 0.004;
	
	if(value!=0){
		pos_corrente_mm_cage = value;
		Vx[cage_axis].Epos = pos_corrente_mm_cage/cage_res_mm;
	}
	else{
		Vx[cage_axis].Epos = 0;		// azzera pos encoder
		pos_corrente_mm_cage = 0;
	}
}

//Setta a 0 i valore del contatore encoder calibro lineare
segment("pm_sdram") void ClearEncoderCalibro(int attesa_ms){
	if(!(acs & Tastatore)) return;
	if(!(probe_flag & probe_lineare)) return;
	
	if(attesa_ms) Wait_Func(NULL,attesa_ms);
	SetEncoderCalibro(0);
}

//Resetta il contatore encoder del calibro: imposta a zero o legge da centralina in base alla configurazione corrente
segment("pm_sdram") void AzzeraEncoderCalibro(int attesa_ms){
	if(!(acs & Tastatore)) return;
	if(!(probe_flag & probe_lineare)) return;
	
	if(DEFINED_SET_CAGE_RESET_ON){
		LetturaEncoderCalibro(attesa_ms);
		return;	
	}

	ClearEncoderCalibro(attesa_ms);
}


//Legge  il valore encoder calibro da registro assolouto della centralina
segment("pm_sdram") void LetturaEncoderCalibro(int attesa_ms){
	if(!(acs & Tastatore)) return;
	if(!(probe_flag & probe_lineare)) return;
	
	ClearEncoderCalibro(0);
	
	SET_CAGE_RESET_ON;
	Delay_Msec(100);
	SET_CAGE_RESET_OFF;
	
	//Attende aggiornamento del dato
	if(attesa_ms) Delay_Msec(attesa_ms);
}

/*Verifica le condizioni per poter effettuare un Go-Home:
	-Emergenza non attiva
	-No allarmi azionamenti
	-No selettore
*/
segment("pm_sdram") bool TestGoHomeConditions(int wait_time_ms){
	int failure_condition = 0;
	
	failure_condition |= (Alarms & Alm_emergenza);
	failure_condition |= (Alarms & Alm_selettore); 
	if(!(cka & cka_azionamenti)) failure_condition |= (Alarms & Alm_drive); 
	
	//Se non ci sono condizioni di allarme verifica quanto tempo è passato dall'ultimo allarme ed attende almeno il tempo specificato
	if(!failure_condition){
		wait_time_ms = wait_time_ms*msec;
		while(fabs(time_counter-time_emergenza)<wait_time_ms || !(cka & cka_azionamenti) && fabs(time_counter-time_azionamenti)<wait_time_ms){
			Polling();	
			//Verifica ancora le condizioni di allarme altrimenti se si verificano durante l'attesa va in loop!!
			failure_condition |= (Alarms & Alm_emergenza);
			failure_condition |= (Alarms & Alm_selettore); 
			if(!(cka & cka_azionamenti)) failure_condition |= (Alarms & Alm_drive);
			if(failure_condition) break;
		}
	}
	
	failure_condition |= (Alarms & Alm_emergenza);
	failure_condition |= (Alarms & Alm_selettore); 
	if(!(cka & cka_azionamenti)) failure_condition |= (Alarms & Alm_drive); 
	
	return failure_condition==0;
}

segment("pm_sdram") void ClearPosAssiData(POS_ASSI_DATA *data){
	memset(data, 0x00, sizeof(POS_ASSI_DATA));
}


//Attende una condizione di uscita (exit_condition ritorna 1) o fino al timeout. Ritorna
//1 se uscito per exit_condition, 0 per timeout
segment("pm_sdram") int Wait_Func(int(*exit_condition)(),int timeout_millisec) {

	int		time;
	int 	exit_cond = 0;
	
	time = time_counter;
	
	int save_Fault = Fault;
	Fault = 0;
	
	do {
		if(Check_Allarmi(chk_emergenza |
						 chk_drive |
						 chk_user |
						 chk_pressione,
						 0)) {
			
			request = rq_emergenza;
			break;
		}
		
		if(exit_condition)
			exit_cond = exit_condition();
	
	} while (abs(time_counter-time) < (timeout_millisec*msec) && exit_cond==0);
	
	if(save_Fault!=0) Fault = save_Fault;
	
	return exit_cond;
}



segment("pm_sdram") void ResetContatoreSicurezza(void){
	
	//Accesso alla CPLD
	sysreg_bit_clr(sysreg_ASTAT,ASTAT_FLG0);
	
	//Reset contatore sicurezza generatore impulsi
	set_reg(RES_AB,0);
	
	sysreg_bit_set(sysreg_ASTAT,ASTAT_FLG0);
}



segment("pm_sdram") void StopMovimento(){
	IntFA = (char*)&exit_int;
	IntFA2 = 0;
	arresta_movimento = 0;
}


segment("pm_sdram") void WriteHostMessage(char *message,...){
	va_list argptr;
    va_start(argptr, message);
    int i=vsnprintf(usb_buf,SIZEOF_USB_BUF-1,message,argptr);
    va_end(argptr);
	Write_stringa(usb_buf,i);
}



segment("pm_sdram") void ProductionTimer_Clear(ProductionTimers *data){
	data->timer_RUN = 0;
	data->timer_PAUSE = 0;
	data->timer_CU = 0;
	data->timer_LOAD = 0;
	data->timer_PRESET = 0;
	data->timer_PROBING = 0;
	
	time_status = time_counter;
}

segment("pm_sdram") void UpdateStatusTimers(void){
	int delta_time_ms = (time_counter-time_status)/50;
	
	//Aggiorna contatori produzione
	switch(stato_cn){
	case STATO_NDEF:
		break;
	case STATO_RUN:
		pieceTimers.timer_RUN += delta_time_ms;
		cycleTimers.timer_RUN += delta_time_ms;
		break;
	case STATO_PAUSA:
		pieceTimers.timer_PAUSE += delta_time_ms;
		cycleTimers.timer_PAUSE += delta_time_ms;
		break;
	}
	
	time_status = time_counter;
}

//Invia il riepilogo del pezzo completato
segment("pm_sdram") void OnPieceCompleted(void){
	
	//Incrementa contapezzi del ciclo corrente
	cycle_pieces_counter++;
	
	//Incrementa contepezzi globale
	pieces_counter++;
	
	//Aggiorna timer di stato
	UpdateStatusTimers();
	
	//Invia dettagli tempi per il pezzo prodotto
	int i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%s,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
		cmd_usb_tot[RxTx_tms],
		order_id,
		pieces_counter,
		0.,//ex timer_NULL/1000.,
		0.,//ex timer_GOHOME/1000.,
		0.,//ex timer_INACTIVE/1000.,
		0.,//ex timer_EMERGENCY/1000.,
		0.,//ex timer_JOG/1000.,
		pieceTimers.timer_RUN/1000.,
		pieceTimers.timer_PAUSE/1000.,
		0.,//ex timer_PAUSE_LOAD_ISO/1000.,
		pieceTimers.timer_CU/1000.,
		pieceTimers.timer_LOAD/1000.,
		pieceTimers.timer_PRESET/1000.,
		pieceTimers.timer_PROBING/1000.);
	Write_stringa(usb_buf,i);
	
	//Azzera contatore pezzo
	ProductionTimer_Clear(&pieceTimers); //OnPieceCompleted
}

//Invia il riepilogo del ciclo completato: tempi totali e pezzi prodotti
segment("pm_sdram") void OnCycleCompleted(bool check_counter){
	
	//Aggiorna timer di stato
	UpdateStatusTimers();
	
	if(check_counter==false || cycle_pieces_counter>0){
		//Invia dettagli tempi per il ciclo appena concluso
		int i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%s,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
			cmd_usb_tot[RxTx_tpc],
			order_id,
			cycle_pieces_counter,
			cycleTimers.timer_RUN/1000.,
			cycleTimers.timer_PAUSE/1000.,
			cycleTimers.timer_CU/1000.,
			cycleTimers.timer_LOAD/1000.,
			cycleTimers.timer_PRESET/1000.,
			cycleTimers.timer_PROBING/1000.);
		Write_stringa(usb_buf,i);
	}
	
	//Azzera contatore pezzo
	ProductionTimer_Clear(&cycleTimers); //OnCycleCompleted
	ProductionTimer_Clear(&pieceTimers); //OnCycleCompleted
	
	cycle_pieces_counter = 0;
}


segment("pm_sdram") void SetStato(StatoCN nuovo_stato){
	
	UpdateStatusTimers();	//SetStato
	
	//Cancellazione automatica ISO
	if((opt & opt_autoclear_iso) && nuovo_stato!=stato_cn){
		bool clear_iso = false;
		
		//Consenste solo il passaggio RUN<->PAUSA
		switch(stato_cn){
		case STATO_RUN:
			if(nuovo_stato!=STATO_PAUSA) clear_iso=true;
			break;
		case STATO_PAUSA:
			if(nuovo_stato!=STATO_RUN) clear_iso=true;
			break;
		}
		if(clear_iso){
			// req arresto tx file
			Send_Iparm(cmd_stop_tx_file, RxTx_cmd);	
			ClearFifoIso(true);
		}
	}
	
	switch(stato_cn){
	case STATO_NDEF:
	case STATO_NULLO:
	case STATO_GOHOME:
	case STATO_INATTIVO:
	case STATO_EMERGENZA:
	case STATO_JOG:	
	case STATO_RUN:
	case STATO_PAUSA:
	case STATO_PAUSA_LOAD_ISO:
		break;	
	}
	
	//Aggiorna lo stato
	switch(nuovo_stato){
	case STATO_NDEF:
		break;
	case STATO_NULLO:
		SET_STATO_NULLO_CN;
		break;
	case STATO_GOHOME:
		SET_STATO_GOHOME_CN;
		break;
	case STATO_INATTIVO:{
		//Controlla la posizione degli asse, se tutti a 0
		//imposta stato di home, altrimenti imposta stato inattivo
		int i;
		bool home=true;
		for(i=0;i<HMA;i++){
			if(VxAbi(i) && Vx[i].Cpos!=0){
				home=false;
				break;
			}
		}
		if(home && DEFINED_SET_STATO_HOME_CN)
			{SET_STATO_HOME_CN;}
		else
			{SET_STATO_INATTIVO_CN;}
		break;}
	case STATO_EMERGENZA:
		SET_STATO_EMERGENZA_CN;
		break;
	case STATO_JOG:
		SET_STATO_JOG_CN;
		break;
	case STATO_RUN:
		SET_STATO_RUN_CN;
		break;
	case STATO_PAUSA:
		SET_STATO_PAUSA_CN;
		break;
	case STATO_PAUSA_LOAD_ISO:
		SET_STATO_PAUSA_CN;
		break;
	}
	

	stato_cn = nuovo_stato;
}


//Richiamato solamente a inizio RUN
segment("pm_sdram") void StartRun(void){
	//Avvia sottoprogramma di start run se definito
	//Subprogram_Start(M_START_RUN,&StartRunProgData,Seq_M200,skip_fault,0,0,true);
	
	ProductionTimer_Clear(&pieceTimers);	//StartRun
	ProductionTimer_Clear(&cycleTimers);	//StartRun
}

segment("pm_sdram") void FineRun(void){
	//Azzera flag controllo allarmi da ISO
	flag_alm_iso = 0;
	upa_iso = upa;
	//Avvia sottoprogramma di fine run se definito
	//Subprogram_Start(M_FINE_RUN,&FineRunProgData,Seq_M200,skip_fault,0,0,true);
	
	if(opt & opt_abil_timer_produzione){
		//Gestisce invio dati parziali di produzione dovuti a interruzione ciclo
		//NB: non invia se nessun pezzo è stato prodotto!
		OnCycleCompleted(true); //FineRun
	}
}


segment("pm_sdram") void SetCurrentOrigin(int axes_to_update){
	V9 pos={0};
	V9_GetPosAssi(&pos,axes_to_update);
				
	if(status & stato_test){
		pos.x -= JogGetOffsetX();
		pos.y -= JogGetOffsetY();
	}

	if(axes_to_update & X_funct)
		xpi = xpi_R = pos.x;

	if(axes_to_update & Y_funct)
		ypi = ypi_R = pos.y;
		
	if(axes_to_update & Z_funct)
		zpi = zpi_R = pos.z;
		
	if(axes_to_update & A_funct)
		api = api_R = pos.a;

	if(axes_to_update & B_funct)
		bpi = bpi_R = pos.b;
	
	if(axes_to_update & C_funct)
		cpi = cpi_R = pos.c;

	Send_Pos_Iniziali();
	
	if(opt & opt_ssp) {	// salva sempre pos iniziali
		SalvaParametri(AREA_PARAMETRI_EXT,false);
		Send_Iparm(Rrd_pi, RxTx_cmd);
	}
	Fault_s = msg_pos_iniz_agg;
}

segment("pm_sdram") bool GetIsoLine(char *dst_buffer,int dst_size,char *iso_line_ptr){
	if(iso_line_ptr==NULL) return false;
	int i=0;
	while(i<dst_size-1 && *iso_line_ptr!='\r' && *iso_line_ptr!=0){
		dst_buffer[i++]=*iso_line_ptr;
		iso_line_ptr++;
		if(iso_line_ptr>isof_end)
			iso_line_ptr = iso_fifo;
	}
	dst_buffer[i]=0;
	return true;
}

segment("pm_sdram") void Init_USB(void) {
	
	//Non esiste un modo per resettare il chip FTDI:
	//ho verificato che quando la comunicazione si interrompe è dovuto
	//al chip che si blocca in lettura da HOST (FLG3 == 0)
	//La CPU riceve tutti i comandi che Skipper invia, ma le risposte non vengono
	//mai inviate al chip USB poichè mostra uno stato non pronto
	
	//Il segnale di reset è colleato all'alimentazione da cavo USB, quindi si
	//ripristina solo scollegando il cavo!
	
	sysreg_bit_clr(sysreg_MODE2,TIMEN0);	// disabilita il timer

		cmd_fifo_pnt = 0;	
		cmd_base_add = cmd_fifo;
		cmd_curr_add = cmd_fifo;
		cmd_base_add = cmd_fifo;
		cnt_stringa_cmd = 0;
		cnt_char_cmd = 0;
		cnt_char_str = 0;
		blocco_ricevuto = 0;
		flag_extr = 0;
		Df_min_cr = L_CMD_B - 4000;

		Rd_base_add = Rd_fifo;
	    Rd_curr_add = Rd_fifo;
		Rd_fifo_pnt = Rd_fifo;

		cnt_char_Rd = 0;

	
	sysreg_bit_set(sysreg_MODE2,TIMEN0);	// disabilita il timer
}

//eof
