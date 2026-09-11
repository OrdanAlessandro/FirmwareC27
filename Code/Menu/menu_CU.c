// -----------------------------------------
//			menu cambio utensile
//


segment("pm_sdram") void CU_menu(void) {

	int		i, m;
	char*	s;
	char	buffer[20];

	if(!menu_fase) {
		menu_fase++;
		menu_last_row=6;
		Azzera_Volantino();
		req_agg_display = 0;
		goto l001;
	}

	Volantino(2500);

	Step_from_Host();
	
	if (tacca) {
		tacca = 0;
		
		if (row_menu_cu==1) {
			if (opt & opt_dTv) goto l001;
			if (flag_move & 0x02) ntc--;
			else ntc++;
			if (ntc < 1) ntc = nmt;
			if (ntc > nmt) ntc = 1;		
			
			nts = ntc;			
			Send_Iparm(ntc, RxTx_ntc);
			goto l001;
		}
		
		if (flag_move & 0x02) nts--;
		else nts++;
		if (nts < 1) nts = nmt;
		if (nts > nmt) nts = 1;		
		Send_Iparm(nts, RxTx_nts);
		goto l001;
	}

	if(req_agg_display) {		// rq agg. display
		req_agg_display = 0;
		goto l001;
	}

	if(!data_entry) return;
	
	m = data_entry;
	data_entry = 0;

	switch(m) {

		case CU_key:
			menu_sel_row = menu_fase = row_menu_cu = 0;
			break;

		case PRESET_key:
			if(!Check_Stato(chk_selettore | chk_pos_home | chk_rpm0)){
				DiacuLama_Off();
				testrq = rq_preset_cu;
			}
			break;
			
		case UP_key:
			row_menu_cu++;
			if(row_menu_cu==menu_last_row) row_menu_cu=0;
			if(row_menu_cu==1) nts=ntc;

		l001:
			clear_lcd();
			memset(buffer,0x20,16);
			for (i=1; i<=nmt; i++) {
				if(!Mag_Utensili[i].stato) buffer[i-1] = '_';
				else buffer[i-1] = '+';
			}
			sprintf(buffer+13,"T%2i",ntc);
			copy_string_lcd(1,1,buffer);
			load_cursor_lcd(1, nts);

			switch (row_menu_cu) {

				case 0:					// SITUAZIONE CONI
					sprintf(m11_testo_01[lng]+14,"%2i",nts);
					copy_string_lcd(2,1,m11_testo_01[lng]);
					break;

				case 1:					// PRESENZA CONO
					if(sdc) s=si[lng];
					else s=no[0];
					sprintf(m11_testo_02[lng]+15,"%c",*s);
					copy_string_lcd(2,1,m11_testo_02[lng]);
					break;

				case 2:					// AGGANCIO/SGANCIO
					copy_string_lcd(2,1,m11_testo_03[lng]);
					break;

				case 3:					// MUOVI MAGAZZINO
					copy_string_lcd(2,1,m11_testo_04[lng]);
					break;

				case 4:					// PRELIEVO CONO
					if(!Mag_Utensili[nts].stato) {
						sprintf(m11_testo_06[lng]+14,"%2i",nts);
						copy_string_lcd(2,1,m11_testo_06[lng]);
					}
					else {
						sprintf(m11_testo_05[lng]+14,"%2i",nts);
						copy_string_lcd(2,1,m11_testo_05[lng]);
					}
					load_cursor_lcd(1, nts);
					break;

				case 5:					// PRESET MAGAZZINO
					copy_string_lcd(2,1,m11_testo_08[lng]);
					break;
			}
			break;


		case ENTER_key:
			switch (row_menu_cu) {

			case 0:
				if(!Mag_Utensili[nts].stato) Mag_Utensili[nts].stato=1;
				else Mag_Utensili[nts].stato=0;
				CU_Aggiorna_Dati_Mag(nts, 1);
				goto l001;

			case 1:
				if(sdc) sdc=0;		// stato del cono
				else sdc=1;
				Send_Iparm(sdc, RxTx_sdc);
				goto l001;

			case 2:
				testrq = rq_clamp;
				break;

			case 3:
				if(!Check_Stato(chk_selettore | chk_pressione | chk_pos_home | chk_rpm0)) {

					// per rastrelliera singola oppure singola VPE verifica posizione asse Y
					if(cmu == TMU_STD || cmu == TMU_VPE) {

						if(((float)Vx[Ay].Cpos * Vx[Ay].Fix) > (Mag_Utensili[ntc].Ypos + Mag_Utensili[ntc].dys)) {
							Fault_s = msg_collisione;
							break;
						}
					}

					testrq = rq_move_mag;
				}

				break;

						case 4:
				if(!Check_Stato(chk_selettore | chk_pressione | chk_pos_home | chk_rpm0)) {
					if(!Mag_Utensili[nts].stato) {
						ntc = nts;
						testrq = rq_unload;
					}
					else {
						if(!sdc) {
							ntc = nts;
							testrq = rq_load;
						}
						else testrq = rq_change;
					}
				}
				break;

			case 5:
				if(!Check_Stato(chk_selettore | chk_pressione | chk_pos_home | chk_rpm0)) testrq = rq_preset_cu_all;
				break;
			}
		break;
		
	default:
		//Se non ha gestito ripristina evento
		data_entry=m;
	}
}

	
// eof

