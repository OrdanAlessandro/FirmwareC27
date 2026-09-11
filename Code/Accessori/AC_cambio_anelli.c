//---------------------------------------------------
//-													-
//-		GESTIONE SEQUENZE DI CAMBIO ANELLI			-
//-													-
//---------------------------------------------------

segment("dm_sdram") SUBPROGRAM_DATA CaProgData;


// --------------------------------------------------------------

segment("pm_sdram") int	Cambio_Anelli(int funct) {
	
	return Subprogram_Start(funct,
		&CaProgData,
		Seq_Cambio_Anelli,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);
}


segment("pm_sdram") int Seq_Cambio_Anelli(SUBPROGRAM_DATA *subp) {

	int		m,i;
	
	switch (subp->phase)	{
		
		case 0:
			return Subprogram_GetLine(subp);
			
		case 701:		// cil_prelievo_down
			CA_PRELIEVO_DW;
			subp->phase = 0;
			break;

		case 702:		// cil_prelievo_up
			CA_PRELIEVO_UP;
			subp->phase = 0;
			break;

		case 703:		// cil_deposito_down
			CA_DEPOSITO_DW;
			subp->phase = 0;
			break;

		case 704:		// cil_deposito_up
			CA_DEPOSITO_UP;
			subp->phase = 0;
			break;

		case 705:		// carrello indietro (posizione di riposo)
			CA_CARRELLO_IN;
			subp->phase = 0;
			break;
			
		case 706:		// carrello avanti (posizione di lavoro)
			CA_CARRELLO_OUT;
			subp->phase = 0;
			break;

		case 707:		// mano_presa_open:
			CA_MANO_PRESA_OPEN;
			subp->phase = 0;
			break;

		case 708:		// mano_presa_close:
			CA_MANO_PRESA_CLOSE;
			subp->phase = 0;
			break;

		case 709:		// pinza_anelli_open:
			CA_PINZA_ANELLI_OPEN;
			subp->phase = 0;
			break;

		case 710:		// pinza_anelli_close:
			CA_PINZA_ANELLI_CLOSE;
			subp->phase = 0;
			break;		
			
		case 711:		// dia cil dw
			DIACU_CILINDRO_DW;
			subp->phase = 0;
			break;		
			
		case 712:		// dia cil up
			DIACU_CILINDRO_UP;	//Subprogram
			subp->phase = 0;
			break;	
						
		case 721:		// muove assi XYZABC: ridirezione su programma comune
			subp->phase = 412;
			break;
			
		case 722:			// muove assi XYZABC in posizione di scarico/carico
			if(!(status & pos_home)) {
				Fault = msg_non_consentito;
				subp->phase = 0;
				break;
			}
			m = 0;
			if(subp->function & X_funct) {
				m |= xmove_c;
				posX = CA_poslav_X;
			}
			
			if(subp->function & Y_funct) {
				m |= ymove_c;
				posY = CA_poslav_Y;
			}
			
			if(subp->function & Z_funct) {
				m |= zmove_c;
				posZ = CA_poslav_Z;
			}
			
			if(subp->function & A_funct) {
				m |= amove_c;
				posA = CA_poslav_A;
			}
			
			if(subp->function & C_funct) {
				m |= cmove_c;
				posC = CA_poslav_C;
			}

			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			Pos_assi(m);
			
			vxr = subp->save_vxr;
			subp->phase = 0;
			break;
			
					
		case 723:		// muove assi XYZABC in posizione di deposito
			if(!(status & pos_home)) {
				Fault = msg_non_consentito;
				subp->phase = 0;
				break;
			}
			m = 0;
			if(subp->function & X_funct) {
				m |= xmove_c;
				posX = CA_posdep_X;
			}
			
			if(subp->function & Y_funct) {
				m |= ymove_c;
				posY = CA_posdep_Y;
			}
			
			if(subp->function & Z_funct) {
				m |= zmove_c;
				posZ = CA_posdep_Z;
			}
			
			if(subp->function & A_funct) {
				m |= amove_c;
				posA = CA_posdep_A;
			}
			
			if(subp->function & C_funct) {
				m |= cmove_c;
				posC = CA_posdep_C;
			}

			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			Pos_assi(m);
			
			vxr = subp->save_vxr;
			subp->phase = 0;
			break;
	
			
		case 724:		// muove assi XYZABC in posizione di prelievo
			if(!(status & pos_home)) {
				Fault = msg_non_consentito;
				subp->phase = 0;
				break;
			}
			m = 0;
			if(subp->function & X_funct) {
				m |= xmove_c;
				posX = CA_pospre_X;
			}
			
			if(subp->function & Y_funct) {
				m |= ymove_c;
				posY = CA_pospre_Y;
			}
			
			if(subp->function & Z_funct) {
				m |= zmove_c;
				posZ = CA_pospre_Z;
			}
			
			if(subp->function & A_funct) {
				m |= amove_c;
				posA = CA_pospre_A;
			}
			
			if(subp->function & C_funct) {
				m |= cmove_c;
				posC = CA_pospre_C;
			}

			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			Pos_assi(m);
			
			vxr = subp->save_vxr;
			subp->phase = 0;
			break;
			
		case 725:		// homing su sensore induttivo: ridirezione su comando comune
			subp->phase = 440;
			break;		
			
		case 728:
			if(!(status & pos_home)) {
				Fault = msg_non_consentito;
				subp->phase = 0;
				break;
			}
			posZ = CA_poslav_Z-10.0;	// Z in posizione lavoro - 10
			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;
			
			Pos_assi(zmove_c);
			
			vxr = subp->save_vxr;
			subp->phase = 0;
			break;
				
		case 731:		// check mano di presa aperta
			Subprogram_LoadTime(subp);
			break;

		case 1731:		
			if(CA_CHK_MANO_PRESA_OPEN) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_mano_di_presa;		
			break;	
				
		case 732:		// check mano di presa ne aperta ne chiusa
			Subprogram_LoadTime(subp);
			break;

		case 1732:		
			if(CA_CHK_MANO_PRESA_PIENA) subp->phase = 0;
			if(TimeoutExpired(subp->timeout))
				Fault = msg_can_mano_di_presa;		
			break;
			
		case 733:		// check carrello avanti (posizione di lavoro)
			Subprogram_LoadTime(subp);
			break;

		case 1733:
			if(CA_CHK_CARRELLO_OUT) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_carrello;		
			break;
			
		case 734:		// check carrello indietro (posizione di riposo)
			Subprogram_LoadTime(subp);
			break;				
			
		case 1734:
			if(CA_CHK_CARRELLO_IN) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_carrello;	
			break;	
			
		case 735:		// check cilindro prelievo down
			Subprogram_LoadTime(subp);
			break;				
			
		case 1735:
			if(CA_CHK_PRELIEVO_DW) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_prelievo;	
			break;	
			
		case 736:		// check cilindro deposito down
			Subprogram_LoadTime(subp);
			break;				
			
		case 1736:
			if(CA_CHK_DEPOSITO_DW) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_deposito;	
			break;	
			
		case 737:		// check cilindro prelievo up
			Subprogram_LoadTime(subp);
			break;				
			
		case 1737:
			if(CA_CHK_PRELIEVO_UP) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_prelievo;	
			break;	
			
		case 738:		// check cilindro deposito up
			Subprogram_LoadTime(subp);
			break;				
			
		case 1738:
			if(CA_CHK_DEPOSITO_UP) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_can_deposito;	
			break;
			
		case 739:		// check deposito pieno
			if(CA_CHK_DEPOSITO_DW) Fault = msg_can_deposito_pieno;
			subp->phase = 0;	
			break;	
		
		case 740:		// check prelievo vuoto
			if(CA_CHK_PRELIEVO_UP) Fault = msg_can_prelievo_vuoto;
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



segment("pm_sdram") int Cambio_Anelli_Sequence_GetAbs(int funct){
	
	SUBPROGRAM_DATA subp={0};
	V9 pos;
	int move_assi = 0;
	
	//Carica il sottoprogramma
	if(Subprogram_Load(&subp,funct)) return Fault;
	int ret = 0;

	//Attiva esecuzione normale
	subp.esecuzione_attiva = true;

	do{
		switch (subp.phase)	{
		case 0:
			ret = Subprogram_GetLine(&subp);
			break;
						
		case 721:		// muove assi XYZABC: ridirezione su programma comune
			subp.phase = 412;
			break;
			
		case 722:			// muove assi XYZABC in posizione di scarico/carico
			if(subp.function & X_funct) {
				pos.x = CA_poslav_X; 
				move_assi |= xmove_c;
			}
			if(subp.function & Y_funct) {
				pos.y = CA_poslav_Y; 
				move_assi |= ymove_c;
			}
			if(subp.function & Z_funct) {
				pos.z = CA_poslav_Z;
				move_assi |= zmove_c;
			}
			if(subp.function & A_funct) {
				pos.a = CA_poslav_A;
				move_assi |= amove_c;
			}
			if(subp.function & C_funct) {
				pos.c = CA_poslav_C;
				move_assi |= cmove_c;
			}
			subp.phase = 0;
			break;
			
		case 723:		// muove assi XYZABC in posizione di deposito
			if(subp.function & X_funct) {
				pos.x = CA_posdep_X; 
				move_assi |= xmove_c;
			}
			if(subp.function & Y_funct) {
				pos.y = CA_posdep_Y; 
				move_assi |= ymove_c;
			}
			if(subp.function & Z_funct) {
				pos.z = CA_posdep_Z;
				move_assi |= zmove_c;
			}
			if(subp.function & A_funct) {
				pos.a = CA_posdep_A;
				move_assi |= amove_c;
			}
			if(subp.function & C_funct) {
				pos.c = CA_posdep_C;
				move_assi |= cmove_c;
			}
			subp.phase = 0;
			break;
	
		case 724:		// muove assi XYZABC in posizione di prelievo
			if(subp.function & X_funct) {
				pos.x = CA_pospre_X; 
				move_assi |= xmove_c;
			}
			if(subp.function & Y_funct) {
				pos.y = CA_pospre_Y; 
				move_assi |= ymove_c;
			}
			if(subp.function & Z_funct) {
				pos.z = CA_pospre_Z;
				move_assi |= zmove_c;
			}
			if(subp.function & A_funct) {
				pos.a = CA_pospre_A;
				move_assi |= amove_c;
			}
			if(subp.function & C_funct) {
				pos.c = CA_pospre_C;
				move_assi |= cmove_c;
			}
			subp.phase = 0;
			break;
			
		case 725:		// homing su sensore induttivo: ridirezione su comando comune
			subp.phase = 440;
			break;
			
		case 728:
			pos.z = CA_poslav_Z-10.0;
			move_assi |= zmove_c;
			subp.phase = 0;
			break;	
			
		default:
			Subprogram_Common_GetAbs(&subp,&pos,&move_assi);
			subp.phase = 0;
			break;
		}
	}while(ret != 99);

	// aggiorna pos. assolute
	SetPosAbs9(move_assi,&pos);
	
	return 0;
}
	

//eof


