//--------------------------------------
//	Interpolazione Circolare Iso
//--------------------------------------
void InterpolazioneCircolareAbs(V9 *pt,V3 *c,float raggio,float Angi,float Angf,int function_iso);
void InterpolazioneLineareAbs(V9 *pt,int function_iso);

segment("pm_sdram") int InterpolazioneCircolare(V9 *dil,double I_value,double J_value,double K_value){

	//trasforma in coordinate assolute macchina
	V9 vabs1 = vabs0;
	float *ipt0 = (float*)&vabs0;
	float *ipt1 = (float*)&vabs1;
	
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
		return 1;
	}

	//Calcola punto iniziale, finale e centro dell'arco in coordinate macchina
	float Ia,Ib;	//Punto iniziale arco
	float Fa,Fb;	//Punto finale arco
	float Ca,Cb;	//Centro dell'arco
	float Ja,Jb;	//Offset tra punto iniziale e centro cerchio
	float	Angi;			// angolo iniziale
	float	Angf;			// angolo finale
	float Angt;			// angolo totale
	float raggio;
	
	//Identifica per i diversi piani il punto iniziale e finale dell'arco e gli offset
	switch (Piano_lavoro) {
	case 17:	//PIANO XY
		//Inizio dell'arco
		Ia = vabs0.x;			
		Ib = vabs0.y;
		//Fine dell'arco
		Fa = vabs1.x;			
		Fb = vabs1.y;
		//Offset del centro
		Ja = I_value;
		Jb = J_value;
		break;
	case 18:	//PIANO XZ
		//Inizio dell'arco
		Ia = vabs0.x;			
		Ib = vabs0.z;
		//Fine dell'arco
		Fa = vabs1.x;			
		Fb = vabs1.z;
		//Offset del centro
		Ja = I_value;
		Jb = K_value;
		break;
	case 19:	//PIANO YZ
		//Inizio dell'arco
		Ia = vabs0.y;			
		Ib = vabs0.z;
		//Fine dell'arco
		Fa = vabs1.y;			
		Fb = vabs1.z;
		//Offset del centro
		Ja = J_value;
		Jb = K_value;
		break;		
	}
			
	if(fabs(Ia-Fa)<0.00001) Ia = Fa;
	if(fabs(Ib-Fb)<0.00001) Ib = Fb;
			
	//Calcola il centro dell'arco
			if(function_iso & R_funct){
		//Il comando arco specifica il raggio ==> calcola il centro
		raggio = R_value;
				//Distanza tra punto iniziale e finale
		float dist = sqrt((Ia-Fa)*(Ia-Fa)+(Ib-Fb)*(Ib-Fb));
		float delta = raggio*raggio-dist*dist/4;
		if(delta<0)
			//Errore
			return 1;

				//Calcola la lunghezza del vettore che congiunge punto medio di p0->p1 al centro arco
		float h=sqrt(delta);
		if(raggio<0) h=-h;
				if(G_code==2)
					//Arco Orario: da una rapida analisi si vede che va invertito il segno di h
					h=-h;
					
				//Calcola il centro
		Ca=-h*(Fb-Ib)/dist + (Fa+Ia)/2;
		Cb=h*(Fa-Ia)/dist+ (Fb+Ib)/2;
		raggio = fabs(raggio);
			}
			else{
				//ijk	
		//Calcola il centro
		Ca = Ia + Ja;
		Cb = Ib + Jb;
		raggio = sqrtf((Ja*Ja) + (Jb*Jb));
				}
				
	//Imposta il centro assoluto dell'arco
	V3 c;
	c.x = vabs0.x;
	c.y = vabs0.y;
	c.z = vabs0.z;
	
	switch (Piano_lavoro) {
	case 17:	//PIANO XY
		c.x = Ca;			
		c.y = Cb;
		break;
	case 18:	//PIANO XZ
		c.x = Ca;
		c.z = Cb;
		break;
	case 19:	//PIANO YZ
		c.y = Ca;
		c.z = Cb;
		break;		
			}

    Angi = atan2((Ib - Cb),(Ia - Ca));	// angolo iniziale
    Angf = atan2((Fb - Cb),(Fa - Ca));	// angolo finale

		    if(Angi<0) Angi = Angi + PI2;
		    if(Angf<0) Angf = Angf + PI2;

		    switch (G_code) {
		case 2:            					// interpolazione circolare oraria: Angt<0
	        if(Angi >= Angf) Angt = Angi - Angf;
			        else Angt = PI2 - Angf + Angi;
				break;

		case 3:								// interpolazione circolare anti oraria: Angt>0
			        if(Angf >= Angi) Angt = Angf - Angi;
				    else Angt = PI2 - Angi + Angf;
				break;
		    }

	float arco = fabs(Angt * raggio);
		    
	if(arco <0.0001){
				//Condizione anomala di arco estremamente piccolo: vi possono essere due situazioni:
				//- Circonferenza completa se i punti iniziali e finali coincidono
				//- Segmento verso il punto finale se punti iniziali e finali non coincidono
		if(fabs(Ia-Fa)<0.0001 && fabs(Ib-Fb)<0.0001)
					Angt = PI2;
				else{
					//Sostituisce l'arco con un segmento verso il punto finale
					Vc.cmd = linear_move;
			InterpolazioneLineare(dil);
			return 0;
				}
			}

	if(G_code==2) Angt=-Angt;

	 //Calcola l'angolo finale sulla base dell'angolo totale in modo che siano
    //correlati correttamente
    Angf = Angi+Angt;
	
	//Scompone il movimento se necessario
	int asse,num_sudd = 1;
	float delta;
	int n;
			
	//Scompone archi di ampiezza > 90°
	n = (int)(fabs(Angt/(M_PI/2))+0.5);
	num_sudd = max(num_sudd,n);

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
		delta = arco;
		if(delta > Map_Lastra.risxy){
			n = (int)(delta/Map_Lastra.risxy)+1;
			num_sudd = max(num_sudd,n);
		}
	}

//---------------------ANALISI TRASFORMAZIONI E VALUTAZIONE ESPLOSIONE ARCO-----------------

	//Verifica se è necessario esplodere in segmenti
	bool esplode = false;
		    
	n = VerificaScomposizioneMovimento(&vabs0,&vabs1);
	if(n>1){
		num_sudd = max(num_sudd,n);
		esplode = true;
	}
		    
	//Se è abilitato il piano inclinato esplode sempre!
	if(flag_piano_inclinato) esplode = true;

	//Infine verifica caso di arco degenere: raggio -> inf che causa errori di 
	//interpolazione per scarsa precisione float 32bit. Con raggio>10000
	//arriva a 0.001 come massimimo numero di cifre dopo la virgola
	if(raggio>10000) esplode=true;
	
	if(esplode){
		//Deve esplodere in segmenti in quanto non è possibile l'interpolazione circolare!
		long double cos_val = ((long double)raggio-0.0002)/raggio;
		float error = 2*acosd(cos_val);

		if(error){
			n = (int)fabs(Angt/error);
			num_sudd = max(num_sudd,n);
		}
		//E imposta almeno due suddivisioni!
		num_sudd = max(num_sudd,2);
	}

	if(num_sudd>1){

		//Attende di avere abbastanza spazio per esplodere l'arco
		while((nro_max_vettori - vct_tot) <= num_sudd){
			esegue_dati_iso();
			Check_Allarmi(chk_emergenza |
				  chk_selettore |
				  chk_drive|
				  chk_encoder|
				  chk_user|
				  chk_inverter,
				  chk_vuoto|
				  chk_spindle|
				  chk_rpm|
				  chk_pressione);
		}
		
		V9 vdelta;
		V9 save_vabs1 = vabs1;

	    float deltaAng = Angt / (float)num_sudd;
		float AngPrec = Angi;
		float Angc;
		int n;
		      
		V9_Difference(&vabs1,&vabs0,&vdelta);
		V9_Division(&vdelta,(float)num_sudd,&vdelta);
		    	
		for(n=1; n<num_sudd; n++) {
			Angc = (deltaAng * (float)n) + Angi;

			switch (Piano_lavoro) {
			case 17:
				//Interpolazione sul piano XY
				vabs1.x = c.x + (raggio * cos((double)Angc));
				vabs1.y = c.y + (raggio * sin((double)Angc));
			    vabs1.z = vabs0.z+vdelta.z*n;
			    break;
			case 18:
				//Interpolazione sul piano XZ
				vabs1.x = c.x + (raggio * cos((double)Angc));
				vabs1.z = c.z + (raggio * sin((double)Angc));
			    vabs1.y = vabs0.y+vdelta.y*n;
			    break;
			case 19:
			    //Interpolazione sul piano YZ
			    vabs1.y = c.y + (raggio * cos((double)Angc));
				vabs1.z = c.z + (raggio * sin((double)Angc));
			    vabs1.x = vabs0.x+vdelta.x*n;
			    break;
			}
			//Altre variabili
			vabs1.a = vabs0.a+vdelta.a*n;
			vabs1.b = vabs0.b+vdelta.b*n;
			vabs1.c = vabs0.c+vdelta.c*n;
			vabs1.v = vabs0.v+vdelta.v*n;
			vabs1.w = vabs0.w+vdelta.w*n;

			Vc.cmd = linear_move;
			
			if(esplode)
				InterpolazioneLineareAbs(&vabs1,function_iso);
			else		
				InterpolazioneCircolareAbs(&vabs1,&c,raggio,AngPrec,Angc,function_iso);
			
			AngPrec = Angc;
			
			Check_Allarmi(chk_emergenza |
				  chk_selettore |
				  chk_drive|
				  chk_encoder|
				  chk_user|
				  chk_inverter,
				  chk_vuoto|
				  chk_spindle|
				  chk_rpm|
				  chk_pressione);
				  
			if(Fault) return Fault;
				}

		//Punto finale
	 	vabs1 = save_vabs1;
	 	Angi = AngPrec;
			}
		
	//Attenzione! Salva qui il valore finale dell posizione assoluta pre-correzione
	vabs0 = vabs1;
		    
	Vc.cmd = linear_move;
			
	if(esplode)
		InterpolazioneLineareAbs(&vabs1,function_iso);
	else
		InterpolazioneCircolareAbs(&vabs1,&c,raggio,Angi,Angf,function_iso);

	function_iso &= ~(X_funct|Y_funct|Z_funct|A_funct|B_funct|C_funct|V_funct|W_funct|U_funct);
	function_iso &= ~(I_funct|J_funct|K_funct|R_funct);
	return 0;
}		

			
segment("pm_sdram") void InterpolazioneCircolareAbs(V9 *pt,V3 *c,float raggio,float Angi,float Angf,int function_iso){
			
	float 	R_mov, X_rel, Y_rel, Z_rel, B_rel, A_rel, C_rel, W_rel,U_rel,V_rel;
	float   lunghezza = 0;
	float   lunghezza_arco = 0;	//Lunghezza arco in livelli
	float 	Angt = Angf-Angi;
		
	LimVel = Amov = 0;
			
	V9 save_vabs = vabs;

	//Se la riga definisce il numero blocco, lo salva nel flag assi e nel suo parametro vettore
	SetNumeroBlocco(&Vc);

			
	//Applica correzione offset:

	// --- correzione Z da mappatura, piano inclinato: la applica prima delle altre in quanto
	//     viene coinvolta la posizione dell'utensile
					
	//Non è ovvio che non si tratta di un linear_jump???
	if(Vc.cmd != linear_jump){
		float deltaz = ApplicaMappatura(pt->x-E_xpo,pt->y-E_ypo);
		//Non gestisco il piano inclinato in quanto se abilitato gli archi vengono esplosi!
		deltaz += ApplicaDataProbing();
		deltaz = -deltaz;	//Invertire il segno! Siamo in coordinate assolute!
		if(deltaz){
			pt->z += deltaz;
			c->z += deltaz;
			function_iso |=	Z_funct;
			}
				}
				
	float offs_x=0;
	float offs_y=0;
	float offs_z=0;
	
	int assi = ApplicaCompensazione(pt,&offs_x,&offs_y,&offs_z);
	
	if(assi & X_funct){
		pt->x += offs_x;
		c->x += offs_x;
		function_iso |=	X_funct;
	}
	if(assi & Y_funct){
		pt->y += offs_y;
		c->y += offs_y;
		function_iso |=	Y_funct;
	}
	if(assi & Z_funct){
		pt->z += offs_z;
		c->z += offs_z;
		function_iso |=	Z_funct;
			}

	switch (Piano_lavoro) {
	case 17:
		//PIANO XY
		if(G_code==2) Vc.flag_assi |= int_oraria_c;

		//Ottiene l'accelerazione in livelli/ciclo^2
		Amov = fmin(Vx[Ax].mx_Acc * Vx[Ax].Fxi,Vx[Ay].mx_Acc * Vx[Ay].Fxi)/(50000.*50000.);

		//Ottiene la velocità in livelli/ciclo
		LimVel = fmin(Vx[Ax].mx_Vel*Vx[Ax].Fxi,Vx[Ay].mx_Vel*Vx[Ay].Fxi)/ 50000.;
		
		lunghezza_arco = fabs(Angt * raggio * Vx[Ax].Fxi);
		lunghezza = lunghezza_arco*lunghezza_arco;
		
		Vc.flag_assi |= xmove_circolare_c;
		Vc.flag_assi |= ymove_circolare_c;

		//Vc.radius = Raggio;// * Vx[Ax].Fxi;	// raggio dell'arco in livelli
		Vc.inv_radius = 1. / (raggio * Vx[Ax].Fxi);		// 1/raggio in livelli
		Vc.angolo_i = Angi;					// angolo iniziale

		Vc.xid = c->x * Vx[Ax].Fxi;
		Vc.yid = c->y * Vx[Ay].Fxi;
		
		vabs.x = pt->x;
		vabs.y = pt->y;
	    
	    //Eventuale Z con interpolazione elicoidale
	    if(function_iso & Z_funct) {
			Asse_Fuori_Limite(Az, pt->z);
			R_mov = pt->z - vabs.z;
			if(R_mov != 0.0) {
				Vc.flag_assi|= zmove_c;
				Vc.zid = vabs.z * Vx[Az].Fxi;
				Z_rel = R_mov * Vx[Az].Fxi;
				lunghezza += (Z_rel * Z_rel);
			}
			vabs.z = pt->z;
		    }

		break;

	case 18:
		//Piano XZ: NB la convenzione è sempre quardando il piano dalla direzione +
		//nell'asse di rotazione, Y in questo caso (asse X+ che punta a SX): la rotazione apparirà inversa
		//guardando il piano con l'asse X+ a DX
		if(G_code==3) Vc.flag_assi |= int_oraria_c;
		
		//Ottiene l'accelerazione in livelli/ciclo^2
		Amov = fmin(Vx[Ax].mx_Acc * Vx[Ax].Fxi,Vx[Az].mx_Acc * Vx[Az].Fxi)/(50000.*50000.);
		//Ottiene la velocità in livelli/ciclo
		LimVel = fmin(Vx[Ax].mx_Vel*Vx[Ax].Fxi,Vx[Az].mx_Vel*Vx[Az].Fxi)/ 50000.;

		lunghezza_arco = fabs(Angt * raggio * Vx[Ax].Fxi);
			lunghezza = lunghezza_arco*lunghezza_arco;

			Vc.flag_assi |= xmove_circolare_c;
			Vc.flag_assi |= zmove_circolare_c;

			//Vc.radius = Raggio;// * Vx[Ax].Fxi;	// raggio dell'arco in livelli
		Vc.inv_radius = 1. / (raggio * Vx[Ax].Fxi);		// 1/raggio in livelli
			Vc.angolo_i = Angi;					// angolo iniziale

		Vc.xid = c->x * Vx[Ax].Fxi;
		Vc.zid = c->z * Vx[Az].Fxi;

		vabs.x = pt->x;
		vabs.z = pt->z;
		    
		    //Eventuale Y con interpolazione elicoidale
		    if(function_iso & Y_funct) {
			Asse_Fuori_Limite(Ay, pt->y);
			R_mov = pt->y - vabs.y;
				if(R_mov != 0.0) {
					Vc.flag_assi|= ymove_c;
				Vc.yid = vabs.y * Vx[Ay].Fxi;
					Y_rel = R_mov * Vx[Ay].Fxi;
					lunghezza+=Y_rel*Y_rel;
				}
			vabs.y = pt->y;
			}
			break;

		case 19:
			//Piano YZ
			if(G_code==2) Vc.flag_assi |= int_oraria_c;
			
			//Ottiene l'accelerazione in livelli/ciclo^2
			Amov = fmin(Vx[Ay].mx_Acc * Vx[Ay].Fxi,Vx[Az].mx_Acc * Vx[Az].Fxi)/(50000.*50000.);
			//Ottiene la velocità in livelli/ciclo
			LimVel = fmin(Vx[Ay].mx_Vel*Vx[Ay].Fxi,Vx[Az].mx_Vel*Vx[Az].Fxi)/ 50000.;
			
		lunghezza_arco = fabs(Angt * raggio * Vx[Ax].Fxi);
			lunghezza = lunghezza_arco*lunghezza_arco;

			Vc.flag_assi |= ymove_circolare_c;
			Vc.flag_assi |= zmove_circolare_c;

		Vc.inv_radius = 1. / (raggio * Vx[Ax].Fxi);		// 1/raggio in livelli
			Vc.angolo_i = Angi;					// angolo iniziale

		Vc.yid = c->y * Vx[Ay].Fxi;
		Vc.zid = c->z * Vx[Az].Fxi;

		vabs.y = pt->y;
		vabs.z = pt->z;
		    
		    //Eventuale X con interpolazione elicoidale
		    if(function_iso & X_funct) {
	    	Asse_Fuori_Limite(Ax, pt->x);
			R_mov = pt->x - vabs.x;
				if(R_mov != 0.0) {
				Vc.flag_assi|= xmove_c;
				Vc.xid = vabs.x * Vx[Ax].Fxi;
				X_rel = R_mov * Vx[Ax].Fxi;
					lunghezza+=X_rel*X_rel;
				}
			vabs.x = pt->x;
			}
			break;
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
		VerificaLimitiCircle(&save_vabs,&vabs,c,raggio,Piano_lavoro,Angi,Angf);

// --- Vettore ---------------------------

	// lunghezza del vettore in impulsi motore
	lunghezza = sqrtd(lunghezza);

	if(!probe_flg) {						// se tastatura non attiva
		if(lunghezza <= 0.00001)
			return;	// se movimento nullo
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
	
	//Memorizza rispettivamente in cosx e cosy il coseno direttore x ricavare la lunghezza dell'arco dal vettore
	//cosx nel caso di arco XY o XZ, cosy nel caso di arco YZ
	if(Vc.flag_assi & xmove_circolare_c)
		Vc.cosx = lunghezza_arco * inv_lunghezza;
	else
		Vc.cosy = lunghezza_arco * inv_lunghezza;
	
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

	Vc.cmd = linear_move;
	Vc.flag_assi |= int_circolare_c;

	Vc.Kinterp_max = Vc.Kinterp_fin = 1.0;
	
	//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
	Vc.Acc = Amov * Fix_velocita_riferimento;
	//Accelerazione utilizzata a denominatore per il calcolo dello spazio di
	//accelerazione, mm/s^2
	Vc.Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
	
	//velocita in livelli/ciclo
	Vc.Vmt = LimVel;
	
	//Conversione velocità in mm/s rispetto asse X
	Vc.Vmt = Vc.Vmt*Fix_velocita_riferimento;
	Vc.Vim = Vc.Vfm = vin;

	Vc.posx_i = save_vabs.x;			// pos. iniziale x in mm
	Vc.posy_i = save_vabs.y;			// pos. iniziale y in mm
	Vc.posz_i = save_vabs.z;	
	
	Vc.posx_f = vabs.x;			// pos. finale x in mm
	Vc.posy_f = vabs.y;			// pos. finale y in mm
	Vc.posz_f = vabs.z;
	
	Vc.raggio = raggio;		// raggio in mm
	
	Vc.centrox = c->x;		// centro x in mm
	Vc.centroy = c->y;		// centro y in mm
	Vc.centroz = c->z;		// centro z in mm
	
	// controllo se vettore precedente è linear_move
	if(SqV[SqVIndex(vct_in-1)].cmd ==linear_move) {

		SqV[SqVIndex(vct_in-1)].cmd = linear_move_seq;		// vettori in sequenza

		if(!flag_seq) {				// sequenza attiva?
			flag_seq=1;
			nvis = vct_in-1;
		}
	}
	
	agg_nro_vettori();
}
	
			
