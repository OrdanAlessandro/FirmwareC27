segment("dm_sdram") SUBPROGRAM_DATA M200ProgData[NUM_PROG_M200];
segment("dm_sdram") SOTTOPROGRAMMA M200Iso;
segment("dm_sdram") SUBPROGRAM_DATA M200IsoProgData;
segment("dm_sdram") SUBPROGRAM_DATA IdleProgData1;
segment("dm_sdram") SUBPROGRAM_DATA IdleProgData2;

segment("pm_sdram") int	M200_Sequence(int funct, SUBP_AUX_DATA* data) {
	int i = funct - M_ISO_M200;
	return Subprogram_Start(funct,
		&M200ProgData[i],
		Seq_M200,
		chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_pressione | chk_user,
		0, data,
		true);
}

/*
Comandi sottoprogrammi M200:

M701: 	Movimento rapido assi
M702:	Recupero posizione assi da lettura encoder
M703:	Disabilita segnalazione allarme encoder
M704:	Abilita segnalazione allarme encoder
M705:	Disabilita segnalazione allarme azionanemti
M706:	Abilita segnalazione allarme azionamenti
M707:	Disabilita segnalazione allarme sicurezza/disabilita segnalazione bit indicati
M708:	Abilita segnalazione allame sicurezza/abilita segnalazione bit indicati
M709:	Arresta gruppo mandrino
M710:	Avvio gruppo mandrino
M711:	Attesa arresto gruppo mandrino
M712:	Attesa uscita da allarme azionamenti
M713:	Attesa attivazione allarme sicurezza
M714:	Attesa uscita da allarme sicurezza
M715:	Attesa apertura porta
M716:	Attesa chiusura porta
M717:	Attesa pressione pulsante START
M718:	Disabilita segnalazione STOP da OPERATORE
M719:	Abilita segnalazione STOP da OPERATORE
M720:	Attesa uscita da condizione allarme inverter
M721:	Attesa uscita da condizione allarme azionamenti
M722:	Attesa condizione input reference
M723:	Attesa uscita da condizione input reference
M724:	Attesa attivazione output reference
M725:	Attesa disattivazione output reference
M726:	Movimento rapido assi non bloccante
M727:	Verifica fine movimento rapido assi non bloccante
M728:	Attesa fine movimento rapido assi non bloccante
******* CONTROLLO CICLO
M730:	Set reference START_CICLO_ACCESSORIO
M731:	Reset reference START_CICLO_ACCESSORIO
M732:	Attesa accessorio pronto o allarme
M733:	Attesa accessorio non pronto o allarme
M735:	Imposta su status lo stato di carico
******* HOME
M740:	Homing su sensore induttivo + ricerca zero encoder
M741:	Recupero distanza da zero encoder
M742:	Homing su zero encoder
M743:	Movimento assi di rotazione in posizione 0
M744:	Annulla allarme encoder se assegnato agli assi indicati
******* CONTROLLO VUOTO
M750:	Forza ripristino del vuoto
M751:	Abilita/disabilita vuoto/pressione su canale1 [P|V] [S|R]
M752:	Abilita/disabilita vuoto/pressione su canale2 [P|V] [S|R]
M753:	Imposta vuoto su entrambi i canali
M754:	Accende/Spegne canale 1 [P|V] P:=imposta vuoto e apere, V:=imposta pressione e apre, niente:apre nella configurazione corrente
M755:	Accende/Spegne canale 2 [P|V] P:=imposta vuoto e apere, V:=imposta pressione e apre, niente:apre nella configurazione corrente
M756:	Abilita/Disabilita controllo allarme perdita vuoto da ISO
******* GESTIONE UTENSILE
M760:	Contollo integrita utensile
M761:	Modifca parametro upa (utensile da prelavare per accessorio)
M762:	Preset personalizzato, effettua ricerca sensore dalla posizione corrente, setta fparam
M763:	Set uscita analogica
******* MATRICE POSIZIONI
M770:	Movimento alla posizione corrente matrice posizioni
M771:	Incremento indice matrice corrente
M772:	Azzera indice matrice
******* CONTROLLO PROCEDURE ISO
M780:   Termina il sottoprogramma e richiama la procedura iso indicata da P
*/

segment("pm_sdram") int Seq_M200(SUBPROGRAM_DATA* subp) {

	POS_ASSI_DATA data;
	int		m, i;

	if (Subprogram_External(subp, Seq_M200)) {
		//Gestione del fault
		if ((subp->flag_emergenza & skip_fault) == 0 && !subp->alarm_mode && Fault) Subprogram_Fault(subp);
		return Fault;
	}

	switch (subp->phase) {

	case 0:
		return Subprogram_GetLine(subp);

	case 701:		// movimento rapido assi XYZABCVWU: ridirezione su comando comune
		subp->phase = 412;
		break;

	case 702: {
		//Recupero posizione da lettura encoder
		int a;
		ClearPosAssiData(&data);
		//Imposta il flag emergenza uguale a quello utilizzato dal sottoprogramma
		data.flag_emergenza = subp->flag_emergenza;

		for (a = 0; a < HMA; a++) {
			if (subp->function & (X_funct << a)) {
				data.function |= (X_funct << a);
				(&data.X_value)[a] = Vx[a].Cpos * Vx[a].Fix;
				Vx[a].Cpos = Vx[a].Epos / Vx[a].Rem;
				Vx[a].X_pt = AsmRound(Vx[a].Cpos * Vx[a].inv_Nl);
			}
		}


		//C'è qualcosa da fare?
		if (!data.function != 0) {
			subp->phase = 0;
			break;
		}

		if (subp->function & F_funct) {
			data.function |= F_funct;
			data.F_value = subp->F_value / 60.0;
		}

		//Esegue il movimento subito
		PosAssi(&data);

		//Verifica corretto recupero degli assi
		m = 0;
		for (a = 0; a < HMA; a++) {
			if ((subp->function & (X_funct << a)) && fabs(Vx[a].Cpos * Vx[a].Rem - Vx[a].Epos) > Vx[a].Ei * Vx[a].Fei)
				m++;
		}

		//Con flag T testa la condizione di recupero completato e la salva in condition_code
		if (subp->function & T_funct)
			Subprogram_SetConditionCode(subp, m == 0);
		else {
			if (m) {
				Fault = msg_alm_recupero_encoder;
				//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
				subp->phase = 0;
			}
		}
		subp->phase = 0;
		break;
	}

	case 703:
		//disabilita segnalazione allarme encoder salvando lo stato precedente
		subp->save_flag_emergenza &= ~(chk_encoder);
		if (subp->flag_emergenza & chk_encoder) {
			subp->save_flag_emergenza |= chk_encoder;
			subp->flag_emergenza &= ~(chk_encoder);
		}
		subp->phase = 0;
		break;

	case 704:
		//abilita segnalazione allarme encoder ripristinando lo stato precedente
		subp->flag_emergenza |= (subp->save_flag_emergenza & chk_encoder);
		subp->phase = 0;
		break;

	case 705:
		//disabilita segnalazione allarme azionamenti salvando lo stato precedente
		subp->save_flag_emergenza &= ~(chk_drive);
		if (subp->flag_emergenza & chk_drive) {
			subp->save_flag_emergenza |= chk_drive;
			subp->flag_emergenza &= ~(chk_drive);
		}
		subp->phase = 0;
		break;

	case 706:
		//abilita segnalazione allarme azionamenti ripristinando lo stato precedente
		subp->flag_emergenza |= (subp->save_flag_emergenza & chk_drive);
		subp->phase = 0;
		break;

	case 707: {
		//disabilita segnalazione allarme emergenza/allarme indicato con D salvando lo stato precedente
		int flag = chk_emergenza;
		if (subp->function & D_funct) flag = (int)subp->D_value;
		subp->save_flag_emergenza = (subp->save_flag_emergenza & (~flag)) | (subp->flag_emergenza & flag);
		subp->flag_emergenza &= ~(flag);
		subp->phase = 0;
		break;
	}

	case 708: {
		//abilita segnalazione allarme emergenza/allarme indicato con D ripristinando lo stato precedente
		int flag = chk_emergenza;
		if (subp->function & D_funct) flag = (int)subp->D_value;
		subp->flag_emergenza |= (subp->save_flag_emergenza & flag);
		subp->phase = 0;
		break;
	}

	case 709:
		//Ferma i mandrini
		if (subp->function & P_funct)
			//Per non sollevare lama o diamantatrice
			Gruppo_Mandrino(GM_PAUSA);
		else
			//Per effettuare arresto completo
			Gruppo_Mandrino(GM_ARRESTO);

		subp->phase = 0;
		break;

	case 710:
		//Riavvia i mandrini
		//SPD_reverse non è stato modificato, quindi non lo tocco
		//X_gmc non è stato modificato, quindi non lo tocco
		if (X_gmc != -1) {
			Gruppo_Mandrino(GM_START);
			Spindle_Check_Delay();
		}
		subp->phase = 0;
		break;

	case 711:
		//Attesa mandrino fermo
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1711:
		if (CHK_RPM0) subp->phase = 0;
		if (ValidTimeoutExpired(subp->timeout)) {
			Fault = msg_mandrino_acceso;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		break;

	case 712:
		//Attesa revoca allarmi azionamenti
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1712:
		//Attesa revoca allarmi azionamenti
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_allarme_azionamenti;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		if ((Alarms & Alm_drive_unmasked) == 0) subp->phase = 0;
		break;

	case 713:
		//Attesa stato di emergenza
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1713:
		//Attesa stato di emergenza
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_emergenza;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		if ((Alarms & Alm_emergenza) != 0) subp->phase = 0;
		break;

	case 714:
		//Attesa fine stato di emergenza
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1714:
		//Attesa fine stato di emergenza
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_inerziali;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		if ((Alarms & Alm_emergenza) == 0) subp->phase = 0;
		break;

	case 715:
		//Attesa/check apertura porta
		subp->phase = 450;
		break;


	case 716:
		//Attesa/check chiusura porta
		subp->phase = 451;
		break;

	case 717:
		//Attesa pressione pulsante START
		Subprogram_LoadTimeOptional(subp);
		//disabilita segnalazione allarme stop da operatore salvando lo stato precedente
		subp->save_flag_emergenza &= ~(chk_user);
		if (subp->flag_emergenza & chk_user) {
			subp->save_flag_emergenza |= chk_user;
			subp->flag_emergenza &= ~(chk_user);
		}
		break;

	case 1717:
		//Attesa pressione pulsante START
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_start;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}

		if (request == rqhome || request == rqstop) {
			//abilita segnalazione allarme stop da operatore ripristinando lo stato precedente
			subp->flag_emergenza |= (subp->save_flag_emergenza & chk_user);
			request = 0;
			subp->phase = 0;
			//Per ri-visualizzare il menu corrente
			menu_fase = 0;
		}
		break;

	case 718:
		//disabilita segnalazione stop operatore salvando lo stato precedente
		subp->save_flag_emergenza &= ~(chk_user);
		if (subp->flag_emergenza & chk_user) {
			subp->save_flag_emergenza |= chk_user;
			subp->flag_emergenza &= ~(chk_user);
		}
		subp->phase = 0;
		break;

	case 719:
		//abilita segnalazione stop operatore ripristinando lo stato precedente
		subp->flag_emergenza |= (subp->save_flag_emergenza & chk_user);
		subp->phase = 0;
		break;

	case 720:
		//Attesa revoca allarmi inverter
		Subprogram_LoadTimeOptional(subp);
		ClearTimeout(subp->timeout1);

		if (subp->function & S_funct) {
			//Specifico con S il tempo di attesa nello stato valido
			SetTimeout(subp->timeout1, subp->S_value * msec);
		}
		break;

	case 1720:
		//Attesa revoca allarmi inverter
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_inverter;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		if ((Alarms & Alm_inverter) == 0 && (Alarms & Alm_lama) == 0) {
			if (!TimeoutValid(subp->timeout1) || ValidTimeoutExpired(subp->timeout1)) {
				subp->phase = 0;
			}
		}
		else subp->timeout1.time_start = time_counter;
		break;

	case 721:
		//Attesa condizione allarme azionamenti
		Subprogram_LoadTimeOptional(subp);
		break;

	case 1721:
		//Attesa condizione allarme azionamenti
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_allarme_azionamenti;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		if (Alarms & Alm_drive) subp->phase = 0;
		break;

	case 722:
		//Attesa attivazione reference input, passa a gestione comune
		subp->phase = 550;
		break;

	case 723:
		//Attesa disattivazione reference input, passa a gestione comune
		subp->phase = 551;
		break;

	case 724:
		//Attesa attivazione reference output, passa a gestione comune
		subp->phase = 552;
		break;

	case 725:
		//Attesa disattivazione reference output, passa a gestione comune
		subp->phase = 553;
		break;


	case 730:
		//start ciclo accessorio (START_CICLO_ACCESSORIO_ON): richiama il reference di start ciclo accessorio a tre fili
		if ((!subp->alarm_mode) && CHK_ALLARME_ACCESSORIO) {
			Fault = msg_allarme_accessorio_M200;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			break;
		}
		START_CICLO_ACCESSORIO_ON;
		subp->phase = 0;
		break;

	case 731:
		//start ciclo accessorio (START_CICLO_ACCESSORIO_OFF): richiama il reference di start ciclo accessorio a tre fili
		if ((!subp->alarm_mode) && CHK_ALLARME_ACCESSORIO) {
			Fault = msg_allarme_accessorio_M200;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
			break;
		}
		START_CICLO_ACCESSORIO_OFF;
		subp->phase = 0;
		break;

	case 732:
		//attesa stato pronto accessorio o allarme (CHK_STATO_ACCESSORIO|CHK_ALLARME_ACCESSORIO),{D},attende con timeout opzionale lo stato pronto dell'accessorio o verifica una codizione di allarme
		Subprogram_LoadTimeOptional(subp);

	case 1732:
		// attesa delay
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_carico;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		if (CHK_ALLARME_ACCESSORIO) {
			Fault = msg_allarme_accessorio_M200;
			//Forza comunque il riconoscimento comando altrimenti i sottoprogrammi che devono skippare il fault si looppano
			subp->phase = 0;
		}
		else if (CHK_STATO_ACCESSORIO) subp->phase = 0;
		break;

	case 733:
		//attesa stato non pronto accessorio o allarme (!CHK_STATO_ACCESSORIO|CHK_ALLARME_ACCESSORIO),{D},attende con timeout opzionale lo stato non pronto dell'accessorio o verifica una codizione di allarme
		Subprogram_LoadTimeOptional(subp);

	case 1733:
		// attesa delay
		if (ValidTimeoutExpired(subp->timeout)) {
			//Errore timeout!
			Fault = msg_errore_timeout_carico;
		}
		if (CHK_ALLARME_ACCESSORIO) Fault = msg_allarme_accessorio_M200;
		else if (!CHK_STATO_ACCESSORIO) subp->phase = 0;
		break;


	case 735:
		//Set/Reset stato di carico in corso
		if (subp->function & R_funct)
			status &= ~stato_load;
		else {
			status |= stato_load;
			//In caso di M735.1 non setta lo stato auto che in automatico revoca load status su fine sottoprogramma
			if (subp->M_value == 735)
				subp->flag |= SUBPRG_FLAG_LOAD_STATUS_AUTO;
		}
		subp->phase = 0;
		break;

	case 740:		// homing su sensore induttivo + ricerca zero encoder: ridirezione su comando comune
		subp->phase = 440;
		break;
	case 741: {		// recupero distanza da zero encoder

		ClearPosAssiData(&data);
		SetPosAssiData(&data, subp);
		RecuperoPosizioneZeroEncoder(&data, false);

		subp->phase = 0;
		break;
	}

	case 742:		// homing su zero encoder: ridirezione su comando comune
		subp->phase = 441;
		break;

	case 743:		// assi di rotazione in pos. 0: ridirezione su comando comune
		subp->phase = 442;
		break;

	case 744:
		//Annulla allarme encoder se tra gli assi indicati
		encoders_status &= ~(subp->function & XYZABCVW_funct);
		subp->phase = 0;
		break;

	case 750:
		//Forza il ripristino dei canali simulando pressione del pulsante di ripristino
		RipristinoCanali();
		subp->phase = 0;
		break;

	case 751:
		//M751 [P|V] [S|R]
		if (subp->function & P_funct)
			//Imposta pressione su canale 1
			flv |= flv_pressione_ch1;
		else if (subp->function & V_funct)
			//Imposta vuoto su canale 1
			flv &= ~flv_pressione_ch1;

		if (subp->function & S_funct)
			//Abilita canale 1 (in OR)
			flv |= flv_abil_ch1;
		else if (subp->function & R_funct)
			//Disabilita canale 1
			flv &= ~flv_abil_ch1;
		else {
			//Default: abilita SOLO canale 1
			flv &= ~(flv_abil_ch1 | flv_abil_ch2);
			flv |= flv_abil_ch1;
		}

		subp->phase = 0;
		break;

	case 752:
		//M752 [P|V] [S|R]
		if (subp->function & P_funct)
			//Imposta pressione su canale 2
			flv |= flv_pressione_ch2;
		else if (subp->function & V_funct)
			//Imposta vuoto su canale 2
			flv &= ~flv_pressione_ch2;

		if (subp->function & S_funct)
			//Abilita canale 1 (in OR)
			flv |= flv_abil_ch2;
		else if (subp->function & R_funct)
			//Disabilita canale 2
			flv &= ~flv_abil_ch2;
		else {
			//Default: abilita SOLO canale 2
			flv &= ~(flv_abil_ch1 | flv_abil_ch2);
			flv |= flv_abil_ch2;
		}
		subp->phase = 0;
		break;

	case 753:
		flv |= flv_abil_ch1 | flv_abil_ch2;
		subp->phase = 0;
		break;

	case 754:
		//Accende/Spegne canale 1
		flv |= flv_abil_ch1;

		if (subp->function & P_funct)
			//Imposta pressione su canale 1
			flv |= flv_pressione_ch1;
		else if (subp->function & V_funct)
			//Imposta vuoto su canale 1
			flv &= ~flv_pressione_ch1;
		//else: tiene l'impostazione corrente

		if (subp->function & T_funct)
			//Toggle canale
			fcv ^= fcv_canale1_aperto;
		else if (!(subp->function & S_funct))
			//Apre il canale
			fcv |= fcv_canale1_aperto;
		else
			//Chiude il canale
			fcv &= ~fcv_canale1_aperto;

		if (fcv & fcv_canale1_aperto)
			SetTimeout(time_Vacuum, 3 * sec);
		subp->phase = 0;
		break;

	case 755:
		//Accende/Spegne canale 2
		flv |= flv_abil_ch2;

		if (subp->function & P_funct)
			//Imposta pressione su canale 2
			flv |= flv_pressione_ch2;
		else if (subp->function & V_funct)
			//Imposta vuoto su canale 2
			flv &= ~flv_pressione_ch2;
		//else: tiene l'impostazione corrente

		if (subp->function & T_funct)
			//Toggle canale
			fcv ^= fcv_canale2_aperto;
		else if (!(subp->function & S_funct)) //qui S sta per Spegne
			//Apre il canale
			fcv |= fcv_canale2_aperto;
		else
			//Chiude il canale
			fcv &= ~fcv_canale2_aperto;

		if (fcv & fcv_canale2_aperto)
			SetTimeout(time_Vacuum, 3 * sec);
		subp->phase = 0;
		break;

	case 756:
		//Abilita/Disabilita allarme perdita vuoto da ISO
		if (subp->function & R_funct)
			flag_alm_iso &= ~chk_vuoto;
		else
			flag_alm_iso |= chk_vuoto;
		subp->phase = 0;
		break;

		/************************ PRESET e CHECK UTENSILE ***********************************/
	case 760: {
		//Controllo integrità utensile

			//Verifica stato fresa, effettua arresto se necessario
		Gruppo_Mandrino(GM_ARRESTO);

		//Salva la posizione assi corrente
		float save_x = Vx[Ax].Cpos * Vx[Ax].Fix;
		float save_y = Vx[Ay].Cpos * Vx[Ay].Fix;
		float save_z = Vx[Az].Cpos * Vx[Az].Fix;
		float save_a = Vx[Aa].Cpos * Vx[Aa].Fix;
		float save_b = Vx[Ab].Cpos * Vx[Ab].Fix;
		float save_c = Vx[Ac].Cpos * Vx[Ac].Fix;
		float save_v = Vx[Av].Cpos * Vx[Av].Fix;
		float save_w = Vx[Aw].Cpos * Vx[Aw].Fix;

		//Alzo Z
		posZ = 0.0;
		if (Pos_assi(zmove_c)) {
			request = rq_emergenza;
			break;
		}

		int torretta = 0;
		if (subp->function & T_funct) torretta = (int)subp->T_value;

		float tolleranza_integrita = 0.1;

		if ((subp->function & D_funct) && subp->D_value > 0)
			tolleranza_integrita = subp->D_value;

		//Identifica se impostare lo stato integrità utensile nella tabella ATC
		bool set_integrita = false;
		if (subp->function & I_funct) set_integrita = true;


		ControlloIntegritaUtensile(torretta, tolleranza_integrita, set_integrita);

		//Ripristino la posizione degli assi antecedente al controllo integrita
		posZ = 0.0;
		if (Pos_assi(zmove_c)) {
			request = rq_emergenza;
			break;
		}

		//Ripristino posizione originale assi
		posX = save_x;
		posY = save_y;
		posB = save_b;
		posC = save_c;
		posV = save_v;
		posW = save_w;
		int cmd = xmove_c | ymove_c;
		if (VxAbi(Ab) && save_b != (Vx[Ab].Cpos * Vx[Ab].Fix)) cmd |= bmove_c;
		if (VxAbi(Ac) && save_c != (Vx[Ac].Cpos * Vx[Ac].Fix)) cmd |= cmove_c;
		if (VxAbi(Av) && save_v != (Vx[Av].Cpos * Vx[Av].Fix)) cmd |= vmove_c;
		if (VxAbi(Aw) && save_w != (Vx[Aw].Cpos * Vx[Aw].Fix)) cmd |= wmove_c;

		if (Pos_assi(cmd)) {
			request = rq_emergenza;
			break;
		}

		cmd = 0;
		posA = save_a;
		if (VxAbi(Aa) && save_a != (Vx[Aa].Cpos * Vx[Aa].Fix)) cmd |= amove_c;

		if (cmd && Pos_assi(cmd)) {
			request = rq_emergenza;
			break;
		}

		posZ = save_z;
		if (Pos_assi(zmove_c)) {
			request = rq_emergenza;
			break;
		}

		//Riavvia i mandrini se necessario
		if (X_gmc != -1) {
			Gruppo_Mandrino(GM_START);
			Spindle_Check_Delay();
		}

		subp->phase = 0;
		break;
	}

	case 761:
		//La modifica del parametro upa viene effettuata in Get_iso non in Exec_iso, in esecuzione semplicemente non fa nulla
		subp->phase = 0;
		break;

	case 762: {
		// Ricerca sensore di preset, massima discesa default 10mm, utilizzabile da custom tools nel loro sottoprogramma di preset
		double zmax = Vx[Az].Cpos * Vx[Az].Fix + 10;
		if (subp->function & Z_funct)
			zmax = subp->Z_value;

		if (!Preset(true, 0.0, zmax, false)) {
			subp->fparam = dzs;
			if (subp->function & H_funct)
				subp->fparam += subp->H_value;
		}
		posZ = 0;
		Pos_assi(zmove_c);
		subp->phase = 0;
		break;
	}

	case 763: {
		int vel_max = vmf;
		if (subp->function & S_funct) vel_max = subp->S_value;
		icf = (int)(kfresa * min(1., vcf / (float)vel_max));
		ANALOGICA_SPINDLE(icf);
		break;
	}

	case 770:
		//Movimento alla posizione matrice corrente
		if (status & pos_home) {
			posX = matrice_posizioni.x;
			posY = matrice_posizioni.y;

			if (subp->function & R_funct) {
				//Reset a fine matrice
				if (matrice_posizioni.index >= matrice_posizioni.num_div_x * matrice_posizioni.num_div_y) {
					matrice_posizioni.index = 0;
					//Segnalo avvenuto ricircolo matrice
					if (subp->function & S_funct)
						Fault_s = msg_ricircolo_matrice;
					else {
						Fault = msg_ricircolo_matrice;
						request = rq_emergenza;
						break;
					}
				}
			}

			int ix = matrice_posizioni.index % matrice_posizioni.num_div_x;
			int iy = matrice_posizioni.index / matrice_posizioni.num_div_x;

			if (ix >= matrice_posizioni.num_div_x ||
				iy >= matrice_posizioni.num_div_y ||
				matrice_posizioni.index >= matrice_posizioni.num_div_x * matrice_posizioni.num_div_y) {

				Fault = msg_allarme_fine_matrice_M200;
				break;
			}

			posX += ix * matrice_posizioni.dx;
			posY += iy * matrice_posizioni.dy;

			//Parametri XY come incrementali della posizione corrente
			if (subp->function & X_funct)
				posX += subp->X_value;
			if (subp->function & Y_funct)
				posY += subp->Y_value;


			//Parametro G54... come incrementale della posizione corrente
			if ((subp->function & G_funct) && 54 <= subp->G_value && subp->G_value <= 56.3) {
				int i = -1;
				switch ((int)subp->G_value) {
				case 54:
					i = (int)(subp->G_value * 10) - 540;
					break;
				case 55:
					i = (int)(subp->G_value * 10) - 550;
					i += 4;
					break;
				case 56:
					i = (int)(subp->G_value * 10) - 560;
					i += 8;
					break;
				}
				if (i >= 0) {
					posX += G54[i].xpos;
					posY += G54[i].ypos;
				}
			}

			//Velocità movimento facoltativa
			subp->save_vxr = vxr;
			if (subp->function & F_funct) vxr = subp->F_value / 60.0;
			Pos_assi(xmove_c | ymove_c);
			vxr = subp->save_vxr;
		}
		subp->phase = 0;
		break;

	case 771:
		//Incremento indice matrice
		matrice_posizioni.index++;
		subp->phase = 0;
		break;

	case 772:
		//Azzera indice matrice
		matrice_posizioni.index = 0;
		subp->phase = 0;
		break;

	case 780:
		//Termina l'esecuzione del sottoprogramma
		return 99;

	default:
		//Gestione comune sottoprogrammi
		if (Subprogram_Common(subp))
			break;

		if (!Fault) {
			WriteHostMessage("\\war=Unknow command %d: subprogram %d, line %d\r", subp->phase, subp->id, subp->line);
			Fault = msg_funz_indisponibile;
		}
		break;
	}

	//Gestione del fault
	if ((subp->flag_emergenza & skip_fault) == 0 && !subp->alarm_mode && Fault) Subprogram_Fault(subp);

	return Fault;
}

segment("pm_sdram") int Seq_M200_GetAbs(SUBPROGRAM_DATA* subp, V9* pos, int* move_assi) {
	if (Subprogram_External_GetAbs(subp, pos, move_assi, Seq_M200_GetAbs))
		return 0;

	switch (subp->phase) {
	case 0:
		return Subprogram_GetLine(subp);

	case 701:	// muove assi
	case 726:	// muove assi non bloccante: ridirezione su comando comune
		subp->phase = 412;
		break;

	case 709:
		if (!(subp->function & P_funct)) {
			switch (E_gmc) {

			case UC_DIASTD_C:
			case UC_DIACU:
				pos->c = 0;
				*move_assi |= cmove_c;
				break;

			case UC_DIASTD_A:
				pos->a = 0;
				*move_assi |= amove_c;
				break;

			case UC_DIASTD_B:
				pos->b = 0;
				*move_assi |= bmove_c;
				break;

			case UC_DIALAMA:
				Subprogram_GetAbs(M_ARRESTO_LAMA, pos, move_assi);
				break;

			case UC_CUSTOM_TOOL:
				//DA PREVEDERE NEL CASO LA GESTIONE DEGLI UTENSILI PERSONALIZZATI CON SCANSIONE DEL SOTTOPROGRAMMA DI OFF
				break;
			}
			//11-09-2023: vedi note a versione
			E_gmc = -1;
			E_acs = -1;
		}
		subp->phase = 0;
		break;

	case 740:
	case 741:
	case 742:
		//ridirezione su comando comune
		subp->phase = 440;
		break;

	case 761:
		//Modifica variabile upa_iso, utensile prelevato nell'attivazione accessorio
		upa_iso = upa;
		if (subp->function & T_funct)
			upa_iso = (int)subp->T_value;
		subp->phase = 0;
		break;

	case 762:
		// Ricerca sensore di preset
		pos->z = 0;
		*move_assi |= zmove_c;
		subp->phase = 0;
		break;

	case 763:
		subp->phase = 0;
		break;

	case 770: {
		//Movimento alla posizione matrice corrente
		*move_assi |= xmove_c;
		*move_assi |= ymove_c;

		pos->x = E_matrice_posizioni.x;
		pos->y = E_matrice_posizioni.y;

		if (subp->function & R_funct) {
			//Reset a fine matrice, prosegue con l'elaborazione
			if (E_matrice_posizioni.index >= E_matrice_posizioni.num_div_x * E_matrice_posizioni.num_div_y)
				E_matrice_posizioni.index = 0;
		}

		int ix = E_matrice_posizioni.index % E_matrice_posizioni.num_div_x;
		int iy = E_matrice_posizioni.index / E_matrice_posizioni.num_div_x;

		if (ix >= E_matrice_posizioni.num_div_x ||
			iy >= E_matrice_posizioni.num_div_y ||
			E_matrice_posizioni.index >= E_matrice_posizioni.num_div_x * E_matrice_posizioni.num_div_y) {

			Fault = msg_allarme_fine_matrice_M200;
			break;
		}

		pos->x += ix * E_matrice_posizioni.dx;
		pos->y += iy * E_matrice_posizioni.dy;

		//Parametri XY come incrementali della posizione corrente
		if (subp->function & X_funct)
			pos->x += subp->X_value;
		if (subp->function & Y_funct)
			pos->y += subp->Y_value;

		//Parametro G54... come incrementale della posizione corrente
		if ((subp->function & G_funct) && 54 <= subp->G_value && subp->G_value <= 56.3) {
			int i = -1;
			switch ((int)subp->G_value) {
			case 54:
				i = (int)(subp->G_value * 10) - 540;
				break;
			case 55:
				i = (int)(subp->G_value * 10) - 550;
				i += 4;
				break;
			case 56:
				i = (int)(subp->G_value * 10) - 560;
				i += 8;
				break;
			}
			if (i >= 0) {
				pos->x += G54[i].xpos;
				pos->y += G54[i].ypos;
			}
		}

		subp->phase = 0;
		break;
	}

	case 771:
		//Incremento indice matrice
		E_matrice_posizioni.index++;
		subp->phase = 0;
		break;

	case 772:
		//Azzera indice matrice
		E_matrice_posizioni.index = 0;
		subp->phase = 0;
		break;

	default:
		Subprogram_Common_GetAbs(subp, pos, move_assi);
		subp->phase = 0;
		break;
	}

	return 0;
}


segment("pm_sdram") int Subprogram_M200_GetAbs(int funct, SUBP_AUX_DATA* data) {

	SUBPROGRAM_DATA subp = { 0 };
	V9 pos = vabs;
	int move_assi = 0;
	int i;
	//Carica il sottoprogramma
	if (Subprogram_Load(&subp, funct)) return Fault;

	//Aggancia dati esterni
	subp.data = data;

	int ret = 0;

	//Attiva esecuzione normale
	subp.esecuzione_attiva = true;

	do {
		ret = Seq_M200_GetAbs(&subp, &pos, &move_assi);

	} while (ret != 99);

	// aggiorna pos. assolute
	SetPosAbs9(move_assi, &pos);

	return 0;
}
