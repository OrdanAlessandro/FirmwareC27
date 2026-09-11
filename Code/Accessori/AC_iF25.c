//---------------------------------------------------------
//
//				INTESTATRICE LUXOTTICA F25
//
//---------------------------------------------------------

// --- descrizione LST --------------------------
#define	st_pos_carico		0x0001
#define	st_pos_lavoro		0x0002
#define	st_pedale			0x0004
#define	st_fotoelettrica	0x0008
#define	st_barriera			0x0010
#define st_morsa			0x0020
#define st_lama				0x0040
#define st_pulizia			0x0080
#define st_spindle1			0x0100
#define st_spindle2			0x0200
#define st_spindle3			0x0400
#define st_spindle4			0x0800

segment("dm_sdram") int	LST;// stato del sistema
segment("dm_sdram") int	LSTo;

//---------------------------------------------------------------------


segment("pm_sdram") void Lux_iF25(void) {
	if(csl != CSL_F25) return;
	
	static bool funzione_attiva = false;
	if(funzione_attiva) return;
	funzione_attiva = true;

	if(F25_GET_BARRIERE_INTRUSE) LST |= st_fotoelettrica;
	else LST &= ~st_fotoelettrica;
	
	if(GET_PEDALE) LST |= st_pedale;
	else LST &= ~st_pedale;

	if(F25_GET_BARRIERA_CHIUSA) LST |= st_barriera;
	else if(F25_GET_BARRIERA_APERTA) LST &= ~st_barriera;

	if(F25_CHECK_MORSA_OPEN) LST |= st_morsa;
	else LST &= ~st_morsa;

	if(F25_CHECK_ARIA_ON) LST |= st_pulizia;
	else LST &= ~st_pulizia;

	if(CHK_MSPINDLE_01_DW) LST |= st_spindle1;
	else LST &= ~st_spindle1;
	if(CHK_MSPINDLE_02_DW) LST |= st_spindle2;
	else LST &= ~st_spindle2;
	if(CHK_MSPINDLE_03_DW) LST |= st_spindle3;
	else LST &= ~st_spindle3;
	if(CHK_MSPINDLE_04_DW) LST |= st_spindle4;
	else LST &= ~st_spindle4;


// --- verifica richieste esterne

	if (Lreq) {
		int	Spindle = 0;
		
		switch(Lreq){
		case 21:	//rq_apre_barriera
			F25_BARRIERA_OPEN;
			break;
		case 22:	//rq_chiude_barriera
			F25_BARRIERA_CLOSE;
			break;
		case 23:	//rq_morsa
			F25_MORSA_TOGGLE;
			break;
		case 24:	//rq_apre_morsa
			F25_MORSA_OPEN;
			break;
		case 25:	//rq_chiude_morsa
			F25_MORSA_CLOSE;
			break;
		case 26:	//rq_pulizia
			F25_ARIA_TOGGLE;
			break;
		case 27:	//rq_apre_pulizia
			F25_ARIA_ON;
			break;
		case 28:	//q_chiude_pulizia
			F25_ARIA_OFF;
			break;
		
		case 29:	//rq_spindle1
			if (LST & st_spindle1) Spindle = 0;
			else Spindle = 1;
			goto aa01;
		case 30:	//rq_spindle2
			if (LST & st_spindle2) Spindle = 0;
			else Spindle = 2;
			goto aa01;
		case 31:	//rq_spindle3
			if (LST & st_spindle3) Spindle = 0;
			else Spindle = 3;
			goto aa01;
		case 32:	//rq_spindle4
			if (LST & st_spindle4) Spindle = 0;
			else Spindle = 4;
	aa01:	Set_Pneu_Spindle(Spindle);
			if (Spindle) ntc = Spindle;	// agg. ntc per quadro pos
			Vx2[Az].Opos = -10000;		// annulla old pos
			break;

		case 33:	//rq_luce_bianca_on
			F25_SEMAFORO_ON;
			break;
		case 34:	//rq_luce_bianca_off
			F25_SEMAFORO_OFF;
			break;
		}
		Lreq = 0;
	}
		
	if (LST != LSTo) {				// variazione di stato
		LSTo = LST;
		Send_Iparm(LSTo, RxTx_lst);
	}
	
	funzione_attiva = false;
}


// -----------------------------------------------------------
// esegue la sequenza di carico
// ret = 0 ok
// ret = 1 problemi vari
// ret = 2 problema timeout
// ret = 3 pausa

segment("pm_sdram") int Lux_iF25_Carico(void) {
	int	err, ret, flag_intrusione, Nfase;
	int	svtime;			// timer di servizio
	Nfase = flag_intrusione = 0;

	status |= stato_load;

	while (1) {
		
		//Imposto stato di attesa	
		if(Check_Allarmi(chk_emergenza |
						 chk_drive |
						 chk_user,
						 0)) {
			request = rq_emergenza;
			ret = 1;
			break;
		}
	
		//Se c'è una richiesta pendente e la devo gestire
		if(sw_request){
			switch(sw_request){
			case srq_cmd_idle_status:
			case srq_cmd_null_status:
			case srq_cmd_start:
			case srq_cmd_start_procedure:
			case srq_cmd_jog:
			case srq_cmd_stop:
			case srq_cmd_stop_as_is:
			case srq_cmd_gohome:
			case srq_cmd_check_tool:
			case srq_cmd_preset_tool:
			case srq_cmd_load_iso:
				//Passa la gestione al programma chiamante
				ret = 0;
				goto exit;
			
			case srq_cmd_pause:
			case srq_cmd_continue:
				sw_result=1;
				sw_request=srq_null;
				break;
			}	
		}
	
		if (request == rqhome){
			ret = 1;
			break;
		}
		if (request == rq_pause){
			ret = 3;
			break;
		}
		

		switch (Nfase) {
		case 0:
			//Chiusura barriera
			if (LST & st_barriera) Nfase = 1;			// controllo barriera chiusa

			else {

				if (!(LST & st_fotoelettrica))  {		// check fotoelettrica
					F25_BARRIERA_CLOSE;			// chiude barriera
					svtime = time_counter + 10*sec;		// start timeout 10 sec
					Nfase++;
				}
			}
			break;

		case 1:
			//Posizionamento assi
			if (!(LST & st_barriera)) {					// controllo barriera chiusa
				if (svtime < time_counter) { 			// timeout??
					ret = 2;
					goto exit;
				}
				break;
			}

			// muovo assi AB in posizione di carico
			F25_ARIA_ON;
			posY = Ypc;
			posZ = Zpc;
			posA = Apc;
			posB = Bpc;
			err = Pos_assi(ymove_c |zmove_c | amove_c | bmove_c);
			F25_ARIA_OFF;
			if (err) { ret = err; goto exit; }

			F25_BARRIERA_OPEN;						// apre barriera
			svtime = time_counter + 10*sec;				// start timeout 10 sec
			Nfase++;
			break;

		case 2:
			//Attesa barriera aperta
			if (LST & st_barriera) {					// attesa barriera aperta
				if (svtime < time_counter) { 			// timeout??
					ret = 2;
					goto exit;
				}
				break;
			}
			else {
				Nfase++;
				F25_SEMAFORO_ON;
			}
			break;

		case 3:
			//Attesa apertura morsa
			if (!flag_intrusione) {
				if (LST & st_fotoelettrica) flag_intrusione++;
			}

			if (LST & st_pedale) {						// attesa pedale down
				F25_MORSA_OPEN;						// apre morsa
				Nfase++;
			}
			break;

		case 4:
			//Attesa chiusura morsa
			if (!flag_intrusione) {
				if (LST & st_fotoelettrica) flag_intrusione++;
			}

			if (!(LST & st_pedale)) {					// attesa pedale up
				F25_MORSA_CLOSE;					// chiude morsa dx
				Nfase++;
			}
			break;

		case 5:
			//Attesa uscita da barriera fotoelettriche
			if (flag_intrusione) {
				if (!(LST & st_fotoelettrica)) {		// se fotoelettrica disattiva
					if (!(LST & st_pedale)) {			// se pedale up
						svtime = time_counter + 500*msec;// start timeout 500 msec
						Nfase++;
					}
				}
			}

			if (LST & st_pedale) {						// se il pedale è tornato giù
				F25_BARRIERA_OPEN;					// riapre barriera
				if (!(LST & st_barriera)) {				// se barriera aperta
					F25_MORSA_OPEN;					// apre morsa
				}
			}
			else 
				F25_MORSA_CLOSE;					// chiude morsa dx

			if (!flag_intrusione) {
				if (LST & st_fotoelettrica) flag_intrusione++;
			}
			break;

		case 6:
			//Attesa chiusura porta
			if (svtime < time_counter) { 				// timeout??
				F25_BARRIERA_CLOSE;				// chiude barriera
				Nfase++;
			}
			break;	
			
		case 7:
			if (LST & st_fotoelettrica) {				// se fotoelettrica attiva
				F25_BARRIERA_OPEN;					// riapre barriera
				Nfase = 5;
			}
			else {
				if (LST & st_barriera) {
					F25_SEMAFORO_OFF;
					ret = 0;							// fine servizio
					goto exit;
				}
			}
			break;
		}
	}

exit:
	status &= ~stato_load;
	F25_SEMAFORO_OFF;
	return(ret);
}


