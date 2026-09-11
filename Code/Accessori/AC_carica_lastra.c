//-------------------------------------------
//-											-
//-			AC_carica_lastra.c				-
//-											-
//-------------------------------------------

 
 segment("dm_sdram") int 	CL_numero_tentativi;
 
 segment("dm_sdram") SUBPROGRAM_DATA ClProgData;

// --------------------------------------------------------------


segment("pm_sdram") int	Carica_Lastra(int funct) {

	if(!(acs & Carica_lastra)) return 0;
	
	
	int ret = Subprogram_Start(funct,
		&ClProgData,
		Seq_Carica_Lastra,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);

	if(!Fault){
		ntl++;
		Send_Iparm(ntl,RxTx_ntl);
	}
	
	return ret;
}


/*
 --------------------------------------------------------------
 ******* CONTROLLO VUOTO
M750:	Forza ripristino del vuoto
M751:	Imposta vuoto su canale1
M752:	Imposta vuoto su canale2
M753:	Imposta vuoto su entrambi i canali
M754:	Accende/Spegne/toggle vuoto 1
M755:	Accende/Spegne/toggle vuoto 2
M756:	Abilita/Disabilita controllo allarme perdita vuoto da ISO

*/

segment("pm_sdram") int Seq_Carica_Lastra(SUBPROGRAM_DATA *subp) {

	int		m;
	
	switch (subp->phase)	{
		
		case 0:
			return Subprogram_GetLine(subp);
					
		case 701:	// chiude vuoto su canale 1
			fcv &= ~fcv_canale1_aperto;
			subp->phase = 0;
			break;
		
		case 702:	// chiude morsa
			CL_MORSA_CHIUDE;
			subp->phase = 0;
			break;

		case 703:	// chiude aria
			CL_ARIA_CHIUDE;
			subp->phase = 0;
			break;
			
		case 704:	// chiude pressa
			CL_PRESSA_CHIUDE;
			subp->phase = 0;
			break;
		
		case 706:	// chiude rulli
			CL_RULLI_CHIUDE;
			subp->phase = 0;
			break;
			
		case 707: // arresto mandrino
			Gruppo_Mandrino(GM_ARRESTO);
			subp->phase = 0;
			break;
					
		case 711:	// apre vuoto su canale 1
			if(flv & flv_pompa_automatica){
				RIPRISTINO_VUOTO_ON;
				SetTimeout(time_Vacuum,3 * sec);
			}
			else
				RipristinoCanaliVuoto(flv_abil_ch1);
			subp->phase = 0;
			break;
			
		case 712:	// apre morsa
			CL_MORSA_APRE;
			subp->phase = 0;
			break;

		case 713:	// apre aria
			CL_ARIA_APRE;
			subp->phase = 0;
			break;
			
		case 714:	// apre pressa
			CL_PRESSA_APRE;
			subp->phase = 0;
			break;
		
		case 716:	// apre rulli
			CL_RULLI_APRE;
			subp->phase = 0;
			break;
			
		case 717:	// apre morsa M80
			M80_ON;
			subp->phase = 0;
			break;
			
		case 718:	// chiude morsa M80
			M80_OFF;
			subp->phase = 0;
			break;
			
//----------------------------------------------------------------

		case 719:	//Apre il vuoto e lo verifica il numero di volte richiesto per il tempo massimo indicato
			CL_numero_tentativi = 1;
			if(subp->function & T_funct) CL_numero_tentativi = subp->T_value;	
			if(!(subp->function & D_funct)){
				subp->phase = 0;
				Fault = msg_funz_indisponibile;
				break;
			}
			//Imposta un tempo massimo di raggiungimento del vuoto. Non ne capisco il senso in funzione del
			//timeout se è personalizzabile il numero tentativi...
			SetTimeout(subp->timeout,subp->D_value * msec);
			subp->phase = 7191;
			
			//Esegue subito il primo tentativo
		case 7191:
			//Esegue il tentativo di prendere il vuoto
			CL_numero_tentativi--;
			if(CL_numero_tentativi<0){
				//Esauriti i tentativi
				if(opt & opt_no_pause_alarm)
					Fault = msg_cl_vuoto;
				else
					Fault_p = msg_cl_vuoto;
				
				subp->phase = 0;
				break;
			}
			
			if(flv & flv_pompa_automatica){
				SetTimeout(time_Vacuum,3 * sec);
				RIPRISTINO_VUOTO_ON;
			}
			else
				//Apre il vuoto e da tre secondi perchè vada in presa
				RipristinoCanaliVuoto(flv_abil_ch1);
				
			subp->phase++;
			break;
		case 7192:
			//Esaurito il tempo massimo per raggiungere il vuoto	
			if(TimeoutExpired(subp->timeout)){
				if(opt & opt_no_pause_alarm)
					Fault = msg_cl_vuoto;
				else
					Fault_p = msg_cl_vuoto;
			 	subp->phase = 0;
			 	break;
			}
			
			//Aspetta time_Vacuum prima di verificare il vuoto
			if(!TimeoutExpired2(time_Vacuum,500*msec)) break;
			
			if(flv & flv_pompa_automatica){
				//Pompa automatica controlla direttamente il segnale di allarme
				if(!CHK_ALM_VUOTO){
					//Vuoto preso
				 	RIPRISTINO_VUOTO_OFF;
				 	subp->phase = 0;
				 	break;
				}
			}
			else{
						
				//Inizia a verificare il vuoto, dopo la precedente attesa sarà quindi o in presa o in allarme
				if(DEFINED_CHK_SOGLIA2_VUOTO && !CHK_SOGLIA2_VUOTO || DEFINED_CHK_ALM_VUOTO && !CHK_ALM_VUOTO){
					//Sopra la soglia di allarme, o è in presa o è in allarme!
				
					//E' andato in allarme
					if(Alarms & Alm_vuoto){
						//Se è andato in allarme, attende lo spegnimento della pompa!
						if(!DEFINED_CHK_SOGLIA1_VUOTO || !CHK_SOGLIA1_VUOTO)
							//Raggiunta soglia massima o pompa automatica e quindi non più in allarme con valvola chiusa, riprova!	
							subp->phase = 1719;
					
						break;
					}
				
					//Vuoto preso
				 	subp->phase = 0;
				 	break;
				}
			}
			break;

//----------------------------------------------------------------

		case 721:	// check vuoto
			Subprogram_LoadTime(subp);
			break;
			
		case 1721:
			if(flv & flv_pompa_automatica){
				//Pompa automatica controlla direttamente il segnale di allarme
				if(!CHK_ALM_VUOTO){
					//Vuoto preso
				 	RIPRISTINO_VUOTO_OFF;
				 	subp->phase = 0;
				}
			}
			else{
				if((DEFINED_CHK_SOGLIA2_VUOTO && !CHK_SOGLIA2_VUOTO || DEFINED_CHK_ALM_VUOTO && !CHK_ALM_VUOTO) && !(Alarms & Alm_vuoto))
					subp->phase = 0;
			}
				
			if(TimeoutExpired(subp->timeout)) {
				if(opt & opt_no_pause_alarm)
					Fault = msg_cl_vuoto;
				else
					Fault_p = msg_cl_vuoto;
			 	subp->phase = 0;
			}
			break;
			
		case 722:	// check presenza lastra
			if(CL_CHK_LASTRA) Fault=msg_cl_lastra; 
			subp->phase = 0;
			break;
						
		case 724:	// check pressa chiusa
			Subprogram_LoadTime(subp);
			break;
			
		case 1724:
			if(CL_CHK_PRESSA_CHIUSA) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault=msg_cl_pressa;		
			break;
		

		case 726:	// check rulli chiusi
			Subprogram_LoadTime(subp);
			break;
			
		case 1726:
			if(!CL_CHK_RULLI_APERTI) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault=msg_cl_rulli;		
			break;

		case 734:	// check pressa aperta
			Subprogram_LoadTime(subp);
			break;
			
		case 1734:
			if(CL_CHK_PRESSA_APERTA) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault=msg_cl_pressa;		
			break;
			

		case 736:	// check rulli aperti
			Subprogram_LoadTime(subp);
			break;
			
		case 1736:
			if(CL_CHK_RULLI_APERTI) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault=msg_cl_rulli;		
			break;
			
		case 741:	// movimento assi: ridirezione su programma comune	
			subp->phase = 412;
			break;
			
		case 742:	// movimento assi XYZ dentro al foro
			m = 0;
			if(subp->function & X_funct) {
				m |=	xmove_c;
				posX = G54[8].xpos;
			}
			if(subp->function & Y_funct) {
				m |=	ymove_c;
				posY = G54[8].ypos;
			}
			if(subp->function & Z_funct) {
				m |=	zmove_c;
				posZ = G54[8].zpos;
			}
			
			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			Pos_assi(m);
			
			vxr = subp->save_vxr;	
			subp->phase = 0;
			break;
			
		case 743:	//	avanzamento lungo asse
			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			posY = G54[8].ypos + ycl;
			Pos_assi(ymove_c);

			vxr = subp->save_vxr;
			subp->phase = 0;		
			break;					
								
		case 744:	// avanzamento rulli
			subp->save_vxr = vxr;
			vxr = 50.0;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			if(subp->function & A_funct){
				AzzeraPosAsse(Aa);
				posA = ycl;				// avanzamento rulli asse A
				Pos_assi(amove_c);
				vxr = subp->save_vxr;
				AzzeraPosAsse(Aa);
			}
			else{
				AzzeraPosAsse(Ab);
				posB = ycl;				// avanzamento rulli assse B
				Pos_assi(bmove_c);
				vxr = subp->save_vxr;
				AzzeraPosAsse(Ab);
			}

			subp->phase = 0;
			break;		
			
		case 750: //Ripristino vuoto dei canali abilitati, simula pulsante di ripristino
			if(flv & flv_pompa_automatica){
				RIPRISTINO_VUOTO_ON;
				SetTimeout(time_Vacuum,3 * sec);
			}
			else
				RipristinoCanali();
			subp->phase = 0;
			break;
			
		case 751:
			flv &= ~(flv_abil_ch1|flv_abil_ch2);
			flv |= flv_abil_ch1;
			subp->phase = 0;
			break;
			
		case 752:
			flv &= ~(flv_abil_ch1|flv_abil_ch2);
			flv |= flv_abil_ch2;
			subp->phase = 0;
			break;
			
		case 753:
			flv |= flv_abil_ch1|flv_abil_ch2;
			subp->phase = 0;
			break;
			
		case 754:
			//Accende/Spegne/toggle vuoto 1
			flv |= flv_abil_ch1;
			flv &= flv_pressione_ch1;
			
			if(subp->function & T_funct)
				//Toggle canale
				fcv ^= fcv_canale1_aperto;
			else if(!(subp->function & S_funct))
				//Apre il canale
				fcv |= fcv_canale1_aperto;
			else
				//Chiude il canale
				fcv &= ~fcv_canale1_aperto;
				
			if(fcv & fcv_canale1_aperto)
				SetTimeout(time_Vacuum,3 * sec);
				
			subp->phase = 0;
			break;
		
		case 755:
			//Accende/Spegne/toggle vuoto 2
			flv |= flv_abil_ch2;
			flv &= flv_pressione_ch2;
			
			if(subp->function & T_funct)
				//Toggle canale
				fcv ^= fcv_canale2_aperto;
			else if(!(subp->function & S_funct))
				//Apre canale
				fcv |= fcv_canale2_aperto;
			else
				//Chiude il canale
				fcv &= ~fcv_canale2_aperto;
				
			if(fcv & fcv_canale2_aperto)
				SetTimeout(time_Vacuum,3 * sec);
				
			subp->phase = 0;
			break;
			
		case 756:
			//Abilita/Disabilita allarme perdita vuoto da ISO
			if(subp->function & R_funct)
				flag_alm_iso &= ~chk_vuoto;
			else
				flag_alm_iso |= chk_vuoto;
			subp->phase = 0;
			break;		
			
			
		default:
			//Gestione comune sottoprogrammi
			if(Subprogram_Common(subp))
				break;
		
			if(!Fault) Fault = msg_funz_indisponibile;
			break;
	}
	
	
	//Gestione del fault
	if(Fault) Subprogram_Fault(subp);
	
	return Fault;
}


segment("pm_sdram") int	Seq_Carica_Lastra_GetAbs(int funct) {
	V9 pos;
	int move_assi = 0;
	
	SUBPROGRAM_DATA subp={0};

	if(Subprogram_Load(&subp,funct)) return Fault;
	
	int ret = 0;
	
	while(ret != 99) {
		
		switch (subp.phase)	{
		
		case 0:	
 			ret = Subprogram_GetLine(&subp);
 			break;
		
		case 741:	// movimento assi XYZ: ridirezione su programma comune
			subp.phase = 412;
			break;
		
		case 742:	// movimento assi XYZ dentro al foro
			if(subp.function & X_funct) {
				move_assi |= xmove_c;
				pos.x = G54[8].xpos;
			}
			if(subp.function & Y_funct) {
				move_assi |= ymove_c;
				pos.y = G54[8].ypos;
			}
			if(subp.function & Z_funct) {
				move_assi |= zmove_c;
				pos.z = G54[8].zpos;
			}
			subp.phase = 0;
			break;
		
		case 743:	//	avanzamento Y
			move_assi |= ymove_c;
			pos.y = G54[8].ypos + ycl;
			subp.phase = 0;		
			break;					
							
		case 744:	// avanzamento rulli
		case 745:	// avanzamento rulli laser alone
			if(subp.function & A_funct){
				move_assi |= amove_c;
				pos.a = 0;
			}
			else{
				move_assi |= bmove_c;
				pos.b = 0;
			}
			
			subp.phase = 0;
			break;		
			
		default:
			Subprogram_Common_GetAbs(&subp,&pos,&move_assi);
			subp.phase = 0;
			break;
		}
	}
	
	// aggiorna pos. assolute
	SetPosAbs9(move_assi,&pos);
	
	return 0;			
}	
	


// eof

