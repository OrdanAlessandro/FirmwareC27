//--------------------------------------
//	Interpolazione Elicoidale Iso.c
//--------------------------------------

segment("pm_sdram") int InterpolazioneElicoidale(void) {

	//Verifica fattibilità in funzione delle modalità di tastatura attive
	if(	probe_flg == M252_Esegue_Tastatura ||
		probe_flg == M252_1_Esegue_Tastatura ||
		probe_flg == M252_2_Esegue_Tastatura ||
		probe_flg == M254_Esegue_Tastatura ||
		probe_flg == M264_Esegue_Tastatura) 
	{
		Fault = msg_cmd_non_supportato_tastatura;
		return Fault;
	}

	//Ottiene la posizione assoluta ISO per ciascuna variabile
	if(!valori_relativi) {
		//I valori sono già assoluti
		if(function_iso & X_funct) viso.x = X_value;
		if(function_iso & Y_funct) viso.y = Y_value;
		if(function_iso & Z_funct) viso.z = Z_value;
		if(function_iso & A_funct) viso.a = A_value * sgA;
		if(function_iso & B_funct) viso.b = B_value * sgB;
		if(function_iso & C_funct) viso.c = C_value * sgC;
		if(function_iso & V_funct) viso.v = V_value * sgV;
		if(function_iso & W_funct) viso.w = W_value * sgW;
	}
	else {
		//Ottiene i valori assoluti sommando variazioni alla posizione corrente
		if(function_iso & X_funct) viso.x += X_value;
		if(function_iso & Y_funct) viso.y += Y_value;
		if(function_iso & Z_funct) viso.z += Z_value;
		if(function_iso & A_funct) viso.a += A_value * sgA;
		if(function_iso & B_funct) viso.b += B_value * sgB;
		if(function_iso & C_funct) viso.c += C_value * sgC;
		if(function_iso & V_funct) viso.v += V_value * sgV;
		if(function_iso & W_funct) viso.w += W_value * sgW;
	}
	
	viso.flag |= (function_iso & XYZABCVW_funct);
	
	//Parte dalla posizione ISO corrente
	V9 dil = viso;
	
	//Somma eventuale offset globale accessorio in uso
	dil.x+=E_offset_X;
	dil.y+=E_offset_Y;
	
	//trasforma in coordinate assolute macchina
	V9 vabs1 = vabs0;
	
	if(function_iso & X_funct) vabs1.x=dil.x+E_xpi;
	if(function_iso & Y_funct) vabs1.y=dil.y+E_ypi;
	if(function_iso & Z_funct) vabs1.z=E_zpi-dil.z;
	if(function_iso & A_funct) vabs1.a=dil.a+E_api;
	if(function_iso & B_funct) vabs1.b=dil.b+E_bpi;
	if(function_iso & C_funct) vabs1.c=dil.c+E_cpi;
	if(function_iso & V_funct) vabs1.v=dil.v+E_vpi;
	if(function_iso & W_funct) vabs1.w=dil.w+E_wpi;
	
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
		return Fault;
	}
	
	V3 c;
	float raggio,Angi,Angt,lunghezza_arco,R_mov,Z_rel;
	int t;
	
	switch (Piano_lavoro) {
	case 17:{
			//Piano XY
			
			Amov = fmin(Vx[Ax].mx_Acc * Vx[Ax].Fxi,Vx[Ay].mx_Acc * Vx[Ay].Fxi)/(50000.*50000.);
			//Ottiene la velocità in livelli/ciclo
			LimVel = fmin(Vx[Ax].mx_Vel*Vx[Ax].Fxi,Vx[Ay].mx_Vel*Vx[Ay].Fxi)/ 50000.;
			
		c.x = I_value;
		c.y = J_value;
		c.z = 0;

			//ijk	
			if(IJK_assoluti){
			//Calcola IJ relativi
			I_value = c.x-vabs0.x;
			J_value = c.y-vabs0.y;
		}
		else{
			//Calcola centro assoluto
			c.x+=vabs0.x;
			c.y+=vabs0.y;
			}
			
		raggio = sqrtf((I_value*I_value) + (J_value*J_value));
			
	    Angi = atan2((vabs0.y - c.y),(vabs0.x - c.x));	// angolo iniziale
		    if(Angi<0) Angi = Angi + PI2;
	    if(G_code==12) Angt = PI2;							// angolo totale per giro 360°
	    else Angt = -PI2;

			Vc.cmd = linear_move;
			Vc.flag_assi = int_circolare_c;
			if(G_code==12) Vc.flag_assi |= int_oraria_c;
			
		lunghezza_arco = fabs(Angt * raggio * Vx[Ax].Fxi);
			lunghezza = lunghezza_arco*lunghezza_arco;

			Vc.flag_assi |= xmove_circolare_c;
			Vc.flag_assi |= ymove_circolare_c;

		Vc.inv_radius = 1. / (raggio * Vx[Ax].Fxi);		// 1/raggio in livelli
			Vc.angolo_i = Angi;					// angolo iniziale

		Vc.xid = c.x * Vx[Ax].Fxi;
		Vc.yid = c.y * Vx[Ay].Fxi;

			Vc.Acc = Amov * Fix_velocita_riferimento;
			Vc.Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
	
			Vc.Vmt = LimVel;
			Vc.Vim = Vc.Vfm = vin;				// vel.iniziale = vel.finale

		Vc.posx_f = Vc.posx_i = vabs0.x;		// pos. iniziale e finale x in mm
		Vc.posy_f = Vc.posy_i = vabs0.y;		// pos. iniziale e finale y in mm
			
		Vc.raggio = raggio;					// raggio in mm
			
		Vc.centrox = c.x;					// centro x in mm
		Vc.centroy = c.y;					// centro y in mm
		Vc.centroz = c.z;					// centro z in mm
						
			Vc.Kinterp_max = Vc.Kinterp_fin = 1.0;

			
// --- asse Z ---------------------------

		//Invertire il segno! Siamo in coordinate assolute!
		vabs1.z += -ApplicaMappatura(c.x-E_xpo,c.y-E_ypo);	
			
			//Verifico asse fuori limite per il movimento Z completo
			function_iso &= Z_funct_clear;
		Asse_Fuori_Limite(Az, vabs1.z);
			Vp = Vc;	// salva il vettore
			float save_lunghezza = lunghezza;

		V9 vdelta;
		V9_Difference(&vabs1,&vabs0,&vdelta);
		V9_Division(&vdelta,(float)T_value,&vdelta);
		
	    for(t=1; t<=T_value; t++){
		    	Vc = Vp;		// ripristina il vettore
		    	lunghezza = save_lunghezza;
		    	
	    	vabs1.z = vabs0.z+vdelta.z*t;
	    	
	    	Vc.posz_i = vabs.z;		// pos. iniziale z in mm
			Vc.posz_f = vabs1.z;		// pos. finale z in mm
	    	
			R_mov = vabs1.z - vabs.z;
				if(R_mov != 0.0) {
					Vc.flag_assi|= zmove_c;
				Vc.zid = vabs.z * Vx[Az].Fxi;
					Z_rel = R_mov * Vx[Az].Fxi;
				vabs.z = vabs1.z;
				Speed_Limit(Az, Vc.cosz);
					lunghezza+=Z_rel*Z_rel;
				}
				
				// lunghezza del vettore in impulsi motore
				lunghezza = sqrtd(lunghezza);
				Vc.len  = (int) (lunghezza + 0.5);
   				inv_lunghezza = 1.0 / lunghezza;
   				Vc.cosx = lunghezza_arco * inv_lunghezza;
    			Vc.cosz = Z_rel * inv_lunghezza;
    			
				// controllo se vettore precedente è linear_move
			if(vct_in>0 && SqV[SqVIndex(vct_in_prec)].cmd ==linear_move) {

				SqV[SqVIndex(vct_in_prec)].cmd = linear_move_seq;		// vettori in sequenza

					if(!flag_seq) {				// sequenza attiva?
						flag_seq=1;
						nvis = vct_in-1;
					}
				}

				agg_nro_vettori();
		    }

		    //Attenzione! Azzeriamo il vettore Vc perchè l'unico posto dove viene fatto è in agg_nro_vettori,
		    memset(&Vc, 0x00, sizeof(VETTORE)); // azzera vettore corrente
		    
		break;}
}

	//Attenzione! Salva qui il valore finale dell posizione assoluta pre-correzione
	vabs0 = vabs1;
	
	function_iso &= ~(X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct|V_funct|W_funct|U_funct);
	function_iso &= ~(I_funct|J_funct|K_funct|R_funct|T_funct);
	
	return Fault;
}
