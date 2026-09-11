//---------------------------------------------------
//-													-
//-			GESTIONE SEQUENZE DI HOME LAMA			-
//-													-
//---------------------------------------------------

segment("dm_sdram") SUBPROGRAM_DATA LamaProgData;

extern char** msg_testi[];

void AsseinHome(int asse);
void Home_Azzera_Pos_Assi(int asse);
int Seq_Lama(SUBPROGRAM_DATA *subp);


segment("pm_sdram") int	Lama_Sequence(int funct)	{
	static bool in_esecuzione = false;
	if(in_esecuzione) return 1;
	
	in_esecuzione = true;
	
	
	int ret = Subprogram_Start(funct,
		&LamaProgData,
		Seq_Lama,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);
		
	in_esecuzione = false;
	return ret;
}


segment("pm_sdram") int Seq_Lama(SUBPROGRAM_DATA *subp) {

	POS_ASSI_DATA data;
	int		i, m;

	switch (subp->phase)	{

	case 0:
		return Subprogram_GetLine(subp);

	case 701:		// movimento rapido assi XYZABCVWU: ridirezione a programma comune
		subp->phase = 412;
		break;


// --------------------------------------------------------------

	case 702:		// homing su sensore induttivo: ridirezione su comando comune
		subp->phase = 440;
		break;

// --------------------------------------------------------------


	case 703:		// distanza dello zero encoder
		for (i=0; i<HMA; i++) {
			if(!BitTest(Vx[i].Pe,pe_presenza_enc)) continue;	// presenza encoder?
			if(!BitTest(Vx[i].Pe,pe_azz_enc)) continue;	// azzeramento su encoder?

			float tmp = (float)Vx[i].Ezpos * Vx[i].Fix;

			m=sprintf(usb_buf, "\\xze=%.3f\r\n", tmp);
			usb_buf[1] = Vx[i].Sa;
			Write_stringa(usb_buf,m);
		}

		subp->phase = 0;
		break;


// --------------------------------------------------------------


	case 704:{		// recupero distanza da zero encoder

		ClearPosAssiData(&data);
		SetPosAssiData(&data,subp);
		data.function |= XYZABCVW_funct;
		RecuperoPosizioneZeroEncoder(&data,false);
	
		subp->phase = 0;
	break;}


// --------------------------------------------------------------


	case 705:		// assi di rotazione in pos. 0: ridirezione su comando comune
		if(subp->function & F_funct)
			subp->F_value = subp->F_value / 60.0; //La funzione precedente divideva di default per 60...
	
		subp->phase = 442;
		break;


// --------------------------------------------------------------
	case 706:		// homing su zero encoder: ridirezione su comando comune
		if(!(subp->function & F_funct)){
			subp->F_value = 360; //La funzione precedente andava a 360 in default...
			subp->function|=F_funct;
		}
		subp->phase = 441;
		break;
			
// --------------------------------------------------------------

	case 707:		// homing su sensore induttivo solo se orgini non note
		if(status & pos_home){
			subp->phase = 0;
			break;
		}
		// homing su sensore induttivo: ridirezione su comando comune
		subp->phase = 440;
		break;
		
		
	case 708:
		//Azzera posizione di  tutti gli assi
		for (i=0; i<HMA; i++) Home_Azzera_Pos_Assi(i);
		subp->phase = 0;
		break;

			
	case 709:
		//Azzera posizione asse
		if(subp->function & X_funct) Home_Azzera_Pos_Assi(Ax);
		if(subp->function & Y_funct) Home_Azzera_Pos_Assi(Ay);
		if(subp->function & Z_funct) Home_Azzera_Pos_Assi(Az);
		if(subp->function & A_funct) Home_Azzera_Pos_Assi(Aa);
		if(subp->function & B_funct) Home_Azzera_Pos_Assi(Ab);
		if(subp->function & C_funct) Home_Azzera_Pos_Assi(Ac);
		if(subp->function & W_funct) Home_Azzera_Pos_Assi(Aw);
		subp->phase = 0;
		break;
		
	case 710:{
		//Recupero distanza zero encoder per singoli assi
		ClearPosAssiData(&data);
		SetPosAssiData(&data,subp);
		data.function = subp->function & (XYZABCVW_funct|F_funct);
		RecuperoPosizioneZeroEncoder(&data,true);
		
		subp->phase = 0;
		break;}
			
// --------------------------------------------------------------

	case 711:		// lama up
		if(cgd == GD_DIACU && DEFINED_DIACU_CILINDRO_UP) 
			DIACU_CILINDRO_UP;
		else 
			MSPINDLE_04_UP;
		subp->phase = 0;
		break;
		
		
	case 712:		// lama/diacu dw
		if(cgd == GD_DIACU && DEFINED_DIACU_CILINDRO_DW) 
			DIACU_CILINDRO_DW;
		else 
			MSPINDLE_04_DW;
		subp->phase = 0;
		break;
			
			
	case 713:		// check lama up
		Subprogram_LoadTime(subp);
		break;
		
	case 1713:
		if(CHK_MSPINDLE_04_UP) subp->phase = 0;
		if(TimeoutExpired(subp->timeout)) Fault = msg_alm_pneu_lama;
		break;	

		
	case 714:		// check lama dw
		Subprogram_LoadTime(subp);
		break;
		
	case 1714:	
		if(CHK_MSPINDLE_04_DW) subp->phase = 0;
		if(TimeoutExpired(subp->timeout)) Fault = msg_alm_pneu_lama;
		break;	
						
	case 715:		// avvia rotazione lama
		Lama_Avvio();
		subp->phase = 0;
		break;
		
	case 716:		// arresta rotazione lama
		Lama_Arresto();
		subp->phase = 0;
		break;
		
	case 717:		// lama dw se non in home
	
		if(csl == CSL_F1TRM || csl == CSL_F1TRS){
			if(Vx[Ab].Pa & 0x1){
				//Lama su asse B
				if(INS_port & SENS_B) {		// check sensore asse B lama 
					MSPINDLE_04_DW;
					subp->phase = 714;
				}
				else 
					subp->phase = 0;
			}
			else if(Vx[Ac].Pa & 0x1){
				//Lama su asse C
				if(IAV_port & SENS_C) {		// check sensore asse C lama 
					MSPINDLE_04_DW;
					subp->phase = 714;
				}
				else
					subp->phase = 0;
			}
			else
				//Niente lama
				subp->phase = 0;
		}
		//Ne TRS ne TRM
		else{
			if(IAV_port & SENS_C) {		// check sensore asse C lama 
				MSPINDLE_04_DW;
				subp->phase = 714;
			}
			else subp->phase = 0;
		}
		
		break;
					
		case 718:		// assi di rotazione in pos. 0 da emergenza: ridirezione su comando comune
			if(status & pos_home){
				subp->phase = 0;
				break;
			}
			if(subp->function & F_funct)
				subp->F_value = subp->F_value / 60.0; //La funzione precedente divideva di default per 60...
			
			subp->phase = 442;
			break;
		
	case 719:{
		int vel_max = vmf;
		if(subp->function & V_funct) vcf = subp->V_value;
		if(subp->function & S_funct) vel_max = subp->S_value;
		icf = (int) (kfresa * min(1.,vcf/(float)vel_max));
		ANALOGICA_SPINDLE(icf);
		break;}
// --------------------------------------------------------------
							

	default:
		//Gestione comune sottoprogrammi
		if(Subprogram_Common(subp))
			break;
	
		Fault = msg_funz_indisponibile;
		break;
	}
	
	//Gestione del fault
	if(Fault) Subprogram_Fault(subp);

	return Fault;
}	


segment("pm_sdram") int Lama_Off() {

	if(cgd != GD_DIALAMA) return 0;	// non esiste lama

	Lama_Sequence(M_ARRESTO_LAMA);

	return Fault;
}


//--- Dia_ON() ------------------------------


segment("pm_sdram") int Lama_On(void) {

	if(cgd != GD_DIALAMA) return 0;	// non esiste lama
	
	Lama_Sequence(M_AVVIO_LAMA);
	return Fault;
}


segment("pm_sdram") void Lama_ON_OFF(void) {

	if(cgd != GD_DIALAMA) return;	// non esiste lama
	
	if(stato_V_spindle) Lama_Arresto();
	else Lama_Avvio();
}


segment("pm_sdram") int Seq_Lama_GetAbs(SUBPROGRAM_DATA *subp,V9 *pos,int *move_assi) {
	
	int i;
	
	switch (subp->phase)	{
	case 0:
		return Subprogram_GetLine(subp);
	
	case 701:		// muove assi: ridirezione a programma comune
		subp->phase = 412;
		break;


	case 702:		// homing su sensore induttivo
	case 704:		// recupero distanza da zero encoder
	case 705:		// assi di rotazione in pos-> 0
	case 706:		// homing su zero encoder
	case 709: 		// Azzera posizione asse
	case 710: 		// Recupero distanza zero encoder per singoli assi
		
		//ridirezione su comando comune
		subp->phase = 440;
		break;	

	case 708:	//Azzera posizione di tutti gli assi
		for(i=0;i<HMA;i++){
			(&pos->x)[i] = 0;
			*move_assi |= (xmove_c<<i);
		}
		subp->phase = 0;
		break;
		
	case 719:		// movimento rapido asse Z se quota inferiore
		if(subp->function & Z_funct) {
			if(pos->z > subp->Z_value){
				pos->z = subp->Z_value;
				*move_assi |= zmove_c;
			}
		}
		subp->phase = 0;
		break;
		
	default:
		Subprogram_Common_GetAbs(subp,pos,move_assi);
		subp->phase = 0;
		break;
	}
	return 0;
}

segment("pm_sdram") int Sequenza_Lama_GetAbs(int funct){
	return Subprogram_GetAbs(funct,NULL,NULL);
}


// EOF


