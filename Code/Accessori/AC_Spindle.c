//-------------------------------------------
//-											-
//-				AC_Spindle.c				-
//-											-
//-------------------------------------------

extern char* testo_warmup[];

// imposta  la velocità corrente e accende la fresa
// esegue il warm up
// imposta la richiesta di ritardo x avvio fresa
// imposta il timer per controllo ritardato allarme inverter
// e per eventuale ritardo avvio fresa
// se esiste il cambio utensile, controlla lo stato del cono

segment("pm_sdram") int Spindle_on(void) {

	if(Check_Allarmi(chk_emergenza | 
					 chk_selettore|
					 chk_inverter,
					 chk_spindle)) return Fault;
						 
	if(stato_Spindle) return 0;

	if(cgm == TGM_ATC) {
		CU_SET_CLAMP_OFF;			// togli aria x pistone
		CU_SET_CLEAN_OFF;			// e pulizia cono
		if(!sdc) return(Fault = msg_cono_non_inserito);
	}

	if((cgm == TGM_MULTI) || (cgm == TGM_MULTI_PNEU)) {
		Multiple_Spindle_On(nts);
	}		
	else {			
		Set_Spindle_Speed();
		SPINDLE_ON;					// accende la fresa
	}
	
	stato_Spindle = 1;				// agg. stato fresa
	kb_led |= led_fresa;			// agg. led fresa

	if(Warm_Up()) return Fault;

	if(raf) SPD_flag |= SPD_dly;	// req. ritardo x avvio fresa
	time_Spindle = time_counter + raf*sec;
	return 0;
}


segment("pm_sdram") void Spindle_off(void) {

	if((cgm == TGM_MULTI) || (cgm == TGM_MULTI_PNEU)) {
		Multiple_Spindle_On(0);
	}
	else {	
		SPINDLE_OFF;	// spegne la fresa	
		if(icf!=0){
			icf = 0;
			ANALOGICA_SPINDLE(icf);
		}
		
	}
	
	stato_Spindle = 0;			// agg. stato fresa
	kb_led &= off_led_fresa;	// agg. led fresa
}

segment("pm_sdram") void Set_Spindle_Speed(void) {

	switch(X_gmc){
	case UC_SPINDLE:
	case UC_MSPINDLE:
	case UC_MPNEUSPINDLE:
		// imposta l'indice corrente fresa
		icf = (int) (kfresa * (float)vcf / (float)vmf);
		ANALOGICA_SPINDLE(icf);
		break;
		
	case UC_DIASTD_C:
	case UC_DIASTD_A:
	case UC_DIASTD_B:
	case UC_DIACU:
	case UC_DIALAMA:
		//Diamantatrice controllata come motore dall'analogica
		icf = (int) (kfresa * (float)vcf / (float)vmf);
		ANALOGICA_SPINDLE(icf);
		break;
	
	case UC_SATINATRICE:
		//Satinatrice controllata come motore dall'analogica
		icf = (int) (kfresa * (float)vcf / (float)vmf);
		ANALOGICA_SPINDLE(icf);
		break;
		
	case UC_CUSTOM_TOOL:
		CustomToolOn(X_nct);
		break;
	
	default:
		//Caso di JOG
		icf = (int) (kfresa * (float)vcf / (float)vmf);
		ANALOGICA_SPINDLE(icf);
		break;
	}
}

// -------------------------------------------------------------
// check_fresa_on
// chiamata dalle funzioni di cambio utensile

segment("pm_sdram") int check_fresa_on(void) {

	if(stato_Spindle) return (Fault_s = msg_mandrino_acceso);
	return 0;
}


// --- SPRAY ---------------------------------------------------


segment("pm_sdram") void Spray_on(void) {
	int spray = E_neb;

	//Spengo tutto
	Spray_off();
		
	//Se sono settati solo i flag automatici...
	if((E_neb & (~(FLAG_SPRAY_ARIA_AUTO|FLAG_SPRAY_LIQUIDO_AUTO|FLAG_SPRAY_SEMPRE_ATTIVI))) == 0){
		
		//Attivo il nebulizzatori in funzione del gruppo mandrino corrente!
		switch(X_gmc) {
					
		default:
			//Gestisco il default come SPRAY1 / ex spray unico
		case UC_SPINDLE:
			if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY1_ARIA;
			if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY1_LIQUIDO;
			break;
			
		case UC_MSPINDLE:
		case UC_MPNEUSPINDLE:
			switch(nts){
			case 1:
				if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY1_ARIA;
				if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY1_LIQUIDO;
				break;	
			case 2:
				if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY2_ARIA;
				if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY2_LIQUIDO;
				break;
			case 3:
				if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY3_ARIA;
				if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY3_LIQUIDO;
				break;	
			case 4:
				if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY4_ARIA;
				if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY4_LIQUIDO;
				break;	
			}
			break;
			
		case UC_DIACU:
			if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY2_ARIA;
			if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY2_LIQUIDO;
			break;
			
		case UC_DIALAMA:
			if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY4_ARIA;
			if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY4_LIQUIDO;
			break;
			

		case UC_SATINATRICE:
		case UC_GUILLOCHER:
			if(E_neb & FLAG_SPRAY_ARIA_AUTO) spray|=FLAG_SPRAY3_ARIA;
			if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) spray|=FLAG_SPRAY3_LIQUIDO;
			break;
			
		case UC_CUSTOM_TOOL:
			if(0<=X_nct && X_nct<=NUM_CUSTOM_TOOL && (custom_tool[X_nct].flag & ct_enabled)){
				if(E_neb & FLAG_SPRAY_ARIA_AUTO){
					switch(custom_tool[X_nct].spray_aria_auto){
					default:
					case 1:
						SPRAY1_ARIA_ON;
						break;
					case 2:
						SPRAY2_ARIA_ON;
						break;
					case 3:
						SPRAY3_ARIA_ON;
						break;
					case 4:
						SPRAY4_ARIA_ON;
						break;
					}
				}
				if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO){
					switch(custom_tool[X_nct].spray_liquido_auto){
					default:
					case 1:
						SPRAY1_LIQUIDO_ON;
						break;
					case 2:
						SPRAY2_LIQUIDO_ON;
						break;
					case 3:
						SPRAY3_LIQUIDO_ON;
						break;
					case 4:
						SPRAY4_LIQUIDO_ON;
						break;
					}
				}
			}
			else{
				if(E_neb & FLAG_SPRAY_ARIA_AUTO) SPRAY1_ARIA_ON;
				if(E_neb & FLAG_SPRAY_LIQUIDO_AUTO) SPRAY1_LIQUIDO_ON;
			}
			break;
		}
	}
	
	//Controllo validità reference, se non definito ==> suppone presenza di intercettatori e passa a comandi ARIA/LIQUIDO 1
	if((spray & FLAG_SPRAY2_ARIA) && !DEFINED_SPRAY2_ARIA  ||
		(spray & FLAG_SPRAY3_ARIA) && !DEFINED_SPRAY3_ARIA ||
		(spray & FLAG_SPRAY4_ARIA) && !DEFINED_SPRAY4_ARIA){
			spray |= FLAG_SPRAY1_ARIA;
			spray &= ~(FLAG_SPRAY2_ARIA|FLAG_SPRAY3_ARIA|FLAG_SPRAY4_ARIA);
	}
	if((spray & FLAG_SPRAY2_LIQUIDO) && !DEFINED_SPRAY2_LIQUIDO  ||
		(spray & FLAG_SPRAY3_LIQUIDO) && !DEFINED_SPRAY3_LIQUIDO ||
		(spray & FLAG_SPRAY4_LIQUIDO) && !DEFINED_SPRAY4_LIQUIDO){
			spray|=FLAG_SPRAY1_LIQUIDO;
			spray &= ~(FLAG_SPRAY2_LIQUIDO|FLAG_SPRAY3_LIQUIDO|FLAG_SPRAY4_LIQUIDO);
	}
	
	//Attiva le uscite
	if(spray & FLAG_SPRAY1_ARIA) SPRAY1_ARIA_ON;
	if(spray & FLAG_SPRAY2_ARIA) SPRAY2_ARIA_ON;
	if(spray & FLAG_SPRAY3_ARIA) SPRAY3_ARIA_ON;
	if(spray & FLAG_SPRAY4_ARIA) SPRAY4_ARIA_ON;
	if(spray & FLAG_SPRAY1_LIQUIDO) SPRAY1_LIQUIDO_ON;
	if(spray & FLAG_SPRAY2_LIQUIDO) SPRAY2_LIQUIDO_ON;
	if(spray & FLAG_SPRAY3_LIQUIDO) SPRAY3_LIQUIDO_ON;
	if(spray & FLAG_SPRAY4_LIQUIDO) SPRAY4_LIQUIDO_ON;
	
}


segment("pm_sdram") void Spray_off(void) {
	//Spegne tutto
	SPRAY1_LIQUIDO_OFF;
	SPRAY1_ARIA_OFF;
	SPRAY2_LIQUIDO_OFF;
	SPRAY2_ARIA_OFF;
	SPRAY3_LIQUIDO_OFF;
	SPRAY3_ARIA_OFF;
	SPRAY4_LIQUIDO_OFF;
	SPRAY4_ARIA_OFF;
}


// ------------------------------------------------------------------------
//	Warm_Up 															  -
//  esegue il preriscaldamento del mandrino secondo le indicazioni ELTE   -
//  4 min. al 30% della velocità max									  -
//  2 min. al 75% della velocità max									  -
//  1 min. al 100% della velocità max									  -
//  viene eseguito sempre all'accensione e dopo un sospensione di due ore -
//  su cmd di fresa la sequenza viene interrotta e il warm-up è dato come  -
//  eseguito															  -
// ------------------------------------------------------------------------
#define T4min		4 * 60 * 50000
#define T2min		2 * 60 * 50000
#define T1min		1 * 60 * 50000
#define T2ore		2 * 3600 * 50000
#define Ttot		(4+2+1) * 60

segment("pm_sdram") int Warm_Up(void) {

	int 	i, save_vcf, SEL_attiva;
	char	buffer[17];
	int 	last_time = 0;
	
	if(opt & opt_wmap) return 0;

	if(SPD_flag & SPD_wup) return 0;

	SEL_attiva = 1;

	save_vcf = vcf;

	vcf = vmf * 0.30;
	time_Spindle=time_counter;
	
l001:
	Spindle_on();

	clear_lcd();
	snprintf(buffer,17,"WARM UP %i",vcf);
	copy_string_lcd(1, 1,buffer);

	while(1) {
		if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_inverter | 
						 chk_user|
						 chk_rpm,
						 0)) goto l004;

		if(request == rq_fresa) { request=0; goto l002; }

		i = Ttot - abs(time_Spindle-time_counter) / 50000;
		
		if(last_time != i){
			snprintf(buffer,17,"WARM UP %i       ",vcf);
			copy_string_lcd(1, 1,buffer);
			snprintf(buffer,17,"%3ds %s     ",i,testo_warmup[lng]);
			copy_string_lcd(2,1,buffer);
			last_time = i;
		}

		switch (SEL_attiva) {
			case 1:
				if(abs(time_Spindle-time_counter) > T4min) {
					SEL_attiva++;
					vcf = vmf * 0.75;
					goto l001;
				}
				break;

			case 2:
				if(abs(time_Spindle-time_counter) > (T4min+T2min)) {
					SEL_attiva++;
					vcf = vmf;
					goto l001;
				}
				break;

			case 3:
				if(abs(time_Spindle-time_counter) > (T4min+T2min+T1min)) goto l002;
				break;
		}
	}

l002:
	SPD_flag |= SPD_wup;		// warm up completato

	vcf = save_vcf;				// ripristina vcf
	Set_Spindle_Speed();

	menu_fase =0;				// ripristina vista precedente
	return 0;

l004:
	vcf = save_vcf;				// ripristina vcf

	Gruppo_Mandrino(GM_ARRESTO);
	return Fault;
}



// --------------------------------------------------
// controlla il ritardo di avvio fresa
// chiamata da exec_iso prima dell'esecuzione di un vettore G1

segment("pm_sdram") int Spindle_Check_Delay(void) {

	if(SPD_flag & SPD_dly) {	// req. ritardo x avvio fresa?

		do {
			if(Check_Allarmi(chk_emergenza | 
							 chk_selettore | 
							 chk_inverter | 
							 chk_user,
							 0)) return Fault;
			
		}while (time_counter < time_Spindle);

		SPD_flag &= 0xfe;
	}
	return 0;
}


//--- Set_Pneu_Spindle -------------------------------------------

segment("pm_sdram") int Toggle_Pneu_Spindle(int spindle) {

	if(cgm != TGM_MULTI_PNEU) return 0;

	switch (spindle) {

		case 1:
			if(CHK_MSPINDLE_01_DW) Set_Pneu_Spindle(0);
			else Set_Pneu_Spindle(1);
			break;

		case 2:
			if(CHK_MSPINDLE_02_DW) Set_Pneu_Spindle(0);
			else Set_Pneu_Spindle(2);
			break;

		case 3:
			if(CHK_MSPINDLE_03_DW) Set_Pneu_Spindle(0);
			else Set_Pneu_Spindle(3);
			break;

		case 4:
			if(CHK_MSPINDLE_04_DW) Set_Pneu_Spindle(0);
			else Set_Pneu_Spindle(4);
			break;
	}

	return Fault;
}



segment("pm_sdram") int Set_Pneu_Spindle(int spindle) {

	if(cgm != TGM_MULTI_PNEU) return 0;

	MSPINDLE_01_UP;		// tutti su
	MSPINDLE_02_UP;
	MSPINDLE_03_UP;
	if(MMandrino[3].abm & fmm_abilitazione) MSPINDLE_04_UP;

	switch (spindle) {

		case 1:
			MSPINDLE_01_DW;
			break;

		case 2:
			MSPINDLE_02_DW;
			break;

		case 3:
			MSPINDLE_03_DW;
			break;

		case 4:
			MSPINDLE_04_DW;
			break;
	}

	int time = time_counter + 5*sec;

	do {
		Polling();
		if(request) {
			if(request == rqstop) return 1;
		}

		switch (spindle) {

			case 0:
				if(DEFINED_CHK_MSPINDLE_01_UP && !CHK_MSPINDLE_01_UP) break;
				if(DEFINED_CHK_MSPINDLE_02_UP && !CHK_MSPINDLE_02_UP) break;
				if(DEFINED_CHK_MSPINDLE_03_UP && !CHK_MSPINDLE_03_UP) break;
				if((MMandrino[3].abm & fmm_abilitazione) && DEFINED_CHK_MSPINDLE_04_UP && !CHK_MSPINDLE_04_UP) break;
				return 0;

			case 1:
				if(!CHK_MSPINDLE_01_DW) break;
				if(DEFINED_CHK_MSPINDLE_02_UP && !CHK_MSPINDLE_02_UP) break;
				if(DEFINED_CHK_MSPINDLE_03_UP && !CHK_MSPINDLE_03_UP) break;
				if((MMandrino[3].abm & fmm_abilitazione) && DEFINED_CHK_MSPINDLE_04_UP && !CHK_MSPINDLE_04_UP) break;
				return 0;

			case 2:
				if(!CHK_MSPINDLE_02_DW) break;
				if(DEFINED_CHK_MSPINDLE_01_UP && !CHK_MSPINDLE_01_UP) break;
				if(DEFINED_CHK_MSPINDLE_03_UP && !CHK_MSPINDLE_03_UP) break;
				if((MMandrino[3].abm & fmm_abilitazione) && DEFINED_CHK_MSPINDLE_04_UP && !CHK_MSPINDLE_04_UP) break;
				return 0;

			case 3:
				if(!CHK_MSPINDLE_03_DW) break;
				if(DEFINED_CHK_MSPINDLE_01_UP && !CHK_MSPINDLE_01_UP) break;
				if(DEFINED_CHK_MSPINDLE_02_UP && !CHK_MSPINDLE_02_UP) break;
				if((MMandrino[3].abm & fmm_abilitazione) && DEFINED_CHK_MSPINDLE_04_UP && !CHK_MSPINDLE_04_UP) break;
				return 0;

			case 4:
				if(!CHK_MSPINDLE_04_DW) break;
				if(DEFINED_CHK_MSPINDLE_01_UP && !CHK_MSPINDLE_01_UP) break;
				if(DEFINED_CHK_MSPINDLE_02_UP && !CHK_MSPINDLE_02_UP) break;
				if(DEFINED_CHK_MSPINDLE_03_UP && !CHK_MSPINDLE_03_UP) break;
				return 0;
		}

	} while (time > time_counter);

	Fault = msg_alm_pneu_mandrini;
	return(Fault);
}

/*
segment("pm_sdram") void LamaT1_on(void){
	if(csl == CSL_F29) 
		OUTB_port |= 0x10;
	else if(csl == CSL_F25) 
		OUTB_port &= ~(0x10);

}

segment("pm_sdram") void LamaT1_off(void){
	if(csl == CSL_F29) 
		OUTB_port &= ~(0x10);
	else if(csl == CSL_F25) 
		OUTB_port |= 0x10;

}*/

segment("pm_sdram") void Multiple_Spindle_On(int spindle) {
	
	if((cgm != TGM_MULTI) && (cgm != TGM_MULTI_PNEU))
		return;
	
	//Controllo allarmi se non sto spegnendo
	if(spindle!=0 && Check_Allarmi(skip_polling|
		chk_emergenza | 
		 chk_selettore|
		 chk_inverter,
		 chk_spindle)) return;

	int m = spindle-1;
	if(spindle!=0 && (m<0 || spindle>=NUM_MULTI_MANDRINO || !(MMandrino[m].abm & 0x01))) {
		Fault=msg_err_ab_mandrino;
		return;
	}

	switch (spindle) {

	case 0:
		
		if(csl == CSL_F29)	Diacu_Off(0);
		//Spegne tutti i mandrini, setta rotazione oraria
		MSPINDLE_01_CW_OFF;
		MSPINDLE_01_CCW_OFF;
		MSPINDLE_02_CW_OFF;
		MSPINDLE_02_CCW_OFF;
		MSPINDLE_03_CW_OFF;
		MSPINDLE_03_CCW_OFF;
		MSPINDLE_04_CW_OFF;
		MSPINDLE_04_CCW_OFF;
		
		if(icf){
			icf = 0;
			ANALOGICA_SPINDLE(icf);
		}

		kb_led &= off_led_fresa;	// agg. led fresa
		stato_Spindle = 0;
		return;
		
	case 1:
		if(csl == CSL_F29)
			Diacu_On();
		else{
			if(SPD_reverse != 4 || !DEFINED_MSPINDLE_01_CCW_ON) {
				//Rotazione oraria o unica rotazione
				MSPINDLE_01_CCW_OFF;
				MSPINDLE_01_CW_ON;
			}
			else{
				//Rotazione antioraria
				MSPINDLE_01_CW_OFF;
				MSPINDLE_01_CCW_ON;
			}

	
			icf = kfresa * vcf / vmf;
			ANALOGICA_SPINDLE(icf);
		}

		stato_Spindle = 1;				// agg. stato fresa
		kb_led |= led_fresa;			// agg. led fresa
		break;

	case 2:
		if(SPD_reverse != 4 || !DEFINED_MSPINDLE_02_CCW_ON) {
			//Rotazione oraria o unica rotazione
			MSPINDLE_02_CCW_OFF;
			MSPINDLE_02_CW_ON;
		}
		else{
			MSPINDLE_02_CW_OFF;
			MSPINDLE_02_CCW_ON;
		}
		
		icf = kfresa * vcf / vmf;
		ANALOGICA_SPINDLE(icf);
		stato_Spindle = 1;				// agg. stato fresa
		kb_led |= led_fresa;			// agg. led fresa
		break;

	case 3:
		if(SPD_reverse != 4 || !DEFINED_MSPINDLE_03_CCW_ON) {
			//Rotazione oraria o unica rotazione
			MSPINDLE_03_CCW_OFF;
			MSPINDLE_03_CW_ON;
		}
		else{
			MSPINDLE_03_CW_OFF;
			MSPINDLE_03_CCW_ON;
		}

		icf = kfresa * vcf / vmf;
		ANALOGICA_SPINDLE(icf);
		stato_Spindle = 1;				// agg. stato fresa
		kb_led |= led_fresa;			// agg. led fresa
		break;

	case 4:
		if(SPD_reverse != 4 || !DEFINED_MSPINDLE_04_CCW_ON) {
			//Rotazione oraria o unica rotazione
			MSPINDLE_04_CCW_OFF;
			MSPINDLE_04_CW_ON;
		}
		else{
			MSPINDLE_04_CW_OFF;
			MSPINDLE_04_CCW_ON;
		}

		icf = kfresa * vcf / vmf;
		ANALOGICA_SPINDLE(icf);
		stato_Spindle = 1;				// agg. stato fresa
		kb_led |= led_fresa;			// agg. led fresa
		break;
	}
	
	stato_Spindle = 1;				// agg. stato fresa
	kb_led |= led_fresa;			// agg. led fresa

	if(Warm_Up()) return;

	if(raf) SPD_flag |= SPD_dly;	// req. ritardo x avvio fresa
	time_Spindle = time_counter + raf*sec;
}


// ------------------------------------------------------------


segment("pm_sdram") int Gruppo_Mandrino(int flag) {

	int		vsat;


	switch (flag) {
		case GM_START:

			switch(X_gmc) {
				case UC_SPINDLE:
				case UC_MSPINDLE:
					//Blocca accensione spindle se sensore IR presente e non pneumatico!
					if(!(acs & Tastatore) || !(probe3d_attivo && (probe3d_flag & probe3d_flg_pneumatico)==0)) 
						Spindle_on();
					break;

				case UC_MPNEUSPINDLE:
					Set_Pneu_Spindle(nts);
					if(!Fault) {
						//Blocca accensione spindle se sensore IR presente e non pneumatico!
						if(!(acs & Tastatore) || !(probe3d_attivo && (probe3d_flag & probe3d_flg_pneumatico)==0)) 
							Multiple_Spindle_On(nts);
					}
					break;

				case UC_DIASTD_C:
				case UC_DIACU:
				case UC_DIASTD_A:
				case UC_DIASTD_B:
					Diacu_On();
					break;
				
				case UC_DIALAMA:
					Set_Pneu_Spindle(0);
					Lama_On();
					break;
					
				case UC_SATINATRICE:
					SATINATRICE_DW;
					if(vcf>5000) vcf = 5000.0;
					sat_ivr = (int) (kfresa * (float)vcf / 5000.0);
					sat_ic = 1;
					break;

				case UC_GUILLOCHER:
					SATINATRICE_DW;
					break;
					
				case UC_CUSTOM_TOOL:
					CustomToolOn(X_nct);
					break;
			}

			if(!Fault) Spray_on();
			break;

		case GM_ARRESTO:
		case GM_ARRESTO_ACS:
		
			Spray_off();
			Spindle_off();

			switch(X_gmc) {
				case UC_MSPINDLE:
				case UC_MPNEUSPINDLE:
					Set_Pneu_Spindle(0);
					break;

				case UC_DIASTD_C:
				case UC_DIACU:
				case UC_DIASTD_A:
				case UC_DIASTD_B:
					Diacu_Off(1);
					break;
				
				case UC_DIALAMA:
					Lama_Off();
					break;

				case UC_SATINATRICE:
				case UC_GUILLOCHER:
					Satinatrice_Off();
					break;
					
				case UC_CUSTOM_TOOL:
					CustomToolOff(X_nct,true);
					break;
			}
			
			if(flag==GM_ARRESTO_ACS){
				//Effettua arresto di tutti gli accessori e dispositivi
				
				//Richiama arresto diretto nel caso di Jog in cui X_gmc non  è settato	
				if(cgm == TGM_MULTI_PNEU) {
					Set_Pneu_Spindle(0);
					Multiple_Spindle_On(0);
				}
				if(cgd == GD_DIASTD_C  || cgd == GD_DIACU) Diacu_Off(1);
				if(cgd == GD_DIALAMA || cgd == GD_DIASTD_A || cgd == GD_DIASTD_B) Lama_Arresto();
				if(acs & (Satinatrice|Guillocher)) Satinatrice_Off();
				if(acs & Tastatore){
					if((probe_flag & probe_std) && (probe_flag & probe_pneumatico)) PROBE_UP;
					if(probe_flag & probe_lineare) CageUp(true);
					if(probe3d_flag & probe3d_flg_exist) Probe3D_UpOff();
				}		
				//Comanda comunque un arresto definitivo	
				ArrestoInerziali();
			}
			break;


		case GM_ALLARME:
			Spray_off();
			Spindle_off();
			
			if(cgm == TGM_MULTI_PNEU) {
				Set_Pneu_Spindle(0);
				Multiple_Spindle_On(0);
			}
			
			if(cgd == GD_DIASTD_C || cgd == GD_DIACU || cgd == GD_DIASTD_A || cgd == GD_DIASTD_B) Diacu_Off(1);
			if(cgd == GD_DIALAMA) Diacu_Arresto();

			if(acs & Satinatrice) Satinatrice_Off();
			
			if(acs & Tastatore){
				PROBE_UP;
				CageUp(false);
				if(probe3d_flag & probe3d_flg_exist)
					Probe3D_UpOff();
			}
			
			if(acs & Sensore_Forcella) FORCELLA_UP;	
			
			//Comanda comunque un arresto definitivo	
			ArrestoInerziali();
			break;


		case GM_PAUSA:
			Spray_off();

			switch(X_gmc) {
				case UC_SPINDLE:
				case UC_MSPINDLE:
					Spindle_off();
					break;

				case UC_MPNEUSPINDLE:
					if(!(opt & opt_no_svp)) Set_Pneu_Spindle(0);
					Spindle_off();
					break;

				case UC_DIASTD_C:
				case UC_DIACU:
				case UC_DIASTD_A:
				case UC_DIASTD_B:
					Diacu_Off(0);
					break;
					
					
				case UC_DIALAMA:
					Lama_Arresto();
					break;
					
				case UC_SATINATRICE:
				case UC_GUILLOCHER:
					Satinatrice_Off();
					break;
					
				case UC_CUSTOM_TOOL:
					CustomToolOff(X_nct,false);
					break;
			}
			break;
	}

	return(Fault);
}


// --- eof
