//--------------------------------------
//	Interpolazione Lineare Iso.c
//--------------------------------------


void InterpolazioneLineareAbs(V9 *pt,int function_iso);

segment("dm_sdram") float   Amov;
segment("dm_sdram") float   LimVel;

	
/*
	Interpolazione lineare verso la posizione ISO passata come parametro:
	converte la posizione di destinazione in coordinate assolute macchina
	quindi effettua l'interpolazione lineare tra la posizione corrente
	e quella di destinazione, suddividendo se necessario il movimento in
	porzioni
*/
segment("pm_sdram") void InterpolazioneLineare(V9 *dil) {

	//Se tastatura elimina i movimenti non validi
	if(probe_flg){
		
		//In caso di tastatore annulla i movimenti di alcuni assi
		if(probe_flg == M252_Esegue_Tastatura) {
			function_iso &= Z_funct_clear;
			function_iso &= C_funct_clear;
			function_iso &= W_funct_clear;
		}
		else if(probe_flg==M252_1_Esegue_Tastatura) {
			//Mantiene i movimenti Z nel linear jump
			function_iso &= C_funct_clear;
			function_iso &= W_funct_clear;
			if(Vc.cmd == linear_move) function_iso &= Z_funct_clear;
		}
		else if(probe_flg == M254_Esegue_Tastatura) {
			//Elimina i movimenti in Z, svincoli e avvicinamenti gestiti tramite parametri tastatore
			function_iso &= Z_funct_clear;
			function_iso &= C_funct_clear;
			function_iso &= W_funct_clear;
		}
		else if(probe_flg == M264_Esegue_Tastatura || probe_flg == M252_2_Esegue_Tastatura) {
			//Mantiene i movimenti G0 Z
			function_iso &= C_funct_clear;
			function_iso &= W_funct_clear;
			if(Vc.cmd == linear_move)
				function_iso &= Z_funct_clear;
		}
	}

	//trasforma in coordinate assolute macchina
	V9 vabs1 = vabs0;

	if(function_iso & X_funct) vabs1.x=dil->x+E_xpi;
	if(function_iso & Y_funct) vabs1.y=dil->y+E_ypi;
	if(function_iso & Z_funct) vabs1.z=E_zpi-dil->z;
	if(function_iso & A_funct) vabs1.a=dil->a+E_api;
	if(function_iso & B_funct) vabs1.b=dil->b+E_bpi;
	if(function_iso & C_funct) vabs1.c=dil->c+E_cpi;
	if(function_iso & V_funct) vabs1.v=dil->v+E_vpi;
	if(function_iso & W_funct) vabs1.w=dil->w+E_wpi;
	
	int errors = 0;
	if((function_iso & W_funct) && !VxAbi(Aw)) errors=Aw;
	if((function_iso & V_funct) && !VxAbi(Av)) errors=Av;
	if((function_iso & C_funct) && !VxAbi(Ac)) errors=Ac;
	if((function_iso & B_funct) && !VxAbi(Ab)) errors=Ab;
	if((function_iso & A_funct) && !VxAbi(Aa)) errors=Aa;
	if((function_iso & Z_funct) && !VxAbi(Az)) errors=Az;
	if((function_iso & Y_funct) && !VxAbi(Ay)) errors=Ay;
	if((function_iso & X_funct) && !VxAbi(Ax)) errors=Ax;	
	if(errors){
		char *buffer = msg_testi[msg_allarme_generico-1][lng];
		char *format = msg_testi[msg_asse_non_presente-1][lng];
		snprintf(buffer,32,format,Vx[errors].Sa,nro_riga_iso);
		Fault = msg_allarme_generico;
		request = rq_emergenza;
		return;
	}
	
	//Scompone il movimento se necessario
	float *ipt0 = (float*)&vabs0;
	float *ipt1 = (float*)&vabs1;
	int asse,num_sudd = 1;
	float delta;
	int n;
	
	//Verifica la massima rappresentabilità del movimento in 32bit per gli assi di rotazione
	for(asse=Ax;asse<=Aw;asse++){
		if(Vx[asse].Pv == 360. && (function_iso & (X_funct << asse))){
			delta = fabs(ipt1[asse] - ipt0[asse]);
			if(delta > 720.0){
				n = (int)(delta/720.0)+1;
				num_sudd = max(num_sudd,n);
			}
		}
	}
	
	//Scompone movimento per compensare se non G0
	if(Vc.cmd == linear_move){
		
		//Verifica la scomposizione nel caso di mappatura
		if(flag_map) {
			delta = fabs(vabs0.x - vabs1.x);
			if(delta > Map_Lastra.risxy){
				n = (int)(delta/Map_Lastra.risxy)+1;
				num_sudd = max(num_sudd,n);
			}
			delta = fabs(vabs0.y - vabs1.y);
			if(delta > Map_Lastra.risxy){
				n = (int)(delta/Map_Lastra.risxy)+1;
				num_sudd = max(num_sudd,n);
			}
		}
		
		n = VerificaScomposizioneMovimento(&vabs0,&vabs1);
		num_sudd = max(num_sudd,n);
	}

	if(num_sudd>1){
		V9 vdelta;
		V9 save_vabs1 = vabs1;
		int save_cmd = Vc.cmd;
		
		V9_Difference(&vabs1,&vabs0,&vdelta);
		V9_Division(&vdelta,(float)num_sudd,&vdelta);
		
		int last_update = time_counter;
		
		for(n=1; n<num_sudd; n++) {
			vabs1.x = vabs0.x+vdelta.x*n;
			vabs1.y = vabs0.y+vdelta.y*n;
			vabs1.z = vabs0.z+vdelta.z*n;
			vabs1.a = vabs0.a+vdelta.a*n;
			vabs1.b = vabs0.b+vdelta.b*n;
			vabs1.c = vabs0.c+vdelta.c*n;
			vabs1.v = vabs0.v+vdelta.v*n;
			vabs1.w = vabs0.w+vdelta.w*n;
			Vc.cmd = save_cmd;
			InterpolazioneLineareAbs(&vabs1,function_iso);
			
			if(time_counter-last_update > 10*msec)
			{
				Check_Allarmi(chk_emergenza |
					  chk_selettore |
					  chk_drive|
					  chk_encoder|
					  chk_user,0);
				last_update = time_counter;
			}
			
			if(Fault)
			{
				request = rq_emergenza;
				return;
			}
		}
		vabs1 = save_vabs1;
		Vc.cmd = save_cmd;
	}

	//Attenzione! Salva qui il valore finale dell posizione assoluta pre-correzione
	vabs0 = vabs1;
	
	InterpolazioneLineareAbs(&vabs1,function_iso);
	
	function_iso &= ~(X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct|V_funct|W_funct|U_funct);
}

/*
	Interpolazione lineare verso la posizione MACCHINA passata come parametro (comprensiva di offset E_xpo,E_ypo):
	applica eventuali correzioni alla posizione di destinazione in funzione
	degli accessori in uso o delle modalità speciali
*/
segment("pm_sdram") void InterpolazioneLineareAbs(V9 *pt,int function_iso) {
	float 	R_mov, X_rel, Y_rel, Z_rel, A_rel, B_rel, C_rel, W_rel, U_rel,V_rel;
	X_rel = Y_rel = Z_rel = A_rel = B_rel = C_rel = W_rel = U_rel = V_rel =
	R_mov = LimVel = Amov = lunghezza = 0.0;
	bool rapid = Vc.cmd == linear_jump;
	
	
	//Se la riga definisce il numero blocco, lo salva nel flag assi e nel suo parametro vettore
	SetNumeroBlocco(&Vc);
	
	
	V9 save_vabs = vabs;

	//Applica correzione offset:
	
	// --- correzione Z da mappatura, piano inclinato: la applica prima delle altre in quanto
	//     viene coinvolta la posizione dell'utensile
	//		Compensa le G1 e le G0Z
	if(Vc.cmd != linear_jump || (function_iso & XYZABCVW_funct)==Z_funct){
	
		float deltaz = ApplicaMappatura(pt->x-E_xpo,pt->y-E_ypo);
		deltaz += ApplicaPianoInclinato(pt->x-E_xpo,pt->y-E_ypo);
		//DataProbing valido solo per G1
		if(Vc.cmd != linear_jump) deltaz += ApplicaDataProbing();
		
		deltaz = -deltaz;	//Invertire il segno! Siamo in coordinate assolute!
		if(deltaz){
			pt->z += deltaz;
			function_iso |=	Z_funct;
		}
	}
	
	
	float offs_x=0;
	float offs_y=0;
	float offs_z=0;
	
	int assi = ApplicaCompensazione(pt,&offs_x,&offs_y,&offs_z);
	
	if(assi & X_funct){
		pt->x += offs_x;
		function_iso |=	X_funct;
	}
	if(assi & Y_funct){
		pt->y += offs_y;
		function_iso |=	Y_funct;
	}
	if(assi & Z_funct){
		pt->z += offs_z;
		function_iso |=	Z_funct;
	}
	
// --- asse X ---------------------------

	V9 posizione_iniziale = vabs;

	if(function_iso & X_funct) {
		Asse_Fuori_Limite(Ax, pt->x);
		R_mov = pt->x - vabs.x;
		if(R_mov != 0.0) {
			Vc.flag_assi|= xmove_c;			// asse da muovere
			Vc.xid = vabs.x * Vx[Ax].Fxi;	// pos inizio movimento
			X_rel = R_mov * Vx[Ax].Fxi;		// converte in livelli
			lunghezza += (X_rel * X_rel);
		}
		vabs.x = pt->x;
	}


// --- asse Y ---------------------------

	if(function_iso & Y_funct) {
		Asse_Fuori_Limite(Ay, pt->y);
		R_mov = pt->y - vabs.y;
		if(R_mov != 0.0) {
			Vc.flag_assi|= ymove_c;
			Vc.yid = vabs.y * Vx[Ay].Fxi;
			Y_rel = R_mov * Vx[Ay].Fxi;
			lunghezza += (Y_rel * Y_rel);
		}
		vabs.y = pt->y;
	}

// --- asse Z ---------------------------

	if(function_iso & Z_funct) {
		Asse_Fuori_Limite(Az, pt->z);
		R_mov = pt->z - vabs.z;
		//Forza la scrittura di un valore Z non modificato in caso di G0 e tastatura altrimenti non svincola!
		if(R_mov != 0.0 || Vc.cmd == linear_jump && (probe_flg == M264_Esegue_Tastatura || probe_flg == M252_2_Esegue_Tastatura)) {
			Vc.flag_assi|= zmove_c;
			Vc.zid = vabs.z * Vx[Az].Fxi;
			Z_rel = R_mov * Vx[Az].Fxi;
			lunghezza += (Z_rel * Z_rel);
		}
		vabs.z = pt->z;
	}

// --- asse A ---------------------------

	if(function_iso & A_funct) {
		Asse_Fuori_Limite(Aa, pt->a);
		R_mov = pt->a - vabs.a;
		if(R_mov != 0.0) {
			Vc.flag_assi|= amove_c;
	 		Vc.aid = (vabs.a - (float)((int)(vabs.a / 360.0)*360)) * Vx[Aa].Fxi;
			Vc.agiri = (int)(vabs.a / 360.0);
			A_rel = R_mov * Vx[Aa].Fxi;
			lunghezza += (A_rel * A_rel);
		}
		vabs.a = pt->a;
	}


// --- asse B ---------------------------

	if(function_iso & B_funct) {
		Asse_Fuori_Limite(Ab, pt->b);
		R_mov = pt->b - vabs.b;
		if(R_mov != 0.0) {
			Vc.flag_assi|= bmove_c;
			Vc.bid = (vabs.b - (float)((int)(vabs.b / 360.0)*360)) * Vx[Ab].Fxi;
			Vc.bgiri = (int)(vabs.b / 360.0);
			B_rel = R_mov * Vx[Ab].Fxi;
			lunghezza += (B_rel * B_rel);
		}
		vabs.b = pt->b;
	}


// --- asse C ---------------------------

	if(function_iso & C_funct) {
		Asse_Fuori_Limite(Ac, pt->c);
		R_mov = pt->c - vabs.c;
		if(R_mov != 0.0) {
			Vc.flag_assi|= cmove_c;
			Vc.cid = (vabs.c - (float)((int)(vabs.c / 360.0)*360)) * Vx[Ac].Fxi;
			Vc.cgiri = (int)(vabs.c / 360.0);
			C_rel = R_mov * Vx[Ac].Fxi;
			lunghezza += (C_rel * C_rel);
		}
		vabs.c = pt->c;
	}
	
// --- asse V ---------------------------

	if(function_iso & V_funct) {
		Asse_Fuori_Limite(Av, pt->v);
		R_mov = pt->v - vabs.v;
		if(R_mov != 0.0) {
			Vc.flag_assi|= vmove_c;
			Vc.vid = (vabs.v - (float)((int)(vabs.v / 360.0)*360)) * Vx[Av].Fxi;
			Vc.vgiri = (int)(vabs.v / 360.0);
			V_rel = R_mov * Vx[Av].Fxi;
			lunghezza += (V_rel * V_rel);
		}
		vabs.v = pt->v;
	}

// --- asse W ---------------------------

	if(function_iso & W_funct) {
		Asse_Fuori_Limite(Aw, pt->w);
		R_mov = pt->w - vabs.w;
		if(R_mov != 0.0) {
			Vc.flag_assi|= wmove_c;
			Vc.wid = (vabs.w - (float)((int)(vabs.w / 360.0)*360)) * Vx[Aw].Fxi;
			Vc.wgiri = (int)(vabs.w / 360.0);
			W_rel = R_mov * Vx[Aw].Fxi;
			lunghezza += (W_rel * W_rel);
		}
		vabs.w = pt->w;
	}

	if(E_enableaAdditionalLimitsCheck)
		VerificaLimitiSegment(&posizione_iniziale,&vabs);

// --- Vettore ---------------------------

	// lunghezza del vettore in impulsi motore
	lunghezza = sqrtd(lunghezza);

	if(!probe_flg) {						// se tastatura non attiva
		if(lunghezza <= 0.00001) return;	// se movimento nullo
	}
	
	Vc.len  = (int) (lunghezza + 0.5);
    inv_lunghezza = 1.0 / lunghezza;

	// coseni direttori assi
	if(Vc.flag_assi & xmove_c) {
		Vc.cosx = X_rel * inv_lunghezza;
		Speed_Limit(Ax, Vc.cosx);
	}

	if(Vc.flag_assi & ymove_c) {
		Vc.cosy = Y_rel * inv_lunghezza;
		Speed_Limit(Ay, Vc.cosy);
	}

	if(Vc.flag_assi & zmove_c) {
		Vc.cosz = Z_rel * inv_lunghezza;
		Speed_Limit(Az, Vc.cosz);
	}

	if(Vc.flag_assi & amove_c) {
		Vc.cosa = A_rel * inv_lunghezza;
		Speed_Limit(Aa, Vc.cosa);
	}

	if(Vc.flag_assi & bmove_c) {
		Vc.cosb = B_rel * inv_lunghezza;
		Speed_Limit(Ab, Vc.cosb);
	}

	if(Vc.flag_assi & cmove_c) {
		Vc.cosc = C_rel * inv_lunghezza;
		Speed_Limit(Ac, Vc.cosc);
	}
	
	if(Vc.flag_assi & vmove_c) {
		Vc.cosv = V_rel * inv_lunghezza;
		Speed_Limit(Av, Vc.cosv);
	}

	if(Vc.flag_assi & wmove_c) {
		Vc.cosw = W_rel * inv_lunghezza;
		Speed_Limit(Aw, Vc.cosw);
	}

// --- Velocità ---------------------------

	Vc.Kinterp_max = Vc.Kinterp_fin = 1.0;
	
	//Non gestisce velocita interpolata in caso di M22
	if((!probe_flg && flag_velocita_interpolate) && Vc.cmd == linear_move) 
		Vc.Kinterp_max = Vc.Kinterp_fin = VelocitaInterpolata(&save_vabs, pt, Vc.flag_assi, Vc.len * Fix_spazio_riferimento);

	
	//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
	Vc.Acc = Amov * Fix_velocita_riferimento;
	//Accelerazione utilizzata a denominatore per il calcolo dello spazio di
	//accelerazione, mm/s^2
	Vc.Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
	
	//velocita in livelli/ciclo
	Vc.Vmt = LimVel;
	
	//Conversione velocità in mm/s rispetto asse X
	Vc.Vmt = Vc.Vmt*Fix_velocita_riferimento;
	Vc.Vim = Vc.Vfm = vin;//non ha senso... *Vc.Kinterp_max;

	
	//Controllo tastatori e funzione di tastatura attiva...
	
	// --- Tastatura meccanica --------------------
	// se in tastatura, un linear_move viene seguito da
	// un vettore che eseguirà la tastatura
	// ogni movimento in CZW non viene eseguito

	if(probe_flg == M252_Esegue_Tastatura) {

		Vc.nro_blocco_iso = nro_riga_iso;
	
		Vc.flag_assi &= ~zmove_c;
		Vc.flag_assi &= ~cmove_c;
		Vc.flag_assi &= ~wmove_c;
	
		if(Vc.cmd == linear_move) {

			//Inserisce un vettore di movimento G1 XYA..
			if(Vc.flag_assi) {
				if(lunghezza >= 0.00001) {
					agg_nro_vettori();
					Fine_Sequenza();
				}
			}

			//Inserisce un vettore di ricerca contatto
			Clear_Vettore_Corrente();
			Vc.cmd = M252_Esegue_Tastatura;
			agg_nro_vettori();
		}
		else {
			if(!Vc.flag_assi) return;
			if(lunghezza <= 0.00001) return;
			agg_nro_vettori();
			Fine_Sequenza();
		}
		return;
	}
	
	if(probe_flg==M252_1_Esegue_Tastatura) {
		//Tastatura meccanica Z a contatto elettrico al termine di ogni G1. Quota di massimo abbassamento
		//impostata da comando di attivazione
		Vc.nro_blocco_iso = nro_riga_iso;
	
		Vc.flag_assi &= ~cmove_c;
		Vc.flag_assi &= ~wmove_c;
	
		if(Vc.cmd == linear_move) {
			Vc.flag_assi &= ~zmove_c;
			
			//Inserisce un vettore di movimento G0 XYA..
			if(Vc.flag_assi) {
				if(lunghezza >= 0.00001) {
					Vc.cmd = linear_jump;
					agg_nro_vettori();
					Fine_Sequenza();
				}
			}

			//Inserisce un vettore di ricerca contatto
			Clear_Vettore_Corrente();
			VETTORE_PROBING *v = (VETTORE_PROBING*)&Vc;
			v->cmd = M252_1_Esegue_Tastatura;
			v->max_pos_ricerca_z = E_zpi-massima_discesa_z_probe; //converte valore Z ISO in posizione assoluta
			v->sollevamento_z = fabs(sollevamento_z_probe);

			agg_nro_vettori();
		}
		else {
			if(!Vc.flag_assi) return;
			if(lunghezza <= 0.00001) return;
			agg_nro_vettori();
			Fine_Sequenza();
		}
		return;
	}

	// --- Tastatura linear gage --------------------

	if(probe_flg == M254_Esegue_Tastatura) {

		Vc.Kinterp_max = Vc.Kinterp_fin = 1.0;
		Vc.flag_assi &= ~zmove_c;	// annulla ev. movimento in CZW
		Vc.flag_assi &= ~cmove_c;
		Vc.flag_assi &= ~wmove_c;
	
		if(Vc.cmd == linear_move) {			// se G1
	
			if(!probe_is_down) {			// calibro down?
				Vj = Vc;
				Vc.cmd = M257_Cage_DW;		// n, vettore per eseguire un abbassamento
				Vc.auxfloat = massima_discesa_cage;
				agg_nro_vettori();
				probe_is_down++;
				Vc = Vj;	
			}

			if(Vc.flag_assi) {				// se qualche asse si muove
				if(lunghezza >= 0.00001) {
					Vc.flag_assi |= gage_on_c;	// attiva tastatura con linear gage
				}
			}
			else{
				Clear_Vettore_Corrente();
				Vc.cmd = LetturaQuotaCalibro;	// vettore per acquisire solo la tastatura
				SetNumeroBlocco(&Vc);
			}
		}
		else if(Vc.cmd == linear_jump) {			// se G0

			if(Vc.flag_assi) {				// se qualche asse si muove

				if(probe_is_down) {			// calibro down?
					Vj = Vc;
					Fine_Sequenza();
					Clear_Vettore_Corrente(); 
				
					Vc.cmd = M256_Cage_UP;	// vettore per eseguire uno svincolo
					agg_nro_vettori();		// inserisci vettore
					probe_is_down = 0;				
					Vc = Vj;
				}
			}
			else {
				Clear_Vettore_Corrente(); // azzera vettore corrente
				return;
			}
		}
	}
	else if(probe_flg == M264_Esegue_Tastatura) {

		Vc.Kinterp_max = Vc.Kinterp_fin = 1.0;
		Vc.flag_assi &= ~cmove_c;// annulla eventuali movimento in CW
		Vc.flag_assi &= ~wmove_c;
	
		if(Vc.cmd == linear_move) {			// se G1
	
			//Elimina il movimento Z se M264, lo mantiene in M264.1
			if(probe_flg == M264_Esegue_Tastatura)
				Vc.flag_assi &= ~zmove_c;	// annulla ev. movimento in Z
	
			probe_is_down=1;
			
			if(probe_chk_down) {			// era stato eseguito un G0 Z?
				//Inscerisce il movimento di controllo contatto
				Vj = Vc;
				Clear_Vettore_Corrente();
				Vc.cmd = ControlloContattoCalibro;		// n, vettore per eseguire un controllo contatto calibro
				Vc.auxfloat = massima_discesa_cage;
				Vc.zid = save_vabs.z;
				agg_nro_vettori();
				probe_chk_down = 0;
				Vc = Vj;	
			}

			//Inserisce il movimento se valido con lettura del valore
			
			if(Vc.flag_assi & XYZABCVW_funct){				// se qualche asse si muove
				if(lunghezza >= 0.00001) {
					Vc.flag_assi |= gage_on_c;	// vettore movimento più lettura calibra
				}
			}
			else{
				Clear_Vettore_Corrente();
				Vc.cmd = LetturaQuotaCalibro;	// vettore per acquisire solo la lettura calibro
				SetNumeroBlocco(&Vc);
			}
		}
		else if(Vc.cmd == linear_jump) {

			Fine_Sequenza();
		
			//In origine qui guardavo Vc.flag_assi, tuttavia la posizione Z delle G1 non viene mai catturata, quindi
			//se l'avvicinamento iniziale e lo svincolo finale sono alla stessa Z ==> la Z al comando di svincolo risulta invariata
			//e Z viene tolta da Vc.flag_assi, con risultato che non fa lo svincolo. Analizzando direttamente function_iso invece
			//prende tutte le variabili dichiarate nel comando G0 le trasforma in G52
			int flag_assi = function_iso; //Vc.flag_assi
		
			if(!flag_assi){
				Clear_Vettore_Corrente(); // azzera vettore corrente
				return;
			}	
		
			//Posiziona gli assi alla posizione assoluta di destinazione come G52!
			//in questo modo effettuerà il movimento pur non conoscendo la posizione
			//iniziale Z futura!
			Vj = Vc;
			Vj.flag_assi = flag_assi;
	

			memset(&Vc, 0x00, sizeof(VETTORE));
			Vc.cmd = G52_non_azzera_giri;
			if(Vj.flag_assi & xmove_c) {
				Vc.xid = vabs.x;
				Vc.flag_assi |= xmove_c;
			}
			if(Vj.flag_assi & ymove_c) {
				Vc.yid = vabs.y;
				Vc.flag_assi |= ymove_c;
			}
			if(Vj.flag_assi & zmove_c) {
				Vc.zid = vabs.z;
				Vc.flag_assi |= zmove_c;
			}
			if(Vj.flag_assi & amove_c) {
				Vc.aid = vabs.a;
				Vc.flag_assi |= amove_c;
			}
			if(Vj.flag_assi & bmove_c) {
				Vc.bid = vabs.b;
				Vc.flag_assi |= bmove_c;
			}
			probe_chk_down++;		// indica che è stato eseguito un G0 Z

		}
	}
	else if(M252_2_Esegue_Tastatura == probe_flg){

		Vc.Kinterp_max = Vc.Kinterp_fin = 1.0;
		Vc.flag_assi &= ~cmove_c;// annulla eventuali movimento in CW
		Vc.flag_assi &= ~wmove_c;
	
		if(Vc.cmd == linear_move) {			// se G1
		
			//Se si muove qualche altro asse oltre a Z ==> comando non eseguibile!
			if(Vc.flag_assi != 0 && (Vc.flag_assi & XYZABCVW_funct) != Z_funct){
				Fault = msg_cmd_non_supportato_tastatura;
				return;
			}
			
			//Effettua movimento di lettura valore
			
			VETTORE_PROBING *v = (VETTORE_PROBING*)&Vc;
			v->cmd = RicercaContattoZProbe3D;
			v->feedrate = velocita_probe_3d;
			v->max_pos_ricerca_z = E_zpi-massima_discesa_z_probe; //converte valore Z ISO in posizione assoluta
			v->sollevamento_z = 0;
			
			//NB: in questo momento le coordinate Z salvate in vabs e vabs0 sono SBAGLIATE!
			//lo stesso accade con altre modalità di tastatura, si ovvia inserendo un movimento di svincolo
			//calcolato come G52 in modo da non usare la posizione vabs
	
			agg_nro_vettori();		// aggiunge il vettore corrente
			Fine_Sequenza();		// controlla se esiste una sequenza attiva
			return;
		}
		if(Vc.cmd == linear_jump) {	
			Fine_Sequenza();
			
			//In origine qui guardavo Vc.flag_assi, tuttavia la posizione Z delle G1 non viene mai catturata, quindi
			//se l'avvicinamento iniziale e lo svincolo finale sono alla stessa Z ==> la Z al comando di svincolo risulta invariata
			//e Z viene tolta da Vc.flag_assi, con risultato che non fa lo svincolo. Analizzando direttamente function_iso invece
			//prende tutte le variabili dichiarate nel comando G0 le trasforma in G52
			int flag_assi = function_iso; //Vc.flag_assi
			
			if(!flag_assi){
				Clear_Vettore_Corrente(); // azzera vettore corrente
				return;
			}	
			
			//Posiziona gli assi alla posizione assoluta di destinazione come G52!
			//in questo modo effettuerà il movimento pur non conoscendo la posizione
			//iniziale Z futura!
			Vj = Vc;
			Vj.flag_assi = flag_assi;
			
			memset(&Vc, 0x00, sizeof(VETTORE));
			Vc.cmd = G52_non_azzera_giri;
			if(Vj.flag_assi & xmove_c) {
				Vc.xid = vabs.x;
				Vc.flag_assi |= xmove_c;
			}
			if(Vj.flag_assi & ymove_c) {
				Vc.yid = vabs.y;
				Vc.flag_assi |= ymove_c;
			}
			if(Vj.flag_assi & zmove_c) {
				Vc.zid = vabs.z;
				Vc.flag_assi |= zmove_c;
			}
			if(Vj.flag_assi & amove_c) {
				Vc.aid = vabs.a;
				Vc.flag_assi |= amove_c;
			}
			if(Vj.flag_assi & bmove_c) {
				Vc.bid = vabs.b;
				Vc.flag_assi |= bmove_c;
			}
			probe_chk_down++;		// indica che è stato eseguito un G0 Z
			agg_nro_vettori();		// aggiunge il vettore corrente
			Fine_Sequenza();		// controlla se esiste una sequenza attiva
			return;
		}
	}

	// --- controllo sequenza vettori --------------


	if(Vc.cmd == linear_move) {			// se G1 in Z
		if(Vc.flag_assi == zmove_c) {
			
			//Controlla se il movimento precedente è un linear_move, altrimenti
			// imposta il movimento come movimento solo Z
			
			if(SqV[SqVIndex(vct_in-1)].cmd != linear_move)
				Vc.cmd = linear_move_Z;
		}
	}
	
	if(Vc.cmd == linear_move) {		// se G1

		// controllo se vettore precedente è G1
		if(vct_in>0 && SqV[SqVIndex(vct_in_prec)].cmd ==linear_move) {

			// vettore precedente in sequenza
			SqV[SqVIndex(vct_in_prec)].cmd = linear_move_seq;
		}

		// sequenza già attiva?
		if(!flag_seq) {
			flag_seq=1;			// attiva la sequenza
			nvis = vct_in;	// n.ro vettore inizio sequenza
		}

		agg_nro_vettori();		// aggiunge il vettore corrente
	}

	else {
		agg_nro_vettori();		// aggiunge il vettore corrente
		Fine_Sequenza();		// controlla se esiste una sequenza attiva
	}
}



/********************************************************************************
	Calcolo della velocità ed accelerazione limite di un asse che si muove
	con un movimento relativo "coseno" nel vettore di movimento globale:
	RITORNA:
		//	- in Amov = MIN(Amov,accelerazione massima asse in livelli/ciclo^2)
		//	- in LimVel = MIN(LimVel,velocità massima asse in livelli/ciclo)
********************************************************************************/
segment("seg_pmco1") void Speed_Limit(int asse, float coseno) {

	float	Atx, LimVelAsse;
	float	abs_cos = fabs(coseno);
	
	//Calcola il fattore di normalizzazione della velocità tra l'asse di riferimento e quello corrente
	float   normalizzazione_fxi = 1;//Fxi_spazio_riferimento/Vx[asse].Fxi;
	
	float maxVel = Vx[asse].mx_Vel;
	float maxAcc = Vx[asse].mx_Acc;
	
	
	//Calcola l'accelerazione e la velocità relativa dell'asse nell'intero movimento
	if(abs_cos < 0.001){
		//Se l'asse si muove poco (praticamente niente), assume abs_cos=0.001 (credo per non introdurre divisioni per 0)
		Atx = maxAcc * 1000.0;
		LimVelAsse = maxVel * 1000.0;
	} else {
		Atx = maxAcc / abs_cos;
		LimVelAsse = maxVel / abs_cos;
	}

	//Accelerazione limite asse in livelli/ciclo^2
	Atx = (float)((double)Atx * Vx[asse].Fxi * normalizzazione_fxi / (50000.*50000.));
	
	//Velocità limite asse in livelli/ciclo
	LimVelAsse = LimVelAsse * Vx[asse].Fxi * normalizzazione_fxi / 50000;
	
	if(Amov == 0.0 || Amov > Atx)
		Amov = Atx;

	if((LimVel == 0.0) || (LimVel > LimVelAsse)) {
		LimVel = LimVelAsse;
	}
}


segment("pm_sdram") void Clear_Vettore_Corrente(void) {
	
	memset(&Vc, 0x00, sizeof(VETTORE)); // azzera vettore corrente
}

segment("pm_sdram") void SetNumeroBlocco(VETTORE* v){
	if(v && (function_iso & N_funct)){
		v->flag_assi|= N_funct;
		v->nLine = N_value;
	}
}

