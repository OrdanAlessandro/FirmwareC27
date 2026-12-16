//-------------------------------------------
//-											-
//-				AC_Diamantatrice.c			-
//-											-
//-------------------------------------------
segment("dm_sdram")	int	offset;
segment("dm_sdram")	int	req_pos;



segment("pm_sdram") void DiaMotoreOn(float velocita_rpm,float max_rpm,float tempo_avvio_sec) {
	
	if(!DEFINED_DIA_MOTORE){
		Fault = msg_non_implementato;
		return;
	}
	
	icf = (int) (kfresa * ((float)velocita_rpm)/max_rpm);
	ANALOGICA_SPINDLE(icf);
	Delay(400);
	DIA_MOTORE_ON;
	//Se già accesa, esce
	if(stato_V_spindle) return;
	//Altrimenti aspetta
	stato_V_spindle = 1;
	
	if(tempo_avvio_sec)	Wait_Func(NULL,tempo_avvio_sec*1000);	
}

segment("pm_sdram") void Dia_Motore_On(void) {
	DiaMotoreOn(vcf,vmf,0);
}


segment("pm_sdram") void Dia_Motore_Off(void) {
	if(stato_V_spindle){
		icf = 0;
		ANALOGICA_SPINDLE(icf);
		Delay(400);
	}
	DIA_MOTORE_OFF;
	stato_V_spindle = 0;
}



//---------------------------------------
//-------------------------------------------
//-											-
//-				AC_diacu.c					-
//-			(Diamantatrice cu)				-
//-------------------------------------------
segment("dm_sdram")	int	offset;


//Spegne il gruppo diamantatrice, sia essa CU o LAMA
segment("pm_sdram") void DiacuLama_Off() {
	static bool in_esecuzione = false;
	if(in_esecuzione) return;
	in_esecuzione = true;
	
	Lama_Off();
	Diacu_Off(0);
	
	in_esecuzione = false;
}


//--- Diacu_OFF() -----------------------------
// cmd la salita pneumatica
// spegne motore diamantatrice
// se mode #0 porta asse C=0

segment("pm_sdram") int Diacu_Off(int mode) {
	
	if(!(cgd == GD_DIASTD_C || cgd == GD_DIACU || cgd == GD_DIASTD_A || cgd == GD_DIASTD_B)) return 0;			// non esiste dia

	DIACU_CILINDRO_UP;
	
	Diacu_Arresto();
	
	if(Diacu_Sensore()) return Fault;

	//Se richiesto e home noto ==> posiziona diamantatrice a 0
	if(mode && (status & pos_home)) {
		
		switch(cgd){
		case GD_DIASTD_C:
		case GD_DIACU:
			posC = 0.0;
			Pos_assi(cmove_c);
			break;
		case GD_DIASTD_A:
			posA = 0.0;
			if (Pos_assi(amove_c)) return(Fault);
			break;
		case GD_DIASTD_B:
			posB = 0.0;
			if (Pos_assi(bmove_c)) return(Fault);
			break;
		}
		
	}

	return Fault;
}


//--- Dia_ON() ------------------------------


segment("pm_sdram") void Diacu_On(void) {
	
	Diacu_Avvio();
		
	DIACU_CILINDRO_DW;
}


//--- Diacu_Sensore() -------------------------
// controllo sensore di salita pneumatica
// ritorna 0 se sensore attivo

segment("pm_sdram") int Diacu_Sensore(void) {

	if(!DEFINED_CHK_DIACU_UP) return 0;
	
	int time_start = time_counter;

	do {
		if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_drive | 
						 chk_encoder | 
						 chk_pressione | 
						 chk_user,
						 0)) return Fault;

		if(CHK_DIACU_UP) return 0;

	}while (time_counter-time_start < 5*sec);

	Fault = msg_alm_pneu_dia;
	return Fault;
}


segment("pm_sdram") void Diacu_ON_OFF(void) {

	if(stato_V_spindle)
		Diacu_Arresto();
	else
		Diacu_Avvio();
}



segment("pm_sdram") void Diacu_Arresto(void) {
	if(!cgd) return;
	Dia_Motore_Off();
}


segment("pm_sdram") void Diacu_Avvio(void) {
	if(!cgd) return;
	Dia_Motore_On();
	return;
}

segment("pm_sdram") void Lama_Arresto(void) {
	Diacu_Arresto();
}


segment("pm_sdram") void Lama_Avvio(void) {
	Diacu_Avvio();
}


//--- Diacu_cambio_utensile() ----------------

int	Dia_Sequenza_CU(int funct);

segment("dm_sdram")	int		Dia_deposito;
segment("dm_sdram")	int		Dia_prelievo;

segment("pm_sdram") int Diacu_Cambio_Utensile(int tool) {

	if(nud == tool) return 0;
	if(nud == 96 && tool == 97) offset=1;
	if(nud == 96 && tool == 98) offset=2;
	if(nud == 97 && tool == 96) offset=2;
	if(nud == 97 && tool == 98) offset=1;
	if(nud == 98 && tool == 96) offset=1;
	if(nud == 98 && tool == 97) offset=2;

	if(Diacu_Off(0)) return Fault;	// spegne motore e solleva
	
	Dia_deposito = nud;
	Dia_prelievo = tool;
	
	if(!Dia_Sequenza_CU(M_DIA_CAMBIO_UT))
		nud = nud_R = tool;
		
	SalvaParametri(AREA_PARAMETRI_EXT,false);
	Send_Dia_Cu();
	Send_Iparm(Rrd_diacu, RxTx_cmd);
	
	return Fault;
}


// -----------------------------------------------------------------
// cambio utensile diamantatrice CU

segment("pm_sdram") int Cambio_Ut_Diacu(void) {

	Vc.cmd = UCM_OFF;			// arresta gruppo mandrino
	agg_nro_vettori();

	Load_Turret_ACS();

	if(E_nud != T_value){		// controllo se utensile già in uso

		E_nud = T_value;		// cambia utensile in uso
		
		Sequenza_DiaCU_GetAbs(M_DIA_CAMBIO_UT);

		Vc.auxint = T_value;
		Insert_Vector(change_tool_dia);
	}
	else {
		if(vabs.z != 0.0) {
			Clear_Vettore_Corrente();
			Vc.flag_assi = zmove_c;
			viso.z = Z_value = Vc.zid = 0;
			SetPosAbs(Az,0);
			Insert_Vector(G52);
		}
	}

	Vc.auxint = T_value;
	Insert_Vector(T_turret);

	E_xpo = oxd;				// modifico pos iniziali
	E_ypo = oyd;
	E_xpi = L_xpi + E_xpo;
	E_ypi = L_ypi + E_ypo;

	// associa zpi al valore di preset
	if(T_value == 96) E_preset = pd1;
	if(T_value == 97) E_preset = pd2;
	if(T_value == 98) E_preset = pd3;
	E_zpi = E_preset - zam;
	return 0;
}


//---------------------------------------------------
//-													-
//-		GESTIONE CAMBIO UTENSILE DIAMANTATRICE		-
//-													-
//---------------------------------------------------

segment("dm_sdram") SUBPROGRAM_DATA DiaCuProgData;

extern char** msg_testi[];

segment("pm_sdram") int	Dia_Sequenza_CU(int funct)	{
	
	return Subprogram_Start(funct,
		&DiaCuProgData,
		Seq_Dia_CU,
		chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
		0,0,
		true);
}
		
segment("pm_sdram") int Seq_Dia_CU(SUBPROGRAM_DATA *subp) {

	int		m;
	POS_ASSI_DATA data;

	switch (subp->phase)	{

		case 0:
			return Subprogram_GetLine(subp);

// --------------------------------------------------------------


		case 701:		// movimento rapido assi XYZABC: ridirezione a programma comune
			subp->phase = 412;
			break;


// --------------------------------------------------------------


		case 702:		// movimento rapido assi XYZABC in posizione di sgancio
			if(status & pos_home) {
				ClearPosAssiData(&data);
				data.function = (subp->function & (XYZABCVW_funct|F_funct));
				data.X_value = psx;
				data.Y_value = psy;
				data.Z_value = psz;
				data.A_value = psa;
				data.B_value = psb;
				data.C_value = psc;	
				
				data.F_value = subp->F_value / 60.0;
				
				data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_sensore | chk_user;	
				PosAssi(&data);
			}

			subp->phase = 0;
			break;


// --------------------------------------------------------------


		case 703:		// dia up
			DIACU_CILINDRO_UP;	//Subprogram
			subp->phase = 0;
			break;


		case 704:		// dia down
			DIACU_CILINDRO_DW;
			subp->phase = 0;
			break;


// --------------------------------------------------------------


		case 705:		// pistone di sgancio dentro
			DIACU_SGANCIO;
			subp->phase = 0;
			break;

		case 706:		// pistone di sgancio fuori
			DIACU_AGGANCIO;
			subp->phase = 0;
			break;
			
		case 707:		// check pistone di sgancio dentro
			Subprogram_LoadTime(subp);
			break;
			
		case 1707:	
			if(CHK_DIACU_SGANCIO) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_alm_pneu_dia;
			break;						

		case 708:		// check pistone di sgancio fuori
			Subprogram_LoadTime(subp);
			break;
			
		case 1708:	
			if(CHK_DIACU_AGGANCIO) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_alm_pneu_dia;
			break;			
			
			
// --------------------------------------------------------------
/* Non funziona, va lenta, copiata da FDC
		case 709:{		// homing su zero encoder
			float velocita = 360.;
			if(subp->function & F_funct)
				velocita = subp->F_value;
			AsseinHomeZeroEncoder(Av,velocita,true);
			IntFA= (char*)&GoHome_int;
			subp->phase += 1000;
			break;}


		case 1709:
			if(Vx[Av].Iflag & c_move_in) return 0;
			Home_Azzera_Pos_Assi(Av);
			subp->phase = 0;
			break;
*/
// --------------------------------------------------------------

		case 709:
		case 713:{		// homing su zero encoder
			int i;
			for (i=0; i<HMA; i++) Vx[i].Iflag = 0;
			IntFA= (char*)&GoHome_int;
			Ve = vlh;

			float velocita = 100;
			if(subp->function & F_funct)
				velocita = subp->F_value;
				
			Vx[Av].Vc = vin;
			Vx[Av].Sr = Vx[Av].lim_sup_i;
			Vx[Av].Ve = velocita;
			Vx[Av].Aux = 5;
			Vx[Av].Fadd = (char*)&Ricerca_Sens;
			Vx[Av].Iflag = c_move_in;	
			
			subp->phase += 1000;
			break;}
			
		case 1709:
		case 1713:{
			int i;
			for (i=0; i<HMA; i++) {
				if(Vx[i].Iflag & c_move_in) return 0;
			}

			Home_Azzera_Pos_Assi(Av);
			subp->phase = 0;
			break;}
			
// --------------------------------------------------------------


		case 710:{		// asse V in posizione di sgancio 1
			AzzeraPosAsse(Av);
			
			ClearPosAssiData(&data);
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_sensore | chk_user;
			
			data.function = V_funct|F_funct;
			data.V_value = od1;
			data.rotazione_completa = true;
			data.F_value = 360. * AdjFeed(Av);
			if(subp->function & F_funct) data.F_value = subp->F_value / 60.0;
			
			
			if(!PosAssi(&data))
				nud = nud_R = Dia_prelievo;
			
			subp->phase = 0;
			break;}
			
		case 711:{		// asse V in posizione offset 2
			AzzeraPosAsse(Av);
			
	
			ClearPosAssiData(&data);
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_sensore | chk_user;
			
			data.function = V_funct|F_funct;
			data.V_value = od2;
			if(offset == 2)	data.V_value = od2+od3;
			data.rotazione_completa = true;
			data.F_value = 140. * AdjFeed(Av);
			
			if(subp->function & F_funct) data.F_value = subp->F_value / 60.0;
			
						
			if(!PosAssi(&data))
				nud = nud_R = Dia_prelievo;
			
			subp->phase = 0;
			break;}
			

// --------------------------------------------------------------


		case 712:		// check dia up
			Subprogram_LoadTime(subp);
			break;
			
		case 1712:	
			if(CHK_DIACU_UP) subp->phase = 0;
			if(TimeoutExpired(subp->timeout)) Fault = msg_alm_pneu_dia;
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

segment("pm_sdram") int Sequenza_DiaCU_GetAbs(int funct) {
	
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
		
		case 701:		// muove assi: ridirezione a programma comune
			subp.phase = 412;
			break;
			
		case 702:		// movimento rapido assi XYZABC in posizione di sgancio
			
			if(subp.function & X_funct) {
				pos.x = psx; 
				move_assi |= xmove_c;
			}
			if(subp.function & Y_funct) {
				pos.y = psy; 
				move_assi |= ymove_c;
			}
			if(subp.function & Z_funct) {
				pos.z = psz; 
				move_assi |= zmove_c;
			}
			if(subp.function & A_funct) {
				pos.a = psa; 
				move_assi |= amove_c;
			}
			if(subp.function & B_funct) {
				pos.b = psb; 
				move_assi |= bmove_c;
			}
			if(subp.function & C_funct) {
				pos.c = psc; 
				move_assi |= cmove_c;
			}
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
