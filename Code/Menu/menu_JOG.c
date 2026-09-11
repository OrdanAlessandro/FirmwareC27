

enum{
	MENU_POMPA_VUOTO,
	MENU_CARICA_LASTRA_PORTELLO,
	MENU_CARICA_LASTRA,
	MENU_CARICA_LASTRA_RULLI,
	MENU_DIA,
	MENU_DIALAMA,
	MENU_DIACU,
	MENU_SATINATRICE,
	MENU_TASTATORE,
	MENU_CALIBRO,
	MENU_TASTATORE_3D,
	MENU_CUSTOM_TOOL,
	MENU_FORCELLA,
	MENU_MORSE_PNEU,
	MENU_SPRAY,
	MENU_POS_INIZIALI,
	MENU_CAMBIO_ANELLI,
	
	//ID fine menu
	MENU_END
};

enum{
	//Tastatore
	CMD_TASTATORE_UPDW,
	CMD_CALCOLO_H,
	CMD_RICERCA_FORO,
	CMD_RICERCA_CILINDRO,
	//Calibro
	CMD_CALIBRO_UPDW,
	CMD_CALIBRO_PRESET,
	CMD_RICERCA_CONTATTO_CALIBRO,
	//Tastatore 3D
	CMD_TASTATORE3D_ACTIVATE,
	CMD_TASTATORE3D_UPDW,
	CMD_TASTATORE3D_PRELIEVO,
	CMD_TASTATORE3D_ONOFF,
	CMD_TASTATORE3D_RICERCA_CONTATTO,
	CMD_TASTATORE3D_RICERCA_FORO,
	CMD_TASTATORE3D_RICERCA_CILINDRO,
	CMD_TASTATORE3D_ALLARME_ONOFF,
	//Custom tool
	CMD_CUSTOM_TOOL_UPDW,
	CMD_CUSTOM_TOOL_ONOFF,
	CMD_CUSTOM_TOOL_PRESET,
	//Spray
	CMD_SPRAY1_ARIA,
	CMD_SPRAY1_LIQUIDO,
	CMD_SPRAY2_ARIA,
	CMD_SPRAY2_LIQUIDO,
	CMD_SPRAY3_ARIA,
	CMD_SPRAY3_LIQUIDO,
	CMD_SPRAY4_ARIA,
	CMD_SPRAY4_LIQUIDO,
	//Satinatrice
	CMD_SATINATRICE_UPDW,
	CMD_SATINATRICE_ONOFF,
	//Morse pneumatiche
	CMD_MORSA1,
	CMD_MORSA2,
	CMD_MORSA3
};

segment("pm_sdram") void JOG_menu(void) {
	
	int flag;
	int i;
	char *s;
	
	if (!menu_fase) {
		
ll03:	
		//Azzera la struttura menu
		memset(menu,0,sizeof(MENU)*NUM_MAX_MENU);

		switch(menu_sel) {
			case MENU_POMPA_VUOTO:
				if((acs & Pompa_vuoto) && (flv & flv_doppio_canale)){
					char* s=no[0];
					if(flv & flv_abil_ch1) s=si[lng];
					//Inserisce la modalità nella seconda riga
					if(flv & flv_pressione_ch1)
						snprintf(m08_vuoto_01[lng]+16,16,"%s",str_pressione[lng]);
					else
						snprintf(m08_vuoto_01[lng]+16,16,"%s",str_vuoto[lng]);
					//e lo stato di abilitazione a destra
					sprintf(m08_vuoto_01[lng]+31,"%c",*s);
					menu[0].testo=m08_vuoto_01[lng];	// seleziona canale 1
					s=no[0];
					if(flv & flv_abil_ch2) s=si[lng];
					if(flv & flv_pressione_ch2)
						snprintf(m08_vuoto_02[lng]+16,16,"%s",str_pressione[lng]);
					else
						snprintf(m08_vuoto_02[lng]+16,16,"%s",str_vuoto[lng]);
					//e lo stato di abilitazione a destra
					sprintf(m08_vuoto_02[lng]+31,"%c",*s);
					menu[1].testo=m08_vuoto_02[lng];	// seleziona canale 2
					menu[2].testo=m08_vuoto_03[lng];	// toggle stato
					menu_last_row=3;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;
				
			case MENU_CARICA_LASTRA_PORTELLO:
				if(ccl == CL_PORTELLO) {
					menu[0].testo=m08_testo_01[lng];	// morsa
					menu[1].testo=m08_testo_02[lng];	// pressa
					menu[2].testo=m08_testo_05[lng];	// portello
					menu[3].testo=m08_testo_04[lng];	// aria
					menu[4].testo=m08_testo_06[lng];	// vuoto
					menu_last_row=5;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	

			case MENU_CARICA_LASTRA:
				if(ccl == CL_NO_PORTELLO) {
					menu[0].testo=m08_testo_01[lng];	// morsa
					menu[1].testo=m08_testo_02[lng];	// pressa
					menu[2].testo=m08_testo_04[lng];	// aria
					menu[3].testo=m08_testo_06[lng];	// vuoto
					menu_last_row=4;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
								
			case MENU_CARICA_LASTRA_RULLI:
				if(ccl == CL_RULLI) {
					menu[0].testo=m08_testo_01[lng];	// morsa
					menu[1].testo=m08_testo_02[lng];	// pressa
					menu[2].testo=m08_testo_03[lng];	// rulli
					menu[3].testo=m08_testo_04[lng];	// aria
					menu[4].testo=m08_testo_06[lng];	// vuoto
					menu_last_row=5;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
				
			case MENU_DIA:
				if(cgd == GD_DIASTD_C || cgd == GD_DIASTD_A || cgd == GD_DIASTD_B) {
					menu[0].testo=m01_testo_09[lng];	// dia up/dw
					menu[1].testo=m01_testo_10[lng];	// dia on/off
					menu_last_row=2;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
				
			
			case MENU_DIALAMA:
				if(cgd == GD_DIALAMA) {
					menu[0].testo=m01_testo_13[lng];	// dialama up/dw
					menu[1].testo=m01_testo_14[lng];	// dialama on/off
					menu_last_row=2;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
				
				
			case MENU_DIACU:
				if(cgd == GD_DIACU) {
					menu[0].testo=m01_testo_09[lng];	// diacu up/dw
					menu[1].testo=m01_testo_10[lng];	// diacu on/off				
					menu[2].testo=m01_testo_18[lng];	// diacu T96
					menu[3].testo=m01_testo_19[lng];	// diacu T97
					menu[4].testo=m01_testo_20[lng];	// diacu T98
					menu_last_row=5;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
						
			case MENU_SATINATRICE:
				if(acs & Satinatrice) {
					
					char *str="    ";
					if(nus>=20 && nus<=23) snprintf(str,4,"T%d",nus);
					memcpy(m01_testo_15[lng]+13,str,3);
					memcpy(m01_testo_16[lng]+13,str,3);
					
					menu_last_row = 0;
					menu[menu_last_row].testo=m01_testo_15[lng];	// Satinatrice up/dw
					menu[menu_last_row].cmd=CMD_SATINATRICE_UPDW;
					menu_last_row++;
					menu[menu_last_row].testo=m01_testo_16[lng];	// Satinatrice on/off
					menu[menu_last_row].cmd=CMD_SATINATRICE_ONOFF;
					menu_last_row++;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
			case MENU_TASTATORE:
				menu_last_row = 0;
				if(acs & Tastatore){
					if(probe_flag & probe_std){
						if(probe_flag & probe_pneumatico){
							menu[menu_last_row].testo=testo_tastatore_up_dw[lng];	// tastatore up/dw
							menu[menu_last_row].cmd=CMD_TASTATORE_UPDW;
							menu_last_row++;
						}
						//ricerca H
						menu[menu_last_row].testo=testo_calcolo_h[lng];
						menu[menu_last_row].cmd=CMD_CALCOLO_H;
						menu_last_row++;
						//ricerca foro
						menu[menu_last_row].testo=menu_centra_su_foro[lng];
						menu[menu_last_row].cmd=CMD_RICERCA_FORO;
						menu_last_row++;
						//ricerca cilindro
						menu[menu_last_row].testo=menu_centra_su_cilindro[lng];
						menu[menu_last_row].cmd=CMD_RICERCA_CILINDRO;
						menu_last_row++;
					}
				}
				//Se non ha inserito righe
				if(menu_last_row==0){
					menu_sel++;
					goto ll03;
				}
				break;
				
			case MENU_CALIBRO:
				menu_last_row = 0;
				if(acs & Tastatore){
					if(probe_flag & probe_lineare){
						// calibro up/dw
						menu[menu_last_row].testo=testo_calibro_up_dw[lng];	
						menu[menu_last_row].cmd=CMD_CALIBRO_UPDW;
						menu_last_row++;
						// ricerca contatto
						menu[menu_last_row].testo=menu_contatto_calibro[lng];
						menu[menu_last_row].cmd=CMD_RICERCA_CONTATTO_CALIBRO;
						menu_last_row++;
						// preset
						if(pcal_flag & 0x01){
							menu[menu_last_row].testo=testo_preset_calibro[lng];	// preset calibro lineare
							menu[menu_last_row].cmd=CMD_CALIBRO_PRESET;
							menu_last_row++;
						}
					}
				}
				//Se non ha inserito righe
				if(menu_last_row==0){
					menu_sel++;
					goto ll03;
				}
				break;
				
			case MENU_TASTATORE_3D:
				menu_last_row = 0;
				if(acs & Tastatore){
					if(probe3d_flag & probe3d_flg_exist){
						//Pneumatico?
						if(probe3d_tool == 0 && DEFINED_PROBE3D_DW){
							// tastatore 3D up/dw
							menu[menu_last_row].testo=menu_tastatore3d_1[lng];	
							menu[menu_last_row].cmd=CMD_TASTATORE3D_UPDW;
							menu_last_row++;
						}
						else if(probe3d_tool>0){
							// prelievo tastatore 3D
							menu[menu_last_row].testo=menu_tastatore3d_2[lng];	
							menu[menu_last_row].cmd=CMD_TASTATORE3D_PRELIEVO;
							menu_last_row++;
						}
						else{
							if(jog_device!=ACS_PROBE_3D)
								menu[menu_last_row].testo=menu_tastatore3d_not_used[lng];	
							else
								menu[menu_last_row].testo=menu_tastatore3d_used[lng];	
							menu[menu_last_row].cmd=CMD_TASTATORE3D_ACTIVATE;
							menu_last_row++;
						}
						
						
						if(DEFINED_PROBE3D_ON){
							// ON/OFF
							menu[menu_last_row].testo=menu_tastatore3d_3[lng];
							menu[menu_last_row].cmd=CMD_TASTATORE3D_ONOFF;
							menu_last_row++;
						}
						//Ricerca contatto Z
						menu[menu_last_row].testo=menu_ricerca_contatto_Z[lng];
						menu[menu_last_row].cmd=CMD_TASTATORE3D_RICERCA_CONTATTO;
						menu_last_row++;
						
						//Ricerca centro foro
						menu[menu_last_row].testo=menu_centra_su_foro[lng];
						menu[menu_last_row].cmd=CMD_TASTATORE3D_RICERCA_FORO;
						menu_last_row++;
						
						//Ricerca centro cilindro
						menu[menu_last_row].testo=menu_centra_su_cilindro[lng];
						menu[menu_last_row].cmd=CMD_TASTATORE3D_RICERCA_CILINDRO;
						menu_last_row++;
			
						// tastatore ctrl collisioni ON/OFF
						if(probe3d_attivo & probe3d_chk_contatto)
							memcpy(menu_tastatore3d_4[lng]+29," ON",4);					
						else
							memcpy(menu_tastatore3d_4[lng]+29,"OFF",3);
						menu[menu_last_row].testo=menu_tastatore3d_4[lng];	
						menu[menu_last_row].cmd=CMD_TASTATORE3D_ALLARME_ONOFF;
						menu_last_row++;
					}
				}
				//Se non ha inserito righe
				if(menu_last_row==0){
					menu_sel++;
					goto ll03;
				}
				break;
				
			case MENU_CUSTOM_TOOL:
				menu_last_row = 0;
				for(i=0;i<NUM_CUSTOM_TOOL;i++){
					if(!(custom_tool[i].flag & flag_ct_enabled)) continue;
					//Utensile presente
					if(custom_tool[i].ireference_up!=0 && custom_tool[i].ireference_dw!=0){
						menu[menu_last_row].testo = custom_tool[i].nome;
						menu[menu_last_row].testo2=testo_custom_tool_up_dw[lng];	// custom tool up/dw
						menu[menu_last_row].cmd=CMD_CUSTOM_TOOL_UPDW+(i<<16);
						menu_last_row++;
					}
					if(custom_tool[i].isubprogram_on!=0 && custom_tool[i].isubprogram_off!=0){
						menu[menu_last_row].testo = custom_tool[i].nome;
						menu[menu_last_row].testo2=testo_custom_tool_on_off[lng];	// custom tool on/off
						menu[menu_last_row].cmd=CMD_CUSTOM_TOOL_ONOFF+(i<<16);
						menu_last_row++;
					}
					if(custom_tool[i].isubprogram_preset){
						menu[menu_last_row].testo = custom_tool[i].nome;
						menu[menu_last_row].testo2=testo_custom_tool_preset[lng];	// custom tool preset
						menu[menu_last_row].cmd=CMD_CUSTOM_TOOL_PRESET+(i<<16);
						menu_last_row++;
					}
				}
				//Se non ha inserito righe
				if(menu_last_row==0){
					menu_sel++;
					goto ll03;
				}
				break;
			
			case MENU_FORCELLA:
				if(acs & Sensore_Forcella) {
					menu[0].testo=m01_testo_21[lng];	// forcella up/dw
					menu_last_row=1;
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;	
								
			case MENU_MORSE_PNEU:
				menu_last_row = 0;
				if(acs & Morse_pneumatiche) {
					if(DEFINED_M70){ //Morsa1
						menu[menu_last_row].testo=m01_testo_03[lng];	// morsa 1 M70/71
						menu[menu_last_row].cmd=CMD_MORSA1;
						menu_last_row++;
					}
					if(DEFINED_M80){ //Morsa2
						menu[menu_last_row].testo=m01_testo_04[lng];	// morsa 2 M80/81
						menu[menu_last_row].cmd=CMD_MORSA2;
						menu_last_row++;
					}
					if(DEFINED_M60){ //Morsa3
						menu[menu_last_row].testo=m01_testo_05[lng];	// morsa 3 M60/61
						menu[menu_last_row].cmd=CMD_MORSA3;
						menu_last_row++;
					}	
					if(menu_last_row == 0){
						menu_sel++;
						goto ll03;
					}
				}
				else {
					menu_sel++;
					goto ll03;
				}
				break;
				
				
			case MENU_SPRAY:
				menu_last_row = 0;
				
				menu[menu_last_row].testo=m01_testo_111[lng];	// on/off spray 1 aria
				menu[menu_last_row].cmd=CMD_SPRAY1_ARIA;
				menu_last_row++;
				
				if(DEFINED_SPRAY1_LIQUIDO){
					menu[menu_last_row].testo=m01_testo_121[lng];	// on/off spray 1 liquido
					menu[menu_last_row].cmd=CMD_SPRAY1_LIQUIDO;
					menu_last_row++;
				}
				if(DEFINED_SPRAY2_ARIA){
					menu[menu_last_row].testo=m01_testo_112[lng];	// // on/off spray 2 aria
					menu[menu_last_row].cmd=CMD_SPRAY2_ARIA;
					menu_last_row++;
				}
				if(DEFINED_SPRAY2_LIQUIDO){
					menu[menu_last_row].testo=m01_testo_122[lng];	// on/off spray 2 liquido
					menu[menu_last_row].cmd=CMD_SPRAY2_LIQUIDO;
					menu_last_row++;
				}		
				if(DEFINED_SPRAY3_ARIA){
					menu[menu_last_row].testo=m01_testo_113[lng];	// // on/off spray 3 aria
					menu[menu_last_row].cmd=CMD_SPRAY3_ARIA;
					menu_last_row++;
				}
				if(DEFINED_SPRAY3_LIQUIDO){
					menu[menu_last_row].testo=m01_testo_123[lng];	// on/off spray 3 liquido
					menu[menu_last_row].cmd=CMD_SPRAY3_LIQUIDO;
					menu_last_row++;
				}
				if(DEFINED_SPRAY4_ARIA){
					menu[menu_last_row].testo=m01_testo_114[lng];	// // on/off spray 4 aria
					menu[menu_last_row].cmd=CMD_SPRAY4_ARIA;
					menu_last_row++;
				}
				if(DEFINED_SPRAY4_LIQUIDO){
					menu[menu_last_row].testo=m01_testo_124[lng];	// on/off spray 4 liquido
					menu[menu_last_row].cmd=CMD_SPRAY4_LIQUIDO;
					menu_last_row++;
				}
				break;
				
			case MENU_POS_INIZIALI:
				menu[0].testo=m01_testo_01[lng];	// pos. iniziale xy
				menu[1].testo=m01_testo_02[lng];	// calcola H
				menu_last_row=2;
				break;		
			
			case MENU_CAMBIO_ANELLI:	
				if(acs & Cambio_anelli) {
					menu[0].testo=mca_testo_01[lng];	// cilindro prelievo
					menu[1].testo=mca_testo_02[lng];	// cilindro deposito
					menu[2].testo=mca_testo_03[lng];	// mano di presa
					menu[3].testo=mca_testo_04[lng];	// carrello
					menu[4].testo=mca_testo_05[lng];	// scarico
					menu[5].testo=mca_testo_06[lng];	// deposito
					menu[6].testo=mca_testo_07[lng];	// prelievo
					menu[7].testo=mca_testo_08[lng];	// carico
					menu_last_row=8;
				}
				else {
					menu_sel++;
					menu_sel = 0;
					menu_fase = data_entry = 0;
					goto ll03;
				}
				break;		
					
			case MENU_END:
			default:
				menu_sel = 0;
				menu_sel_row = menu_fase = data_entry = 0;
				goto ll03;
		}
		
		menu_fase++;
		if(menu_sel_row<0 || menu_sel_row>=menu_last_row) menu_sel_row=0;
		
		clear_lcd();
		
		copy_string_lcd(1,1,menu[menu_sel_row].testo);
		if(menu[menu_sel_row].testo2!=NULL) copy_string_lcd(2,1,menu[menu_sel_row].testo2);
	}

	//Gestione volantino
	Volantino(2500);
	Step_from_Host();
	if(tacca) {
		tacca = 0;
		
		switch(menu_sel){
		case MENU_TASTATORE:
		case MENU_TASTATORE_3D:

			if(menu[menu_sel_row].cmd == CMD_RICERCA_FORO ||
				menu[menu_sel_row].cmd == CMD_TASTATORE3D_RICERCA_FORO ||
				menu[menu_sel_row].cmd == CMD_RICERCA_CILINDRO || 
				menu[menu_sel_row].cmd == CMD_TASTATORE3D_RICERCA_CILINDRO){
								
				if (flag_move & 0x02)
					max_ricerca-=5;
				else
					max_ricerca+=5;
				
				if(max_ricerca>100) max_ricerca = 100;
				if(max_ricerca<5) max_ricerca = 5;
				
				snprintf(menu_centra_su_cilindro[lng]+26,6,"%dmm",max_ricerca);
				snprintf(menu_centra_su_foro[lng]+26,6,"%dmm",max_ricerca);
				goto ll03;
			}
			break;
		case MENU_SPRAY:
			//scorre il menu anche con volantino!
			if (flag_move & 0x02) menu_sel_row--;//Scende
			else menu_sel_row++;//Sale
			
			if (menu_sel_row>=menu_last_row) menu_sel_row=0;
			else if(menu_sel_row<0) menu_sel_row=menu_last_row-1;
			
			goto update_row;
		}
	}

	if (!data_entry) return;
	
	switch(data_entry) {

		case MENU_key:
			menu_sel++;
			if (menu_sel >= MENU_END) menu_sel = 0;
			menu_sel_row = menu_fase = data_entry = 0;
			break;
			
		case UP_key:
			data_entry = 0;
			menu_sel_row++;
			if (menu_sel_row==menu_last_row) menu_sel_row=0;
		
		update_row:
			clear_lcd();
			copy_string_lcd(1,1,menu[menu_sel_row].testo);
			if(menu[menu_sel_row].testo2!=NULL) copy_string_lcd(2,1,menu[menu_sel_row].testo2);
			
			flag = 0;
			if(cgd == GD_DIACU) {
				if(menu_sel == MENU_DIACU) {
					if(menu_sel_row == 2 && nud == 96) flag++;
					if(menu_sel_row == 3 && nud == 97) flag++;
					if(menu_sel_row == 4 && nud == 98) flag++;
					if(flag) copy_string_lcd(2,5,m01_testo_22[lng]); // IN USO
				}
			}
			break;

		case ENTER_key:
			data_entry = 0;	
			
			switch(menu_sel) {
				case MENU_POMPA_VUOTO:
					switch (menu_sel_row) {
						
						case 0:
							//Toggle abilitazione canale 1
							flv ^= flv_abil_ch1;
							s=no[0];
							if(flv & flv_abil_ch1) s=si[lng];
							sprintf(m08_vuoto_01[lng]+31,"%c",*s);
							clear_lcd();
							copy_string_lcd(1,1,menu[menu_sel_row].testo);
							break;
							
						case 1:
							//Toggle abilitazione canale 2
							flv ^= flv_abil_ch2;
							s=no[0];
							if(flv & flv_abil_ch2) s=si[lng];
							sprintf(m08_vuoto_02[lng]+31,"%c",*s);
							clear_lcd();
							copy_string_lcd(1,1,menu[menu_sel_row].testo);
							break;
							
						case 2:
							//Apre/Chiude canali
							ToggleAperturaCanali(flv);
							break;
					}
					break;
		
				case MENU_CARICA_LASTRA_PORTELLO:
					switch (menu_sel_row) {
						
						case 0:
							CL_MORSA_TOGGLE;
							break;

						case 1:
							CL_PRESSA_TOGGLE;
							break;
							
						case 2:
							CL_PORTELLO_TOGGLE;
							break;

						case 3:
							CL_ARIA_TOGGLE;
							break;							
							
						case 4:
							ToggleAperturaCanali(flv_abil_ch1);
							break;							
					}
					break;

					
				case MENU_CARICA_LASTRA:
					switch (menu_sel_row) {
						
						case 0:
							CL_MORSA_TOGGLE;
							break;

						case 1:
							CL_PRESSA_TOGGLE;
							break;
							
						case 2:
							CL_ARIA_TOGGLE;
							break;	
							
						case 3:
							ToggleAperturaCanali(flv_abil_ch1);
							break;						
					}
					break;
					
					
				case MENU_CARICA_LASTRA_RULLI:
					switch (menu_sel_row) {
						
						case 0:
							CL_MORSA_TOGGLE;
							break;

						case 1:
							CL_PRESSA_TOGGLE;
							break;
							
						case 2:
							CL_RULLI_TOGGLE;
							break;

						case 3:
							CL_ARIA_TOGGLE;
							break;					
							
						case 4:
							ToggleAperturaCanali(flv_abil_ch1);
							break;							
					}
					break;
					
				
				case MENU_DIA:
					switch (menu_sel_row) {
						case 0:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								if(CHK_DIACU_UP){
									DIACU_CILINDRO_DW;
									jog_ox = oxd;
									jog_oy = oyd;
									jog_preset = pdz;
								}
								else{
									JogClearOffset();
									DiacuLama_Off();
								}
							}	
							break;	

						case 1:	
							if(!Check_Stato(chk_selettore | chk_pressione)) Diacu_ON_OFF();
							break;
					}
					break;
					

				case MENU_DIALAMA:
					switch (menu_sel_row) {
						case 0:
							if(!Check_Stato(chk_selettore | chk_pressione))  {
								if(CHK_MSPINDLE_04_UP)
									MSPINDLE_04_DW;
								else
									DiacuLama_Off();
								
							}
							break;	

						case 1:	
							if(!Check_Stato(chk_selettore))  Diacu_ON_OFF();
							break;
					}
					break;
										
				case MENU_DIACU:
					switch (menu_sel_row) {
						case 0:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								 if(CHK_DIACU_UP){
									DIACU_CILINDRO_DW;
									jog_ox = oxd;
									jog_oy = oyd;
									if(nud==96) jog_preset = pd1;
									else if(nud==97) jog_preset = pd2;
									else if(nud==98) jog_preset = pd3;
								}
								else{
									JogClearOffset();
									DiacuLama_Off();
								}
							}
							break;	

						case 1:	
							if(!Check_Stato(chk_selettore | chk_pressione)) Diacu_ON_OFF();
							break;

						case 2:	
							if(!Check_Stato(chk_selettore | chk_pressione)) testrq = rq_cambio_ut_dia_96;
							break;

						case 3:	
							if(!Check_Stato(chk_selettore | chk_pressione)) testrq = rq_cambio_ut_dia_97;
							break;

						case 4:	
							if(!Check_Stato(chk_selettore | chk_pressione)) testrq = rq_cambio_ut_dia_98;
							break;
					}
					break;
					
				case MENU_SATINATRICE:
					switch (menu[menu_sel_row].cmd) {
						case CMD_SATINATRICE_UPDW:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								if(CHECK_REF_SATINATRICE_UP){
									jog_ox = satin_X;
									jog_oy = satin_Y;
									jog_preset = 0;	
									if(nus==20) 	jog_preset=satin_Z20;
									else if(nus==21)jog_preset=satin_Z21;
									else if(nus==22)jog_preset=satin_Z22;
									else if(nus==23)jog_preset=satin_Z23;
									SATINATRICE_DW;
								}
								else{
									JogClearOffset();	
									SATINATRICE_UP;						
								}
							}
							break;	

						case CMD_SATINATRICE_ONOFF:	
							if(!Check_Stato(chk_selettore | chk_pressione)) Satinatrice_ON_OFF();
							break;
					}
					break;
					
				case MENU_TASTATORE:
					switch (menu[menu_sel_row].cmd) {
					case CMD_TASTATORE_UPDW:
						//Up/Dw tastatore
						if(!Check_Stato(chk_selettore | chk_pressione)){
							DiacuLama_Off();
							PROBE_TOGGLE;
							if(CHK_PROBE_DW){
								jog_ox = probe_X;
								jog_oy = probe_Y;
								jog_preset = GetProbePreset();
							}
							else{
								JogClearOffset();
							}	
						}
						break;
					case CMD_RICERCA_FORO:
						//Ricerca foro
						if(!Check_Stato(chk_selettore | chk_pos_home)) testrq = rq_ricerca_foro;
						break;
					case CMD_RICERCA_CILINDRO:
						//Ricerca cilindro
						if(!Check_Stato(chk_selettore | chk_pos_home)) testrq = rq_ricerca_cilindro;
						break;
					case CMD_CALCOLO_H:
						//Calcolo H
						if(!Check_Stato(chk_selettore | chk_pos_home)) testrq = rq_calcolo_h;
						break;
					}
					break;
					
					
				case MENU_CALIBRO:
					switch (menu[menu_sel_row].cmd) {
					case CMD_CALIBRO_UPDW:{
						//Up/Dw calibro
						if(Check_Stato(chk_selettore | chk_pressione)) break;
				
						JogResetDevices();
						if(!Fault) JogStart();
				
						bool down=CHECK_CAGE_DW;		
						if(down){
							CageUp(true);
							//Reset eventuale di offset e preset da mandrino
							JogClearOffset();
						}
						else{
							CageDw(true);
							jog_ox = cage_X;
							jog_oy = cage_Y;
							jog_preset = cage_Z;
							if(!(probe_flag & probe_no_zero)) AzzeraEncoderCalibro(2000);
						}
						break;}
					case CMD_RICERCA_CONTATTO_CALIBRO:
						if(!Check_Stato(chk_selettore | chk_pos_home)){
							DiacuLama_Off();
							testrq = rq_contatto_calibro;
						}
						break;
					case CMD_CALIBRO_PRESET:
						//Preset calibro
						if(Check_Stato(chk_selettore | chk_pos_home)) break;
						JogResetDevices();
						if(!Fault) JogStart();
						testrq = rq_preset_calibro;
						break;
					}
					break;

					
				case MENU_TASTATORE_3D:
					switch (menu[menu_sel_row].cmd) {
					case CMD_TASTATORE3D_ACTIVATE:
						if(jog_device!=ACS_PROBE_3D){
							JogClearOffset();
							jog_ox = probe3d_offset_X;
							jog_oy = probe3d_offset_Y;
							jog_preset = probe3d_preset;
							jog_device = ACS_PROBE_3D;
						}
						else
							JogClearOffset();
					
						if(jog_device!=ACS_PROBE_3D)
							menu[menu_sel_row].testo=menu_tastatore3d_not_used[lng];	
						else
							menu[menu_sel_row].testo=menu_tastatore3d_used[lng];	
							
						goto update_row;
						
					case CMD_TASTATORE3D_UPDW:
						if(Check_Stato(chk_selettore | chk_pressione)) break;
				
						JogResetDevices();
						if(!Fault) JogStart();
				
						if(CHKOUT_PROBE3D_DW){
							Probe3D_UpOff();
					
							//Reset eventuale di offset e preset da mandrino
							JogClearOffset();
					
							//Aggiorna limiti assi
							UpdateJogAxisLimit(V_nro);
						}
						else{
							float lim_inf=0,lim_sup=0;
							V9 pos;
							V9_GetPosAssi(&pos,0);
					
					
							if(!CheckCollisionBox(&pos,NULL,
								probe3d_offset_X,
								probe3d_offset_Y,
								probe3d_preset,
								false)){
					
								//Il punto di discesa sarebbe in collisione!		
								Fault_s = msg_alm_collision_check;
								break;
							}

							Probe3D_DownOn();
							jog_ox = probe3d_offset_X;
							jog_oy = probe3d_offset_Y;
							jog_preset = probe3d_preset;
					
							//Aggiorna limiti assi
							UpdateJogAxisLimit(V_nro);
						}
						break;

					case CMD_TASTATORE3D_PRELIEVO:
						//Prelievo della torretta del tastatore 3D
						if(Check_Stato(chk_selettore | chk_pos_home|chk_pressione)) break;
				
						JogResetDevices();
						if(!Fault) JogStart();
				
						if(probe3d_tool>0){
							if(ntc != probe3d_tool || !sdc){
								if(probe3d_tool>nmt || !Mag_Utensili[probe3d_tool].stato){
									//Utensile non presente
									Fault_s = msg_torretta_vuota;
									break;	
								}
								testrq = rq_prelievo_tastatore3d;
							}
							else{
								Probe3D_DownOn();
								jog_ox = probe3d_offset_X;
								jog_oy = probe3d_offset_Y;
								jog_preset = probe3d_preset;
						
								//Aggiorna limiti assi
								UpdateJogAxisLimit(V_nro);
							}
						}
						break;

							
					case CMD_TASTATORE3D_ONOFF:
						if(CHKOUT_PROBE3D_ON){
							Probe3D_UpOff();
							//Reset eventuale di offset e preset da mandrino
							JogClearOffset();
						}
						else{
							Probe3D_DownOn();
							jog_ox = probe3d_offset_X;
							jog_oy = probe3d_offset_Y;
							jog_preset = probe3d_preset;
					
							//Aggiorna limiti assi
							UpdateJogAxisLimit(V_nro);
						}
						break;
						
					case CMD_TASTATORE3D_ALLARME_ONOFF:
						probe3d_attivo ^= probe3d_chk_contatto;
						if(probe3d_attivo & probe3d_chk_contatto)
							memcpy(menu_tastatore3d_4[lng]+29," ON",3);
						else
							memcpy(menu_tastatore3d_4[lng]+29,"OFF",3);
						goto update_row;
						
					case CMD_TASTATORE3D_RICERCA_CONTATTO:
						if(Check_Stato(chk_selettore | chk_pos_home)) break;
						jog_ox = probe3d_offset_X;
						jog_oy = probe3d_offset_Y;
						jog_preset = probe3d_preset;	
						testrq = rq_contatto_Z_tastatore3d;
						break;	
							
					case CMD_TASTATORE3D_RICERCA_FORO:
						if(Check_Stato(chk_selettore | chk_pos_home)) break;
						jog_ox = probe3d_offset_X;
						jog_oy = probe3d_offset_Y;
						jog_preset = probe3d_preset;	
						testrq = rq_ricerca_foro_tastatore3d;
						break;	
						
				
					case CMD_TASTATORE3D_RICERCA_CILINDRO:
						if(Check_Stato(chk_selettore | chk_pos_home)) break;
						jog_ox = probe3d_offset_X;
						jog_oy = probe3d_offset_Y;
						jog_preset = probe3d_preset;	
						testrq =rq_ricerca_cilindro_tastatore3d;
						break;
					}
					break;
			
			
				case MENU_CUSTOM_TOOL:{
					int cmd = menu[menu_sel_row].cmd & 0xFFFF;
					int i = menu[menu_sel_row].cmd >> 16;
					
					switch(cmd) {
					case CMD_CUSTOM_TOOL_UPDW:
						if(Check_IO(custom_tool[i].ireference_up-1)){
							//UP->DW
							Write_IO(custom_tool[i].ireference_dw-1);
							jog_ox = custom_tool[i].offset_x;
							jog_oy = custom_tool[i].offset_y;
							jog_preset = custom_tool[i].preset;
						}
						else{
							//DW->UP
							Write_IO(custom_tool[i].ireference_up-1);
							JogClearOffset();	
						}
						break;
						
					case CMD_CUSTOM_TOOL_ONOFF:
						testrq = rq_custom_tool_on_off;
						break;
						
					case CMD_CUSTOM_TOOL_PRESET:
						testrq = rq_custom_tool_preset;
						break;
					}
					break;}						
					
				case MENU_FORCELLA:
					FORCELLA_TOGGLE;
					break;
					
				case MENU_MORSE_PNEU:
					switch (menu[menu_sel_row].cmd) {
					case CMD_MORSA1:
						M70_TOGGLE;
						break;

					case CMD_MORSA2:	
						M80_TOGGLE;
						break;
						
					case CMD_MORSA3:	
						M60_TOGGLE;
						break;
					}
					break;

				case MENU_SPRAY:
					if(!Check_Stato(chk_pressione)){
						switch (menu[menu_sel_row].cmd) {
						case CMD_SPRAY1_ARIA:
							 SPRAY1_ARIA_TOGGLE;
							break;	
						case CMD_SPRAY1_LIQUIDO:	
							SPRAY1_LIQUIDO_TOGGLE;
							break;
						case CMD_SPRAY2_ARIA:
							SPRAY2_ARIA_TOGGLE;
							break;
						case CMD_SPRAY2_LIQUIDO:	
							SPRAY2_LIQUIDO_TOGGLE;
							break;
						case CMD_SPRAY3_ARIA:
							SPRAY3_ARIA_TOGGLE;
							break;
						case CMD_SPRAY3_LIQUIDO:	
							SPRAY3_LIQUIDO_TOGGLE;
							break;
						case CMD_SPRAY4_ARIA:
							SPRAY4_ARIA_TOGGLE;
							break;
						case CMD_SPRAY4_LIQUIDO:	
							SPRAY4_LIQUIDO_TOGGLE;
							break;
						}
					}
					break;
					
				case MENU_POS_INIZIALI:
					switch (menu_sel_row) {
						case 0:
							if(!Check_Stato(chk_selettore | chk_pos_home)) {
								testrq = rq_move_xy;
								Menu(POS_view,0);
							}
							break;

						case 1:
							Jog_Calcola_H();
							break;
					}
					break;					
					
				case MENU_CAMBIO_ANELLI:
					switch (menu_sel_row) {
						case 0:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								DiacuLama_Off();
								CA_PRELIEVO_TOGGLE;
							}
							break;

						case 1:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								DiacuLama_Off();
								CA_DEPOSITO_TOGGLE;
							}
							break;
							
						case 2:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								DiacuLama_Off();
								CA_MANO_PRESA_TOGGLE;
							}
							break;		
												
						case 3:
							if(!Check_Stato(chk_selettore | chk_pressione)){
								DiacuLama_Off();
								CA_CARRELLO_TOGGLE;
							}
							break;		
										
						case 4:
							testrq = rq_can_scarico;
							break;
							
						case 5:
							testrq = rq_can_deposito;
							break;	
													
						case 6:
							testrq = rq_can_prelievo;
							break;	
											
						case 7:
							testrq = rq_can_carico;
							break;
					}
					break;							
			}
			
			break;
	}
}


// -------------------------------------------------
// calcola H: altezza materiale = discesa Z sul sensore - pos. corrente Z
segment("pm_sdram") void Jog_Calcola_H(void) {
	
	if(!(status & pos_home)) Fault_s = msg_non_consentito;
	else {
		zam = dzs - (float)Vx[Az].Cpos * Vx[Az].Fix;
		zpi = dzs - zam;			// agg. pos. iniziale Z
		Send_Fparm(zam, RxTx_zam);
		Fault_s = msg_h_updated;	// msg: par. h aggiornato!
	}
}

