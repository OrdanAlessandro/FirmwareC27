//--------------------------------------
//	Elab_iso.c
//--------------------------------------

segment("dm_sdram") V9 push_vabs;
segment("dm_sdram") V9 push_vabs0;

segment("pm_sdram") void PushPosAbs(void){
	push_vabs = vabs;
	push_vabs0 = vabs0;
}

segment("pm_sdram") void PopPosAbs(void){
	vabs = push_vabs;
	vabs0 = push_vabs0;
}


segment("pm_sdram") void UpdatePosIso(int function){
	//Ricalcola le posizioni iso da quelle assolute
	if(function & X_funct){
		viso.x = vabs.x - E_xpi;
	}
	if(function & Y_funct){
		viso.y = vabs.y - E_ypi;
	}
	if(function & Z_funct){
		viso.z = E_zpi - vabs.z;
	}
	if(function & A_funct){
		viso.a = vabs.a - E_api;
	}
	if(function & B_funct){
		viso.b = vabs.b - E_bpi;
	}
	if(function & C_funct){
		viso.c = vabs.c - E_cpi;
	}
	if(function & V_funct){
		viso.v = vabs.v - E_vpi;
	}
	if(function & W_funct){
		viso.w = vabs.w - E_wpi;
	}
}



segment("pm_sdram") void SetPosAbs9(int function,V9 *pos){
	int a;
	for(a=0;a<=Aw;a++){
		
		if(function & (X_funct<<a)){
			Asse_Fuori_Limite(a, (&pos->x)[a]);
			(&vabs.x)[a] = (&vabs0.x)[a] = (&pos->x)[a];
			//Il settaggio di una posizione assoluta invalida automaticamente
			//la corrispondente posizione ISO
			viso.flag &= ~(X_funct<<a);
		}	
	}
}



segment("pm_sdram") void SetPosAbs(int axis,float value){
	if(Ax<=axis && axis<=Aw){
		((float*)(&vabs))[axis]=value;
		((float*)(&vabs0))[axis]=value;
		//Il settaggio di una posizione assoluta invalida automaticamente
		//la corrispondente posizione ISO
		viso.flag &= ~(X_funct<<axis);
	}
}


// --------------------------------------------------------------
// void agg_nro_vettori(void)
// aggiorna: il n.ro totale di vettori pronti in fifo (vct_tot)
//			 il puntatore di inserimento (vct_in)
// --------------------------------------------------------------
segment("pm_sdram") void agg_nro_vettori(void) {
		
	Vc.nro_blocco_iso = nro_riga_iso;	// associa il numero di riga iso al vettore
	SqV[vct_in] = Vc;					// vettore corrente in sequenza
	vct_tot++;							// aggiorna totale vettori

	
	//01/12/2025 aggiunto flag_seq_elab nella valutazione: precedentemente non c'era e a causa di
	//ciò poteva capitare che se una sequenza di G1 veniva interrotta da una G52 Z0 (vedi caso di
	//svincoli eccessivi in PigrecoGold, una successiva sequenza di G0 poteva agganciarsi alla precedense
	//seq. di G1 riducendone la velocità.
	//Valutando anche flag_seq_elab  chiude su agg_nro_vettori eventuali sequenze attive che non
	//devono continuare
	if(flag_seq || flag_seq_elab) {							// seq attiva?
		if(Vc.cmd != linear_move)
			Fine_Sequenza();
		else {
			int count = vct_in - nvis;
			if(count<0) count+=nro_max_vettori;
			if(count >= nro_min_vettori_seq)
				Continua_Sequenza();
		}
	}

	vct_in_prec = vct_in;
	vct_in++;							// aggiorna pnt inserimento vettori

	memset(&Vc, 0x00, sizeof(VETTORE)); // azzera vettore corrente

	if(vct_in==nro_max_vettori) vct_in = 0;	// ricircola il buffer vettori
}

// --------------------------------------------------------------
// Fine sequenza
segment("pm_sdram") void Fine_Sequenza(void) {
	if(flag_seq || flag_seq_elab)
		AnalizeCurve(true);
			
	flag_seq = 0;
	flag_seq_elab = 0;

}


// --------------------------------------------------------------
// Continua sequenza

segment("pm_sdram") void Continua_Sequenza(void) {
	if(!flag_seq)
		return;
		
	AnalizeCurve(false);
	//Sblocca la sequenza
	flag_arresto_sequenza = 0;
	flag_seq = 0;
	flag_seq_elab = 1;
}
// -----------------------------------------------------------
// controllo dei movimenti angolari superiori a 720°
// se è attiva la mappatura, divide i movimenti G1 XY
// secondo la risoluzione di mappatura

segment("pm_sdram") void analisi_vettori(void) {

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
	
	//Applica trasformazione nel piano
	if(Matrix_Enabled(&isoTrans1)){
		
		//Se la trasformazione è una rotazione e l'accessorio corrente è orientabile,
		//potrebbe in questo contesto ruotare anche l'asse di posizionamento dell'accessorio
		
		V3 tmp = {dil.x,dil.y,dil.z};
		Matrix_Transform(&isoTrans1,&tmp.x,&tmp.y,&tmp.z);
		
		dil.x = tmp.x;
		dil.y = tmp.y;
		dil.z = tmp.z;
		
		//Solo per alcuni dispositivi deve valutare se la trasformazione introduce rotazioni, nel qual
		//caso deve ruotare anche l'angolo dell'asse del dispositivo
		switch(E_ngm) {
		case UC_DIALAMA:
		case UC_DIASTD_A:
		case UC_DIASTD_B:
		case UC_DIASTD_C:
		case UC_DIACU:
		case UC_GUILLOCHER:{
			if(!Matrix_HasRotation(&isoTrans1))
			break;
			
			V3 vangle = {1,0,0};
			Matrix_TransformW(&isoTrans1,&vangle.x,&vangle.y,&vangle.z,0);
			
			//Valuta l'angolo della componente XY di vangle
			double rotation = V3_GetAngle(&vangle);
			
			switch(E_ngm) {
			case UC_DIALAMA:
			case UC_DIASTD_C:
			case UC_DIACU:
				//Asse C
				dil.c += Rad2Deg(rotation);
				function_iso |= C_funct;
				break;
				
			case UC_DIASTD_A:
				//Asse A
				dil.a += Rad2Deg(rotation);
				function_iso |= A_funct;
				break;
				
			case UC_DIASTD_B:
				//Asse B
				dil.b += Rad2Deg(rotation);
				function_iso |= B_funct;
				break;
		
			case UC_GUILLOCHER:
				//Asse W
				dil.w += Rad2Deg(rotation);
				function_iso |= W_funct;
				break;
			}
		
			break;}
		}
			
		function_iso |= X_funct;
		function_iso |= Y_funct;
		if(viso.flag & Z_funct)
			function_iso |= Z_funct;
	}
	
	//Somma eventuale offset globale accessorio in uso
	dil.x+=E_offset_X;
	dil.y+=E_offset_Y;
	
	//Ottiene la posizione ISO corrente, quindi effettua interpolazione lineare
	InterpolazioneLineare(&dil);
}
	
	
segment("pm_sdram") int analisi_vettori_interpolazione_circolare(void) {
	int i;
	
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
	
		
	float deltaCentroX = I_value;
	float deltaCentroY = J_value;
	float deltaCentroZ = K_value;
	
	
	if(IJK_assoluti){
		//Rendo offset relativi
		deltaCentroX-=viso.x;
		deltaCentroY-=viso.y;
		deltaCentroZ-=viso.z;
	}
	
		//Applica trasformazione nel piano
	if(Matrix_Enabled(&isoTrans1)){
		
		if(Piano_lavoro!=17 || !Matrix_IsXYTransform(&isoTrans1)){
			//Piano dell'arco != XY o trasformazione di Z al momento non supportato!
			//Andrebbe esploso l'arco a questo livello!
			Fault = msg_funz_indisponibile;
			return Fault;	
		}
		
		Matrix_Transform(&isoTrans1,&dil.x,&dil.y,NULL);
		
		if(viso.x != dil.x) function_iso |= X_funct;
		if(viso.y != dil.y) function_iso |= Y_funct;
		
		Matrix_TransformW(&isoTrans1,&deltaCentroX,&deltaCentroY,NULL,0);		
		
		
		//Solo per alcuni dispositivi deve valutare se la trasformazione introduce rotazioni, nel qual
		//caso deve ruotare anche l'angolo dell'asse del dispositivo
		switch(E_ngm) {
		case UC_DIALAMA:
		case UC_DIASTD_A:
		case UC_DIASTD_B:
		case UC_DIASTD_C:
		case UC_DIACU:
		case UC_GUILLOCHER:{
			if(!Matrix_HasRotation(&isoTrans1))
			break;
			
			V3 vangle = {1,0,0};
			Matrix_TransformW(&isoTrans1,&vangle.x,&vangle.y,&vangle.z,0);
			
			//Valuta l'angolo della componente XY di vangle
			double rotation = V3_GetAngle(&vangle);
			
			switch(E_ngm) {
			case UC_DIALAMA:
			case UC_DIASTD_C:
			case UC_DIACU:
				//Asse C
				dil.c += Rad2Deg(rotation);
				function_iso |= C_funct;
				break;
				
			case UC_DIASTD_A:
				//Asse A
				dil.a += Rad2Deg(rotation);
				function_iso |= A_funct;
				break;
			case UC_DIASTD_B:
				//Asse B
				dil.b += Rad2Deg(rotation);
				function_iso |= B_funct;
				break;
				
			case UC_GUILLOCHER:
				//Asse W
				dil.w += Rad2Deg(rotation);
				function_iso |= W_funct;
				break;
			}
		
			break;}
		}
	}
	
	
	//Somma eventuale offset globale accessorio in uso
	dil.x+=E_offset_X;
	dil.y+=E_offset_Y;
	
	return InterpolazioneCircolare(&dil,deltaCentroX,deltaCentroY,deltaCentroZ);
}


// -----------------------------------------------------------


segment("pm_sdram") void Asse_Fuori_Limite(int Asse, float Valore) {

	if(!Vx[Asse].lim) return;

	Valore *= Vx[Asse].Cfq;
	float limite_inf = Valore - Vx[Asse].Li;
	float limite_sup = Vx[Asse].Ls - Valore;
	
	bool supera_limite_inf = (limite_inf<-0.0001);
	bool supera_limite_sup = (limite_sup<-0.0001);
	

	if(supera_limite_inf || supera_limite_sup) {

		*(msg_testi[msg_alm_fuori_limite-1])[lng] = Vx[Asse].Sa;
		snprintf((msg_testi[msg_alm_fuori_limite-1])[lng]+25,33,"%i", nro_riga_iso);
		Fault = msg_alm_fuori_limite;
		
		status &= clear_stato_run;
		request = rq_pause;
		
		//Segnalazione dettagliata a Skipper
		char riga[256]={0}; 
		if(GetIsoLine(riga,255,riga_corrente)) strcat(riga," ");
		WriteHostMessage("\\war=The command %s at line %d exeeds the %s limit of axis %c of %.3fmm\r",
			riga,
			nro_riga_iso,
			(supera_limite_sup && Vx[Asse].Cfq>0 || supera_limite_inf && Vx[Asse].Cfq<0)?"upper":"lower",
			Vx[Asse].Sa,
			fabs(supera_limite_sup?limite_sup:limite_inf));				
	}
}



segment("pm_sdram") float VelocitaInterpolata(V9 *pt1,V9 *pt2,int flag_assi,float lunghezza_iso){
/*
	Valuta la lunghezza della curva percorsa dall'utensile sul materiale
	(curva materiale). Considera quattro casi:
	- Solo movimento XYZ ==> la curva materiale è un segmento
	- Solo movimento A ==> la curva materiale è un arco
	- Solo movimento B ==> la curva materiale è un arco
	- Movimento XYZAB ==> la curva materiale è un percoso complesso,
						  ne effettua il campionamento per incrementi
						  di massimo 5° degli assi di rotazione
						  
	Ottenuta la lunghezza della curva materiale calcola il fattore di
	correzione della velocità del vettore 5 assi.
	
	Data la velocità massima di percorrimento della curva materiale,
	ricava il fattore di correzione dal rapporto tra la lunghezza
	del vettore 5 assi (normalizzato a livelli) e la lunghezza della
	curva materiale (normalizzata a livelli). Infatti nel tempo di
	esecuzione del vettore 5 assi verrà percorsa la curva materiale,
	quindi il rapporto tra le due lunghezze coincide con il rapporto
	tra le due velocità.
*/

	long double	Px0,Py0,Pz0,Px1,Py1,Pz1,			// Vettore tra l'utensile ed il centro di rotazione
				lung_mm = 0; 							//lunghezza in mm della curva materiale


	//Maschero gli assi che non coinvolgono il calcolo delle velocità
	flag_assi = flag_assi & (xmove_c|ymove_c|zmove_c|amove_c|bmove_c);//Ho tolto U per non far casino con la minidia!
		
	//Deve valutare anche l'offset accessorio in uso!
	Px0=pt1->x - vcxa - E_xpo;
	Py0=pt1->y - vcya - E_ypo;
	Pz0=vcza - pt1->z;
	
	Px1=pt2->x - vcxa - E_xpo;
	Py1=pt2->y - vcya - E_ypo;
	Pz1=vcza - pt2->z;
	
	//Versori standard degli assi di rotazione in home
	V3 vA = V3_Create(0,1,0);
	V3 vB = V3_Create(0,0,-1);
	
	if(csl == CSL_F25)
		//Su F25 l'asse A è orientato su X+
		vA = V3_Create(1,0,0);
	
	// se A, B fermi
	if(!(flag_assi & (amove_c|bmove_c)))
		lung_mm = sqrtd((Px1-Px0)*(Px1-Px0)+(Py1-Py0)*(Py1-Py0)+(Pz1-Pz0)*(Pz1-Pz0));

	//Se muove solo A, B:
	//Calcolo l'arco di rotazione moltiplicando l'angolo per il raggio. Il raggio di rotazione
	//è la distanza del punto lavorato dall'asse di rotazione coinvolto ==> la distanza 3D tra il
	//punto e la retta 3D di versore vA, Vb o vU
	
	//Data una retta passante per i punti P1 e P2, la distanza tra la retta e un punto P0 è data da:
	//
	//	d = |(P0-P1)X(P0-P2)|/|P2-P1|, con P1=(0,0,0), P2=[vA|vB|vU], |P2-P1| = |P2| = 1
	
	else if(flag_assi == amove_c){
		//Muove solo A
		float num_x = Py0*(Pz0-vA.z)-Pz0*(Py0-vA.y);
		float num_y = Pz0*(Px0-vA.x)-Px0*(Pz0-vA.z);
		float num_z = Px0*(Py0-vA.y)-Py0*(Px0-vA.x);
		lung_mm = fabsd(pt2->a - pt1->a) * radianti * sqrt(num_x*num_x + num_y*num_y + num_z*num_z);	
	}
	else if(flag_assi == bmove_c) {
		//Muove solo B
		
		//Determino la posizione dell'asse B in funzione di A
		V3_Rotate(&vB,&vA,pt2->a * radianti);
		
		float num_x = Py0*(Pz0-vB.z)-Pz0*(Py0-vB.y);
		float num_y = Pz0*(Px0-vB.x)-Px0*(Pz0-vB.z);
		float num_z = Px0*(Py0-vB.y)-Py0*(Px0-vB.x);
		float radius = sqrt(num_x*num_x + num_y*num_y + num_z*num_z);
		lung_mm = fabsd(pt2->b - pt1->b) * radianti * radius;
	}
	else {
		//Si muovono assi lineari e assi di rotazione assieme. Valuta la variazione degli assi di rotazione, 
		//quindi scompone il movimento in movimenti più piccoli per valutare la lunghezza della curva materiale 
		//percorsa
		
		//Massimo 5° di rotazione in un unico movimento per asse di rotazione
		float max_rot = 5;
		int n_div = 1;
		
		float delta_a = fabs(pt2->a - pt1->a);
		float delta_b = fabs(pt2->b - pt1->b);
		int idiv;
		
		if(delta_a/max_rot > n_div)
			n_div = (int)ceilf(delta_a/max_rot);
		if(delta_b/max_rot > n_div)
			n_div = (int)ceilf(delta_b/max_rot);

		float offsetA=0;
		float offsetB=0;
		
		float a_rad=(offsetA+pt1->a*radianti);
		float b_rad=(offsetB+pt1->b*radianti);

		//Punto iniziale
		V3 p0 = V3_Create(Px0,Py0,Pz0);
		V3 p1;
		
		//Rotazione di A
		if(a_rad) V3_Rotate(&p0,&vA,-a_rad);
		//Rotazione di B
		if(b_rad) V3_Rotate(&p0,&vB,-b_rad);

		lung_mm = 0;
			
		for(idiv=1;idiv<n_div;idiv++){
			p1.x = Px0 + ((Px1-Px0)*idiv)/n_div;
			p1.y = Py0 + ((Py1-Py0)*idiv)/n_div;
			p1.z = Pz0 + ((Pz1-Pz0)*idiv)/n_div;
			a_rad = offsetA+(pt1->a + ((pt2->a - pt1->a)*idiv)/n_div)*radianti;
			b_rad = offsetB+(pt1->b + ((pt2->b - pt1->b)*idiv)/n_div)*radianti;

			//Rotazione di A
			if(a_rad) V3_Rotate(&p1,&vA,-a_rad);
			//Rotazione di B
			if(b_rad) V3_Rotate(&p1,&vB,-b_rad);

			lung_mm += V3_GetDistance(&p0,&p1);
			
			p0=p1;
		}
		
		//Punto finale
		a_rad = offsetA+pt2->a*radianti;
		b_rad = offsetB+pt2->b*radianti;
			
		p1.x=Px1;p1.y=Py1;p1.z=Pz1;
		
		//Rotazione di A
		if(a_rad) V3_Rotate(&p1,&vA,-a_rad);
		//Rotazione di B
		if(b_rad) V3_Rotate(&p1,&vB,-b_rad);

		lung_mm += V3_GetDistance(&p0,&p1);
	}

	if(lung_mm<0.00001) return 1;
	float k = (float) lunghezza_iso / lung_mm;
	return k;
}



/*
	La funzione di sincronismo automatico per assi di rotazione serve a forzare il movimento più
	breve possibile dell'asse verso l'angolo di destinazione eliminando in automatico i giri multipli.
	In questo modo un movimento da 360° => 1° viene così generato:
		- Sincronismo asse al giro più vicino: 360° => 0°
		- Movimento all'angolo finale: 0° => 1°
	La funzione è richiamata da Genera_Vettori e opera sulle variabili di Get_Iso
*/
segment("pm_sdram") void  SincronismoAutomatico(void){
	float posizione_finale;
	float posizione_iniziale;
	float posizione_iniziale_modificata;
	float value;
	
	VETTORE save_Vc = Vc;
	
	Vc.cmd = M95_AutoSinc;
	Vc.flag_assi = 0;
	
	if((function_iso & flag_M95 & B_funct) && VxAbi(Ab) && Vx[Ab].Pv == 360){
		value = B_value;
		posizione_finale = viso.b;
		posizione_iniziale_modificata = posizione_iniziale = vabs.b;
		
		//Calcola la posizione finale
		if(!valori_relativi) posizione_finale = value;
		else posizione_finale += value;
		posizione_finale+=E_bpi;
		
		//Sincronizza la posizione iniziale
		while(posizione_finale-posizione_iniziale_modificata>180.) posizione_iniziale_modificata+=360.;
		while(posizione_finale-posizione_iniziale_modificata<-180.) posizione_iniziale_modificata-=360.;
		
		if(posizione_iniziale_modificata!=posizione_iniziale){
			//Aggiorna la posizione corrente
			SetPosAbs(Ab,posizione_iniziale_modificata);
			Vc.flag_assi |= bmove_c;
			Vc.bid = posizione_iniziale_modificata;
		}		
	}
	if((function_iso & flag_M95 & C_funct) && VxAbi(Ac) && Vx[Ac].Pv == 360){
		value = C_value;
		posizione_finale = viso.c;
		posizione_iniziale_modificata = posizione_iniziale = vabs.c;
		
		//Calcola la posizione finale
		if(!valori_relativi) posizione_finale = value;
		else posizione_finale += value;
		posizione_finale+=E_cpi;
		
		//Sincronizza la posizione iniziale
		while(posizione_finale-posizione_iniziale_modificata>180.) posizione_iniziale_modificata+=360.;
		while(posizione_finale-posizione_iniziale_modificata<-180.) posizione_iniziale_modificata-=360.;
		
		if(posizione_iniziale_modificata!=posizione_iniziale){
			//Aggiorna la posizione corrente
			SetPosAbs(Ac,posizione_iniziale_modificata);
			Vc.flag_assi |= cmove_c;
			Vc.cid = posizione_iniziale_modificata;
		}
	}
	if((function_iso & flag_M95 & V_funct) && VxAbi(Av) && Vx[Av].Pv == 360){
		value = V_value;
		posizione_finale = viso.v;
		posizione_iniziale_modificata = posizione_iniziale = vabs.v;
		
		//Calcola la posizione finale
		if(!valori_relativi) posizione_finale = value;
		else posizione_finale += value;
		posizione_finale+=E_vpi;
		
		//Sincronizza la posizione iniziale
		while(posizione_finale-posizione_iniziale_modificata>180.) posizione_iniziale_modificata+=360.;
		while(posizione_finale-posizione_iniziale_modificata<-180.) posizione_iniziale_modificata-=360.;
		
		if(posizione_iniziale_modificata!=posizione_iniziale){
			//Aggiorna la posizione corrente
			SetPosAbs(Av,posizione_iniziale_modificata);
			Vc.flag_assi |= vmove_c;
			Vc.vid = posizione_iniziale_modificata;
		}
	}
	if((function_iso & flag_M95 & W_funct) && VxAbi(Aw) && Vx[Aw].Pv == 360){
		value = W_value;
		posizione_finale = viso.w;
		posizione_iniziale_modificata = posizione_iniziale = vabs.w;
		
		//Calcola la posizione finale
		if(!valori_relativi) posizione_finale = value;
		else posizione_finale += value;
		posizione_finale+=E_wpi;
		
		//Sincronizza la posizione iniziale
		while(posizione_finale-posizione_iniziale_modificata>180.) posizione_iniziale_modificata+=360.;
		while(posizione_finale-posizione_iniziale_modificata<-180.) posizione_iniziale_modificata-=360.;
		
		if(posizione_iniziale_modificata!=posizione_iniziale){
			//Aggiorna la posizione corrente
			SetPosAbs(Aw,posizione_iniziale_modificata);
			Vc.flag_assi |= wmove_c;
			Vc.wid = posizione_iniziale_modificata;
		}
	}
	
	//Aggiunge il vettore se necessario
	if(Vc.flag_assi!=0)
		agg_nro_vettori();
		
	Vc = save_Vc;
}


segment("pm_sdram") int VerificaScomposizioneMovimento(V9 *vabs0,V9* vabs1){
	int num_sudd = 1;
	int n = 1;
	float delta = 0;
	
	//Verifica scomposizione nel caso di compensazione offset satinatrice
	if((E_gmc == UC_GUILLOCHER) && satin_flag){
		//Verifica se c'è movimento nell'asse W
		delta = fabs(vabs0->w - vabs1->w);
		delta = Deg2Rad(delta);
		if(delta>0 && (satin_offset_x!=0 || satin_offset_y!=0)){
			float radius = sqrt(satin_offset_x*satin_offset_x+satin_offset_y*satin_offset_y);
			float error = 2*acos((radius-0.001)/radius);
			if(error){
				n = (int)fabs(delta/error);
				num_sudd = max(num_sudd,n);
			}
		}
	}
	
	if((t99_flag & FlgDiaT_eccentricita) && 
		(E_gmc == UC_DIASTD_A || E_gmc == UC_DIASTD_B || E_gmc == UC_DIASTD_C || E_gmc == UC_DIALAMA))
	{
		//Verifica se c'è movimento nell'asse C
		delta = 0;
		
		switch(E_gmc){
		case UC_DIASTD_C:
			fabs(vabs0->c - vabs1->c);
			break;
		case UC_DIASTD_A:
			fabs(vabs0->a - vabs1->a);
			break;
		case UC_DIASTD_B:
			fabs(vabs0->b - vabs1->b);
			break;
		case UC_DIALAMA:
			//Valuta in ordine C->B->A
			if(Vx[Ac].Pa & pa_presenza)
			fabs(vabs0->c - vabs1->c);
			else if(Vx[Ab].Pa & pa_presenza)
				fabs(vabs0->b - vabs1->b);
			else if(Vx[Aa].Pa & pa_presenza)
				fabs(vabs0->a - vabs1->a);
			break;
		}
	

		delta = Deg2Rad(delta);
		if(delta!=0){
			float offset_ut_x = t99_X;
			float offset_ut_y = t99_Y;
			
			if(offset_ut_x!=0 || offset_ut_y!=0){
				float radius = sqrt(offset_ut_x*offset_ut_x+offset_ut_y*offset_ut_y);
				float error = 2*acos((radius-0.001)/radius);
				if(error){
					n = (int)fabs(delta/error);
					num_sudd = max(num_sudd,n);
				}
			}
		}
	}
	

	
	//Verifica scomposizione per offset custom tools
/*
	if(E_gmc == UC_CUSTOM_TOOL){
		int tool = E_nuc-40;
		if((custom_tool[tool].flag & (flag_ct_enabled|flag_ct_offset_enabled))==(flag_ct_enabled|flag_ct_offset_enabled) &&
			(custom_tool[tool].sub_offset_x!=0 || custom_tool[tool].sub_offset_y!=0)){
		
			//Verifica se c'è movimento nell'asse di posizionamento
			int axis = custom_tool[tool].sub_offset_axis+3;
			delta = ((float*)(vabs0))[axis] - ((float*)(vabs1))[axis];
			delta = Deg2Rad(delta);
			if(delta!=0){
				float radius = sqrt(custom_tool[tool].sub_offset_x*custom_tool[tool].sub_offset_x+custom_tool[tool].sub_offset_y*custom_tool[tool].sub_offset_y);
				float error = 2*acos((radius-0.001)/radius);
				if(error){
					n = (int)fabs(delta/error);
					num_sudd = max(num_sudd,n);
				}
			}
		}
	}
*/

	return num_sudd;	
}


segment("pm_sdram") int ApplicaCompensazione(V9 *pt,float *offs_x,float *offs_y,float *offs_z){
	*offs_x = 0;
	*offs_y = 0;
	*offs_z = 0;
	
	int assi = 0;
	
	// --- offset guilloche ------

	if((E_gmc == UC_GUILLOCHER) && satin_flag){
		float angle = -pt->w*M_PI/180.;
		float deltax = satin_offset_x*cos(angle)-satin_offset_y*sin(angle);
		float deltay = satin_offset_x*sin(angle)+satin_offset_y*cos(angle);
		
		*offs_x += -deltax;
		*offs_y += -deltay;
		
		assi|=X_funct;
		assi|=Y_funct;
	}
	
	
	
	// --- correzione offset diamantatrice/lama  ------
	
	if((t99_flag & FlgDiaT_eccentricita) && 
		(E_gmc == UC_DIASTD_A || E_gmc == UC_DIASTD_B || E_gmc == UC_DIASTD_C || E_gmc == UC_DIALAMA))
	{
		
		float offset_ut_x = t99_X;
		float offset_ut_y = t99_Y;
		
		if(offset_ut_x!=0 || offset_ut_y!=0){
			float angle = -pt->c*M_PI/180.;
			float deltax = offset_ut_x*cos(angle) - offset_ut_y*sin(angle);
			float deltay = offset_ut_x*sin(angle) + offset_ut_y*cos(angle);
			
			*offs_x += -deltax;
			*offs_y += -deltay;
			
			assi|=X_funct;
			assi|=Y_funct;
		}
	}
	
	
	// --- Correzione offset custom tools  ------
/*
	if(E_gmc == UC_CUSTOM_TOOL){
		int tool = E_nuc-40;
		if(FlagTest(custom_tool[tool].flag,flag_ct_enabled|flag_ct_offset_enabled,flag_ct_enabled|flag_ct_offset_enabled) &&
			(custom_tool[tool].sub_offset_x!=0 || custom_tool[tool].sub_offset_y!=0)){
				
			int axis = custom_tool[tool].sub_offset_axis+3;	
			float angle = -((float*)(pt))[axis]*M_PI/180.;
			float deltax = custom_tool[tool].sub_offset_x*cos(angle)-custom_tool[tool].sub_offset_y*sin(angle);
			float deltay = custom_tool[tool].sub_offset_x*sin(angle)+custom_tool[tool].sub_offset_y*cos(angle);
			
			*offs_x += -deltax;
			*offs_y += -deltay;
			
			assi|=X_funct;
			assi|=Y_funct;
		}
	}
	*/
	return assi;
}
