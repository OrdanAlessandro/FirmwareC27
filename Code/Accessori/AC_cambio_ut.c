

//---------------------------------------------------
//-													-
//-				CAMBIO UTENSILE						-
//-													-
//---------------------------------------------------

segment("dm_sdram")	int		Mag_torre_deposito;
segment("dm_sdram")	int		Mag_torre_prelievo;

//---------------------------------------------------
//-													-
//-				CAMBIO UTENSILE	RAPIDO				-
//-													-
//---------------------------------------------------

int	CU_Fast_Change(int torre);

segment("pm_sdram") int	CU_cambio_utensile(int torre) {

	if(sdc) {						// se vi e' presenza cono
		if(ntc	== torre) return 0; // torretta	corrente = torretta richiesta?
		CU_Fast_Change(torre);
		return Fault;
	}

	CU_prelievo_utensile(torre);
	return Fault;
}


//---------------------------------------------------


segment("pm_sdram") int	CU_Fast_Change(int torre) {

	if(!sdc)						return(Fault=msg_cono_non_inserito);
	if(Mag_Utensili[ntc].stato) 	return(Fault=msg_torretta_occupata);
    if(!Mag_Utensili[torre].stato)	return(Fault=msg_torretta_vuota);

	Gruppo_Mandrino(GM_ARRESTO_ACS);

	Mag_dep	= 1;						// per deposito
	Mag_torre_deposito = ntc;
	Mag_torre_prelievo = torre;
	
	if(!Cambio_Utensile(M_CAMBIO_UT)){
		sdc=1;
		ntc = torre;								// torretta corrente
		Mag_Utensili[Mag_torre_deposito].stato = 1;	// torretta deposito piena
		Mag_Utensili[Mag_torre_prelievo].stato = 0;	// torretta prelievvo vuota
	}
	CU_Aggiorna_Dati_Mag(Mag_torre_deposito, 0);
	CU_Aggiorna_Dati_Mag(Mag_torre_prelievo, 1);
	return Fault;
}


//---------------------------------------------------
//-													-
//-				DEPOSITO UTENSILE					-
//-													-
//---------------------------------------------------
int	Cambio_Utensile(int funct);

segment("pm_sdram") int	CU_deposito_utensile(int torre)	{

	if(!sdc) 						return(Fault=msg_cono_non_inserito);
	if(Mag_Utensili[torre].stato)	return(Fault=msg_torretta_occupata); 

	Gruppo_Mandrino(GM_ARRESTO_ACS);

	Mag_dep	= 1;						// per deposito
	Mag_torre_deposito = torre;
	
	if(!Cambio_Utensile(M_DEPOSITO_UT)){
		sdc = 0;						// assenza cono
		Mag_Utensili[torre].stato = 1;	// torretta piena
	}
	CU_Aggiorna_Dati_Mag(torre, 1);
	
	return Fault;
}


//---------------------------------------------------
//-													-
//-				PRELIEVO UTENSILE					-
//-													-
//---------------------------------------------------

segment("pm_sdram") int	CU_prelievo_utensile(int torre)	{

	if(sdc) 						return(Fault=msg_cono_gia_inserito);
    if(!Mag_Utensili[torre].stato)	return(Fault=msg_torretta_vuota);

	Gruppo_Mandrino(GM_ARRESTO_ACS);
	
	Mag_dep	= 0;
	Mag_torre_prelievo = torre;
	
	if(!Cambio_Utensile(M_PRELIEVO_UT)){
		sdc = 1;						// presenza cono
		ntc = torre;					// torretta corrente
		Mag_Utensili[torre].stato = 0;	// torretta vuota
	}
	CU_Aggiorna_Dati_Mag(torre, 1);

	return Fault;
}


//---------------------------------------------------
//-													-
//-				PRESET SINGOLO UTENSILE				-
//-													-
//---------------------------------------------------

segment("pm_sdram") int	CU_Preset(void) {
	//Per evitare che il volantino cambi la torretta con volantino mentre scarica l'utensile corrente
	int save_nts = nts;
	
	//Se non c'è il cono o deve cambiarlo, controlla la torretta di prelievo e non faccio nulla se la posizione è vuota!
	if((!sdc || ntc != save_nts) && !Mag_Utensili[save_nts].stato) {
		Fault_s =msg_torretta_vuota;
		return(Fault_s);
	}
	
	if(sdc) {
		//Se cono presente
		if(ntc	!= save_nts)	{
			if(CU_deposito_utensile(ntc)) return Fault;// deposita
		}
		else goto cp01;
	}
	if(CU_prelievo_utensile(save_nts)) return Fault;		// preleva

cp01:
	CU_preset_utensile(save_nts,NULL);  			// presetta
	return Fault;
}


//---------------------------------------------------
//-													-
//-				PRESET UTENSILE						-
//-													-
//---------------------------------------------------

segment("pm_sdram") int	CU_preset_utensile(int torre,float *opt_preset) {
	
	//se opt_preset è settato ==> M709 non aggiorna il CU ma setta opt_preset

	if(!sdc) return(Fault=msg_cono_non_inserito);

	if(Gruppo_Mandrino(GM_ARRESTO_ACS)) return Fault;

	Mag_torre_prelievo = torre;

	Controllo_Utensile(M_PRESET_UT,opt_preset);
	
	return Fault;
}


//---------------------------------------------------
//-													-
//-			PRESET DI TUTTI	GLI UTENSILI			-
//-													-
//---------------------------------------------------
segment("pm_sdram") int	CU_Preset_All(void) {
	DiacuLama_Off();

	int save_torre = -1;
	if(sdc) {											// se vi e' presenza cono
		save_torre = ntc;								// salva il nro	della torretta corrente
		if(CU_preset_utensile(save_torre,NULL)) return Fault;		// presetta il cono montato
		if(CU_deposito_utensile(save_torre)) return Fault;	// e deposita
	}

	int torretta;
	for (torretta=1; torretta<=nmt; torretta++) {
		if(!Mag_Utensili[torretta].stato) continue;			// se la torretta e' vuota
		if(torretta	== save_torre) continue;				// se e' gia' stata presettata
		
		if(sdc && CU_deposito_utensile(ntc)) return Fault;	// e deposita
		if(CU_prelievo_utensile(torretta)) return Fault;	// preleva
		if(CU_preset_utensile(torretta,NULL)) return Fault;		// presetta
	}

	return 0;
}


// ---------------------------------------------------


segment("pm_sdram") int	CU_Jog_Function(int req) {

	switch (req) {

		case rq_clamp:
		
			if(!(acu & acu_disabilita_check_sgancio)){
				//Prima di effettuare l'aggancio/sgancio verifica se selettore in settings e porta aperta
				if(!(Alarms & Alm_selettore)){
					Fault_s = msg_selettore_normal;
					break;
				}
				/*
				Potenzialmente utile, ma pensa ai disgraziati con il magnete bypassato!
				if(!GetPortaAperta()){
					break;	
				}
				*/
			}
			
			if(CHK_SET_CLAMP_ON){
				//Clamp+Clean ON ==> Rilascio in corso
				//Il toggle effettua aggancio
				CU_SET_CLEAN_OFF;
				Delay_Msec(300);
				CU_SET_CLAMP_OFF;
			}
			else{
				//Clamp+Clean OFF ==> Aggancio in corso
				//Il toggle effettua rilascio
				CU_SET_CLAMP_ON;
				Delay_Msec(300);
				CU_SET_CLEAN_ON;
			}
			break;

		case rq_load:
			CU_prelievo_utensile(ntc);
			break;

		case rq_unload:
			CU_deposito_utensile(ntc);
			break;

		case rq_change:{
			int save_nts = nts;
			if(CU_deposito_utensile(ntc)) break;
			nts = save_nts;
			CU_prelievo_utensile(nts);
			break;}

		case rq_preset_cu:
			CU_Preset();
			break;

		case rq_preset_cu_all:
			CU_Preset_All();
			break;

		case rq_move_mag:
			Mag_dep = 1;
			if(CU_GET_MAG_IN) Muovi_Magazzino(M_APRE_MAGUT,true);
			else Muovi_Magazzino(M_CHIUDE_MAGUT,true);
			break;
	}

	return Fault;
}


//---------------------------------------------------


segment("pm_sdram") void CU_Aggiorna_Dati_Mag(int torre, int flash) {

	sdc_R =	sdc;
	ntc_R =	ntc;
	Mag_Utensili_R[torre] =	Mag_Utensili[torre];

	if(flash) SalvaParametri(AREA_PARAMETRI_EXT,false);
	
	Send_Iparm(sdc,	RxTx_sdc);
	Send_Iparm(ntc,	RxTx_ntc);
	Send_Mag(torre);
	Send_Iparm(Rrd_pcu, RxTx_cmd);
	req_agg_display++;
}


//---------------------------------------------------
//-													-
//-		GESTIONE SEQUENZE DI CAMBIO UTENSILE		-
//-													-
//---------------------------------------------------

SUBPROGRAM_DATA CuProgData;
SUBPROGRAM_DATA MagProgData;

int Seq_Cambio_Utensile(SUBPROGRAM_DATA *subp);

segment("pm_sdram") int	Controllo_Utensile(int funct,float *opt_preset)	{
	
	CuProgData.iparam = (int)opt_preset;
	
	return Subprogram_Start(funct,
		&CuProgData,
		Seq_Cambio_Utensile,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);
}

segment("pm_sdram") int	Cambio_Utensile(int funct)	{
	
	CuProgData.iparam = 0;
	
	return Subprogram_Start(funct,
		&CuProgData,
		Seq_Cambio_Utensile,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);
}



/*
Comandi sottoprogramma Sequenza Cambio utensile (e preset):

M701: 	Movimento rapido assi
M702:	Muove Z in posizione di deposito [F]
M703:	Muove Z in posizione di prelievo [F]
M704:	Muove Z in	posizione svincolo [F]
M705:	Muove XY in pos. torretta x deposito [F]
M706:	Muove XY in pos. torretta x prelievo [F]
M707:	Muove XY in pos. di svincolo x deposito [F]
M708:	Muove XY in pos. di svincolo x prelievo [F]
M709:	Preset utensile
M710:	Diamantatrice in posizione verticale (homing V + posizione verticale)
M711:	Clamp & Clean ON
M712:	Clamp & Clean OFF
M713:	Reset cilindri mag
M714	Apertura magazzino
M715:	Attesa magazzino aperto
M716:	Chiusura magazzino
M717:	Attesa magazzino chiuso
M718:	Attesa arresto mandrino
M719:	Posizione assi in posizione di svincolo per deposito controllando quale asse muovere prima
M720:	Apre copertura
M721:	Chiude copertura
M722:	Deposito utensile e aggiorna magazzino
M723:	Prelievo utensile e aggiorna magazzino
M724:	Muove alla posizione del preset utensile contemplando offset torretta
M725:	Set condition_code se modalità CheckUtensile

******* PRESET ANGOLO LAMA IML
M750:	Muove alla posizione XYZ di preset+offset XYZ
M751:	Misura angolo fascio: X=distanza secondo punto di ricerca
M752:	Misura offset XY: Y=massima distanza ricerca
M753:	Misura angolo lama

*/


segment("pm_sdram") int Seq_Cambio_Utensile(SUBPROGRAM_DATA *subp) {

	int		m;
	POS_ASSI_DATA data;

	if(!Subprogram_External(subp,Seq_Cambio_Utensile))
	switch (subp->phase) {
		
	case 0:
		return Subprogram_GetLine(subp);
		
	case 701:		// muove assi: ridirezione su programma comune
		subp->phase = 412;
		break;
			
	case 702:
	case 703:
	case 704:
	case 705:
	case 706:
	case 707:
	case 708:{
		
		
		ClearPosAssiData(&data);
		data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_sensore | chk_user;

		if(subp->function & F_funct){
			data.F_value = subp->F_value / 60.0;
			data.function |= F_funct;
		}
		
		switch (subp->phase) {
		case 702:		// Z in	posizione di deposito
			data.Z_value = zdp;
			data.function |= Z_funct;
			break;	
					
		case 703:		// Z in	posizione prelievo
			data.Z_value = zdp;
			data.function |= Z_funct;
			break;			
			
		case 704:		// Z in	posizione svincolo
			data.Z_value = zsv;	
			data.function |= Z_funct;
			break;	
			
		case 705:		// XY in pos. torretta x deposito
			data.X_value = Mag_Utensili[Mag_torre_deposito].Xpos;
			data.Y_value = Mag_Utensili[Mag_torre_deposito].Ypos;
			data.function |= X_funct|Y_funct;
			break;	
			
		case 706:		// XY in pos. torretta x prelievo
			data.X_value = Mag_Utensili[Mag_torre_prelievo].Xpos;
			data.Y_value = Mag_Utensili[Mag_torre_prelievo].Ypos;
			data.function |= X_funct|Y_funct;
			break;	
			
		case 707:		// XY in pos. di svincolo x deposito
			data.X_value = Mag_Utensili[Mag_torre_deposito].Xpos + Mag_Utensili[Mag_torre_deposito].dxs;
			data.Y_value = Mag_Utensili[Mag_torre_deposito].Ypos + Mag_Utensili[Mag_torre_deposito].dys;
			data.function |= X_funct|Y_funct;
			break;	
			
		case 708:		// XY in pos. di svincolo x prelievo
			data.X_value = Mag_Utensili[Mag_torre_prelievo].Xpos + Mag_Utensili[Mag_torre_prelievo].dxs;
			data.Y_value = Mag_Utensili[Mag_torre_prelievo].Ypos + Mag_Utensili[Mag_torre_prelievo].dys;
			data.function |= X_funct|Y_funct;
			break;
		}
		

		PosAssi(&data);
			subp->phase = 0;
			break;
	}	
						
		case 709:		// preset
			if(!Preset_Utensile(xsp, ysp)) {
				float *opt_preset = (float*)subp->iparam;
				if(opt_preset)
					*opt_preset = dzs;
				else{
					Mag_Utensili[Mag_torre_prelievo].preset = dzs;
					
					if((subp->function & I_funct)==0 || subp->I_value==1)
						//Ripristina integrità utensile al primo preset
						Mag_Utensili[Mag_torre_prelievo].integro = 0;
					
					CU_Aggiorna_Dati_Mag(Mag_torre_prelievo, 1);
				}
				subp->phase = 0;
			}
			break;
			
		case 710:		//Diamantatrice in posizione verticale
			// homing su zero encoder
			AsseinHomeZeroEncoder(Av,360,true);
			IntFA= (char*)&GoHome_int;
			subp->phase += 1000;
			break;

		case 1710:
			if(Vx[Av].Iflag & c_move_in) return 0;
			Vx[Av].Iflag = 0;		// azzera flag interrup
			AzzeraPosAsse(Av);

			posV = od1+psc;
			
			subp->save_vxr = vxr;
			vxr = 360. * AdjFeed(Av);
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			Pos_assi(vmove_c);
			vxr = subp->save_vxr;
			
			subp->phase = 0;
			break;
			
		//Clamp & Clean ON: aggiunto parametro opzionale D=tempo di ritardo in ms tra
		//lo sblocco della margherita e l'accensione della pulizia cono
		case 711:
			CU_SET_CLAMP_ON;
			if(!Subprogram_LoadTimeOptional(subp)){
				CU_SET_CLEAN_ON;
				subp->phase = 0;
			}
			break;
		case 1711:
			if(ValidTimeoutExpired(subp->timeout)){
				CU_SET_CLEAN_ON;
				subp->phase = 0;
			}
			break;
			
		//Clamp & Clean OFF: aggiunto parametro opzionale D=tempo di ritardo in ms tra
		//lo spegnimento della pulizia cono e l'aggancio della margherita
		case 712:
			CU_SET_CLEAN_OFF;
			if(!Subprogram_LoadTimeOptional(subp)){
				CU_SET_CLAMP_OFF;
				subp->phase = 0;
			}
			break;
		case 1712:
			if(ValidTimeoutExpired(subp->timeout)){
				CU_SET_CLAMP_OFF;
				subp->phase = 0;
			}
			break;
			
		case 713:	// reset cilindri mag
			CU_RESET_MAG_IN;
			CU_RESET_MAG_OUT;
			subp->phase = 0;
			break;
					
		case 714:	// apertura mag
			CU_SET_MAG_OUT;	
			subp->phase = 0;
			break;
			
		case 715:	// check mag aperto
			Subprogram_LoadTime(subp);
			break;
			
		case 1715:	
			if(CU_GET_MAG_OUT) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_problemi_mag_ut;	
			break;

		case 716:	// chiusura mag
			CU_SET_MAG_IN;
			subp->phase = 0;
			break;
						
		case 717:	// check mag chiuso
			Subprogram_LoadTime(subp);
			break;
			
		case 1717:	
			if(CU_GET_MAG_IN) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_problemi_mag_ut;	
			break;	
					
		case 718:	// attesa mandrino
			Subprogram_LoadTime(subp);
			break;				
			
		case 1718:
			if(CHK_RPM0) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_mandrino_acceso;		
			break;	
		case 719:
			//Posizione assi in posizione di svincolo per deposito controllando quale asse muovere prima
			posX = Mag_Utensili[Mag_torre_deposito].Xpos + Mag_Utensili[Mag_torre_deposito].dxs;
			posY = Mag_Utensili[Mag_torre_deposito].Ypos + Mag_Utensili[Mag_torre_deposito].dys;

			if(Vx[Ay].Cpos * Vx[Ay].Fix > posY){
				//Prima Y poi X
				Pos_assi(ymove_c);
				Pos_assi(xmove_c);
			}
			else
				Pos_assi(xmove_c | ymove_c);
				
			subp->phase = 0;
			break;	
			
		case 720:	// apre copertura
			CU_SET_COVER_OPEN;
			subp->phase = 0;
			break;
			
		case 721:	// chiude copertura
			CU_SET_COVER_CLOSE;
			subp->phase = 0;
			break;
			
	case 722:{
			//Deposito utensile e aggiorna magazzino
			CU_SET_CLAMP_ON;
		int delay = 300;
		//Effettua di default un delay di 300ms, a meno che non venga messo forzatamente a 0 o ad altro valore
		if(subp->function & D_funct) delay = subp->D_value;
		
		if(delay==0){
				CU_SET_CLEAN_ON;
				//Stato del cono non presente
				sdc = 0;					
				Mag_Utensili[Mag_torre_deposito].stato = 1;
				subp->phase = 0;
			}
		else{
			SetTimeout(subp->timeout,delay * msec);
			subp->phase+=1000;
		}
		break;}
		case 1722:
			if(ValidTimeoutExpired(subp->timeout)){
				CU_SET_CLEAN_ON;
				//Stato del cono non presente
				sdc = 0;					
				Mag_Utensili[Mag_torre_deposito].stato = 1;
				subp->phase = 0;
			}
			break;
			
		case 723:
			//Prelievo utensile e aggiorna magazzino
			CU_SET_CLEAN_OFF;
			if(!Subprogram_LoadTimeOptional(subp)){
				CU_SET_CLAMP_OFF;
				// presenza cono
				sdc = 1;
				// torretta corrente
				ntc = Mag_torre_prelievo;	
				// torretta vuota
				Mag_Utensili[Mag_torre_prelievo].stato = 0;		
				subp->phase = 0;
			}
			break;
		case 1723:
			if(ValidTimeoutExpired(subp->timeout)){
				CU_SET_CLAMP_OFF;
				// presenza cono
				sdc = 1;
				// torretta corrente
				ntc = Mag_torre_prelievo;	
				// torretta vuota
				Mag_Utensili[Mag_torre_prelievo].stato = 0;		
				subp->phase = 0;
			}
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
	


segment("pm_sdram") int	Seq_Cambio_Utensile_GetAbs(int funct, int tdeposito, int tprelievo){
	
	SUBPROGRAM_DATA subp={0};
	V9 pos;
	int move_assi = 0;
	
	//Carica il sottoprogramma
	if(Subprogram_Load(&subp,funct)) return Fault;
	int ret = 0;

	//Attiva esecuzione normale
	subp.esecuzione_attiva = true;
	
	do{
		if(!Subprogram_External_GetAbs(&subp,&pos,&move_assi,NULL))
		switch (subp.phase)	{
		case 0:
			ret = Subprogram_GetLine(&subp);
			break;
		
		case 701:		// muove assi: ridirezione su programma comune
			subp.phase = 412;
			break;
			
		case 702:		// Z in	posizione di deposito
			pos.z = zdp;
			move_assi |= zmove_c;			
			subp.phase = 0;
			break;	
				
		case 703:		// Z in	posizione prelievo
			pos.z = zdp;	
			move_assi |= zmove_c;
			subp.phase = 0;
			break;			
		
		case 704:		// Z in	posizione svincolo
			pos.z = zsv;
			move_assi |= zmove_c;	
			subp.phase = 0;
			break;	
		
		case 705:		// XY in pos. torretta x deposito
			pos.x = Mag_Utensili[tdeposito].Xpos;
			move_assi |= xmove_c;
			pos.y = Mag_Utensili[tdeposito].Ypos;
			move_assi |= ymove_c;
			subp.phase = 0;
			break;	
		
		case 706:		// XY in pos. torretta x prelievo
			pos.x = Mag_Utensili[tprelievo].Xpos;
			move_assi |= xmove_c;
			pos.y = Mag_Utensili[tprelievo].Ypos;
			move_assi |= ymove_c;
			subp.phase = 0;
			break;	
		
		case 707:		// XY in pos. di svincolo x deposito
			pos.x = Mag_Utensili[tdeposito].Xpos + Mag_Utensili[tdeposito].dxs;
			move_assi |= xmove_c;
			pos.y = Mag_Utensili[tdeposito].Ypos + Mag_Utensili[tdeposito].dys;
			move_assi |= ymove_c;
			subp.phase = 0;
			break;	
		
		case 708:		// XY in pos. di svincolo x prelievo
			pos.x = Mag_Utensili[tprelievo].Xpos + Mag_Utensili[tprelievo].dxs;
			move_assi |= xmove_c;
			pos.y = Mag_Utensili[tprelievo].Ypos + Mag_Utensili[tprelievo].dys;
			move_assi |= ymove_c;
			subp.phase = 0;
			break;
			
		default:
			Subprogram_Common_GetAbs(&subp,&pos,&move_assi);
			subp.phase = 0;
			break;
		}
	}while(ret != 99);
	
	// aggiorna pos. assolute dopo il cambio utensile
	SetPosAbs9(move_assi,&pos);

	return 0;
}
	
//---------------------------------------------------
//-													-
//-		GESTIONE SEQUENZE DI MOVIMENTO MAGAZZINO	-
//-													-
//---------------------------------------------------

segment("pm_sdram") int	Muovi_Magazzino(int funct, bool bloccante)	{
	return Subprogram_Start(funct,
		&MagProgData,
		Seq_Muovi_Mag,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		bloccante);
}


// --------------------------------------------------------------


segment("pm_sdram") int Seq_Muovi_Mag(SUBPROGRAM_DATA *subp) {

	int		m;
	float	yp, zp;
	
	if(!Subprogram_External(subp,Seq_Muovi_Mag))
	switch (subp->phase)	{
		
		case 0:
			return Subprogram_GetLine(subp);

		case 701:	// pausa di apertura mag
			if(!(subp->function & D_funct)) Fault = msg_manca_timeout;
			
			subp->elapsed_time = time_counter - subp->elapsed_time;
			if(subp->elapsed_time > subp->D_value * msec) subp->phase = 0;
			else {
				SetTimeout(subp->timeout,(subp->D_value * msec - subp->elapsed_time));		
				subp->phase = 1700;
			}
			break;
										
		case 713:	// reset cilindri mag
			CU_RESET_MAG_IN;
			CU_RESET_MAG_OUT;
			subp->elapsed_time = time_counter;
			subp->phase = 0;
			break;
		
		case 714:	// apre mag
			CU_SET_MAG_OUT;				
			subp->phase = 0;
			break;
			
		case 715:	// check mag aperto
			Subprogram_LoadTime(subp);
			break;
			
		case 1715:
			if(CU_GET_MAG_OUT) subp->phase = 0;

			if(TimeoutExpired(subp->timeout))
				Fault = msg_problemi_mag_ut;	
			break;

		case 716:	// chiude mag
			CU_SET_MAG_IN;
			subp->phase = 0;
			break;
						
		case 717:	// check mag chiuso
			Subprogram_LoadTime(subp);
			break;
			
		case 1717:	
			if(CU_GET_MAG_IN) subp->phase = 0;
			
			if(TimeoutExpired(subp->timeout))
				Fault = msg_problemi_mag_ut;	
			break;	
					
		case 718:	// apre copertura
			CU_SET_COVER_OPEN;
			subp->phase = 0;
			break;
			
		case 719:	// chiude copertura
			CU_SET_COVER_CLOSE;
			subp->phase = 0;
			break;			
		case 725:		// controllo collisioni
			if(!Mag_dep) {
				zp = (float)Vx[Az].Cpos	* Vx[Az].Fix;
				if((zp > zsv) && (fabs(zp - zsv) > 0.1)) return 0;
			}
			else {
				yp = (float)Vx[Ay].Cpos	* Vx[Ay].Fix;
				if(yp > (Mag_Utensili[Mag_torre_deposito].Ypos + Mag_Utensili[Mag_torre_deposito].dys)) {
					if(fabs(yp - (Mag_Utensili[Mag_torre_deposito].Ypos + Mag_Utensili[Mag_torre_deposito].dys)) > 0.5) return 0;
				}
			}
			subp->phase = 0;
			break;	
			
		case 726:		// muove assi: ridirezione su programma comune
			subp->phase = 412;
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


