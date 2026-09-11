// ---------------------------------------------
//			menu preset
//

void Volantino_Preset(int dlf);

segment("pm_sdram") void PRESET_menu(void) {
	
	char	buffer[20];
	
	//Calcolo torrette disponibili
	int num_torrette = 4;
	//Se non è abilitato il T2 ==> 1 torretta
	if((MMandrino[1].abm & fmm_abilitazione)==0) num_torrette=1;
	//Se non è abilitato il T3 ==> 2 torrette
	else if((MMandrino[2].abm & fmm_abilitazione)==0) num_torrette=2;
	//Se non è abilitato il T4 ==> 3 torrette
	else if((MMandrino[3].abm & fmm_abilitazione)==0) num_torrette=3;
	
	if(cgm != TGM_MULTI && cgm != TGM_MULTI_PNEU) return;

	if (!menu_fase || flag_Agg_CU) {
			
		menu_last_row = 0;
		if(!menu_fase) menu_sel_row=0;
		
		if(nts<1) nts = num_torrette;
		if (nts > num_torrette) nts = 1;

		if(cgm == TGM_MULTI_PNEU) {
			m08_mm_03[lng][1]='0'+nts;
			menu[menu_last_row].testo=m08_mm_03[lng]; 	// PNEUMATICA MANDRINI
			menu[menu_last_row].cmd=0;
			menu_last_row++;
		}
				
		m08_mm_04[lng][1]='0'+nts;
		menu[menu_last_row].testo=m08_mm_04[lng]; 	// MANDRINI ON/OFF
		menu[menu_last_row].cmd=1;
		menu_last_row++;
		
		m08_mm_01[lng][1]='0'+nts;
		menu[menu_last_row].testo=m08_mm_01[lng]; 	// PRESET MANDRINI
		menu[menu_last_row].cmd=2;
		menu_last_row++;
		
		menu[menu_last_row].testo=m08_mm_02[lng]; 	// PRESET TUTTI I MANDRINI
		menu[menu_last_row].cmd=3;
		menu_last_row++;
	
		menu_fase=1;
		flag_Agg_CU = 0;
		clear_lcd();
		copy_string_lcd(1,1,menu[menu_sel_row].testo);
		Azzera_Volantino();
	}

	Volantino_Preset(2500);

	Step_from_Host();

	if (tacca) {
		tacca = 0;
		if (flag_move & 0x02) nts--;
		else nts++;
		if (nts < 1) nts = num_torrette;
		if (nts > num_torrette) nts = 1;
		
		Send_Iparm(nts, RxTx_nts);	
		flag_Agg_CU=1;
	}

	if (!data_entry) return;
		
	switch(data_entry) {

	case UP_key:
		data_entry = 0;
		menu_sel_row++;
		if (menu_sel_row==menu_last_row) menu_sel_row=0;
		clear_lcd();
		copy_string_lcd(1,1,menu[menu_sel_row].testo);
		break;


	case ENTER_key:
		data_entry = 0;

		switch (menu[menu_sel_row].cmd) {

		case 0:
			if(!Check_Stato(chk_selettore | chk_pressione))
				testrq = rq_set_pneu_spindle;
			break;
		
		case 1:
			if(!Check_Stato(chk_selettore))
				testrq = rq_fresa;
			break;

		case 2:
			if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione))
				testrq = rq_preset;
			break;

		case 3:
			if(!Check_Stato(chk_selettore | chk_pos_home | chk_pressione))
				testrq = rq_preset_all;
			break;
		}
		break;
	}
}


// --------------------------------------------------------------


segment("pm_sdram") void Volantino_Preset(int dlf) {

	int		cnt, i, m, nz;
	float 	tmp;

	timer2 = time_counter;
	m = abs(timer2-timer0);
	if(m < dlf) return;

	timer0 = time_counter;
	tacca = ntacche-ntacche_old;			// conteggio movimento del volantino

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
		timer1=0;
	}
	else {
		cnt=0;
		timer1++;
		if(timer1==2) flag_move = 0;
	}

	Vtacche[indVt] = abs(cnt);				// agg. vettore tacche
	indVt++;
	if(indVt>=SIZE_VTACCHE) indVt=0;

	m =	nz = 0;
	for (i=0;i<SIZE_VTACCHE;i++) {					// sommatoria vettore tacche
		m += Vtacche[i];
		if(Vtacche[i]) nz++;
	}
}


// eof

