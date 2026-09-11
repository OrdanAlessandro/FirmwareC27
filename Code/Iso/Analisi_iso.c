
//--------------------------------------
//	Analisi_iso.c
//--------------------------------------

void GetEndTangentV9(V9 *v,VETTORE *blocco);
void GetStartTangentV9(V9 *v,VETTORE *blocco);
void GetStartTangentV3(V3 *tangente,VETTORE *blocco);
void GetEndTangentV3(V3 *tangente,VETTORE *blocco);
segment("pm_sdram") void GetStartCosine(V3 *tangente,VETTORE *blocco);
segment("pm_sdram") void GetEndCosine(V3 *tangente,VETTORE *blocco);

#define GetPianoLavoro(blocco) ((blocco->flag_assi & xmove_circolare_c)?((blocco->flag_assi & ymove_circolare_c)?17:18):19)
	
segment("pm_sdram") int SqVIndex(int i){
	while(i<0){
		i = i+nro_max_vettori;
	}
	i = i%nro_max_vettori;
	return i;
}

segment("pm_sdram") int Mod(int a,int b){
	int r = a%b;
	return r;
}

segment("pm_sdram") bool IsBloccoArco(VETTORE *blocco){
	return (blocco->flag_assi & int_circolare_c)!=0;
}



segment("pm_sdram") float GetXYZComponent(VETTORE *v){
	float fcomp_xyz = 0;
	//Deve distinguere se si tratta di un segmento o di un arco
	if(!IsBloccoArco(v)){
		float x = v->cosx;
		float y = v->cosy;
		float z = v->cosz;
		fcomp_xyz = (x*x+y*y+z*z);
	}
	else{
		fcomp_xyz = v->cosz * v->cosz;
		if(v->flag_assi & xmove_circolare_c)
			fcomp_xyz += v->cosx * v->cosx;
		else
			fcomp_xyz += v->cosy * v->cosy;
	}
	
	if(fcomp_xyz!=0) fcomp_xyz = sqrtf(fcomp_xyz);
	return fcomp_xyz;
}
/*
segment("pm_sdram") float GetXYZComponent(VETTORE *v){
	float x = v->cosx;
	float y = v->cosy;
	float z = v->cosz;
	float fcomp_xyz = (x*x+y*y+z*z);
	if(fcomp_xyz!=0) fcomp_xyz = sqrtf(fcomp_xyz);
	return fcomp_xyz;
}*/

segment("pm_sdram") float GetXYZLength(VETTORE *v){
	float length;
	//Deve distinguere se si tratta di un segmento o di un arco
	if(!IsBloccoArco(v)){
		float x = v->cosx * v->len * Vx[Ax].Fix;
		float y = v->cosy * v->len * Vx[Ay].Fix;
		float z = v->cosz * v->len * Vx[Az].Fix;
		length = sqrtf(x*x+y*y+z*z);
	}
	else{
		//E' un blocco arco, la sua lunghezza è determinata da cosx per archi XY e XZ,
		//cosy per archi YZ
		if(v->flag_assi & xmove_circolare_c)
			length = v->len * v->cosx * Vx[Ax].Fix;
		else
			length = v->len * v->cosy * Vx[Ay].Fix;
	}
	return length;
}




/*
AnalizeCurve
Analisi look-ahead della sequenza di vettori per la regolazione della velocità di esecuzione.

Imposta i campi Vim (velocità iniziale), Vfm (velocità finale) e Vmt (velcità massima) [mm/s]
dei vettori in memoria.

Supporta movimenti lineari e di interpolazione circolare, con e senza movimento di assi di rotazione
Sopporta movimenti di soli assi di rotazione

Algoritmo:
	vmin = velcità minima (partenza o arresto)
	
	-Imposta Vim del primo vettore e Vfm dell'ultimo alla vmin
	-Per ogni coppia di vettori consecutivi valuta la condizione di intersezione attraverso
	 la seguente analisi:
	 	
	 	1) Analisi velocità di intersezione: eseguita se gli assi lineari si muovono in entrambi i vettori
	 
			-calcola il raggio R di raccordo minimo tra i due vettori tale la distanza tra il vertice
		  	 originale e l'arco di raccordo sia inferiore a 1 micron
		 	-valuta la curvatura K di tale arco attraverso la formula K=1/R
		 	-confronta K con la soglia ottenuta dalla seguente formula:
 					
		 					SogliaK = Amax/Vmax^2
 	 
		 	dove Amax = massima accelerazione, Vmax=massima velocità.
		 	Se la curvatura dell'arco supera la soglia massima calcola la velocità di intersezione dalla
		 	formula inversa
 					
		 					Vint = SQRT(Amax/K)
 					
		 	-Imposta Vim e Vfm a Vint
		 	
		 	1.1) Analisi curvatura: eseguita se i vettori sono entrambe interpolazioni lineari o circolari
		 	
		 		-Se i vettori sono di interpolazione circolare di raggio R1 e R2, valuta la curvatura dei movimenti secondo
		 		 le formule precedenti: K=1/R, confronto con SogliaK, ecc, e imposta i valori di Vmt
		 		-Se invece i vettori sono movimenti lineari non allineati, valuta l'arco passante per i tre punti
		 		 in analisi (punto iniziale vettore precedente, punto di intersezione e punto finale vettore
		 		 successivo), se la distanza dell'arco dai punti medi dei segmenti è inferiore a una certa soglia
		 		 interpreta i segmenti come interpolazione dell'arco, quindi valuta la curvatura dell'arco
		 		 e imposta i valori di Vmt
		 
		 1-bis) Analisi velocità di intersezione: eseguita se solo uno dei due vettori muove assi lineari
		 	
			-Se solo in uno dei due vettori si muovono gli assi lineari imposta Vim e Vfm a vmin

		 2) Analisi assi rotazione: valuta la variazione di ciascun asse di rotazione
		 	-Se l'asse si ferma, parte o si inverte impone una velocità di intersezione di 0.1 per
		 	 quell'asse
		 	-Valuta la velocità globale dei vettori che garantisca la velocità limite impostata per
		 	 l'asse di rotazione
		 	-Valuta la corrispondente velocità per gli assi lineari
		 	-Pone questa come velocità limite di intersezione
		 	
	-Infine regola le velcità di intersezione limitandole ai valori di velocità massima dei vettori stessi

	
	http://stackoverflow.com/questions/5100811/algorithm-to-control-acceleration-until-a-position-is-reached
	
*/


segment("pm_sdram") void AnalizeCurve(bool fine_movimento){

	int count;
	
	int i;
	//Fisso un'accelerazione centripeta massima (parametro utilizzabile per variare l'algoritmo)
	float max_acc = cfg_v.mx_Acc_Curve; //[mm/s^2]
	float max_deviazione = cfg_v.mx_Dev_Curve*M_PI/180;
	
	float min_feed = vin;
	
	//Non fa nulla se vettori non in sequenza
	if(!flag_seq && !flag_seq_elab)
		return;

	//Macro per lo scorrimento dell buffer circolare vettori
	int inizio_seq = nvis;
	if(vettore_inizio_arresto!=0)
		inizio_seq = ((unsigned int)vettore_inizio_arresto-(unsigned int)SqV)/sizeof(VETTORE);
	
	#define block_list(i) SqV[SqVIndex(inizio_seq+(i))]
	
	//Calcolo numero vettori in memoria: il buffer è circolare, se l'indice iniziale è superiore a quello finale
	//il risultato viene negativo, il totale vettori si ottiene sommando la dimensione del buffer
	count = vct_in - inizio_seq;
	if(count<0) count+=nro_max_vettori;
	
	//Nessun vettore
	if(count==0) return;
	
	if(fine_movimento){
		//Forza interruzione sequenza
		block_list(count-1).cmd = linear_move;
		block_list(count-1).Vfm = min_feed;
	}
	
	
	//Flag interpolazione iniziata
	bool interpolazione_attiva = false;
	//Ascissa curvilinea piano tangenti
	float tan_len = 0,tan_len_0 = 0;
	//Variazione angolare cumulata
	float arc_sweep = 0;
	//Indice inizio interpolazione arco
	int i_start = 0;
	//Sezione angolare corrente [alpha_max ; alpha_min]
	float alpha_max = 1000000;
	float alpha_min = -1000000;
	//Tangenge precendente
	V3 tan_prec;
	
	static float fvalue = 0;
	
	bool controllo_curvatura = (opz_controllo_curvatura!=0);
	bool controllo_intersezione = (opz_controllo_intersezione!=0);
	bool velocita_interpolate = false;
	
	//Le velocità iniziali e finali sono già tutte impostate a vin, le velocità massime dei vettori sono
	//impostate secondo l'asse più limitante, calcolate in livelli ed espresse rispetto l'asse X

	for(i=0;i<count;i++){
	
		VETTORE *blk_i = &block_list(i);
		VETTORE *blk_i1 = NULL;
		if(i<count-1) blk_i1 = &block_list(i+1);
	

		/*****************************************************
		1) Valutazione della velocità massima di intersezione
		******************************************************/
		//si basa sul principio che la variazione di velocità al passaggio tra due vettori
		//consecutivi deve essere limitata per ogni asse. Questa dipende dalla sola variazione dei coseni
		//di ciascun asse indipendentemente. Se V è la velocità di esecuzione del passaggio tra due
		//vettori consecutivi la variazione di velocità per un asse generico K sarà:
		//
		//				 	var_V = |V*cosK2 - V*cosK1| = V*|cosK2-cosK1|
		//
		//con cosK1,cosK2 rispettivamente i coseni dell'asse K del vettore precedende
		//e successivo all'itesezione.
		//Se Vimax è la massima variazione all'intersezione consentita si avrà:
		//
		//					Vimax >= var_V ==> Vimax >= V*|cosK2-cosK1|
		//					V <= Vimax/|cosK2-cosK1|
		
		
		if(blk_i1){
			float vel_int = fmin(blk_i->Vmt,blk_i1->Vmt);
			float cos1,cos2,delta_cos;
			float max_vel_intersezione;
			int a;
			
			if(controllo_intersezione){	
				
				//XYZ hanno una gestione particolare per possibile presenza di ARCHI!
				V3 cos_v1,cos_v2;
				//Calcola i coseni di movimento per XYZ, i vettori sono segmenti ritorna i coseni del vettore stesso,
				//se sono invece archi elabora dei coseni coerenti con la direzione iniziale/finale dell'arco
				GetEndCosine(&cos_v1,blk_i);
				GetStartCosine(&cos_v2,blk_i1);
					
				//XYZ
				for(a=0;a<=Az;a++){
					cos1=(&cos_v1.x)[a];
					cos2=(&cos_v2.x)[a];
				delta_cos = fabs(cos2-cos1);
				if(delta_cos>0.000001){
						max_vel_intersezione = Vx2[a].Vi;
					vel_int = fmin(vel_int,max_vel_intersezione/delta_cos);
				}
				}
		
				//ABCVWU
				for(a=Aa;a<HMA;a++){
				cos1=cos2=0;
					if(blk_i->flag_assi & (xmove_c<<a)) cos1=(&blk_i->cosx)[a];
					if(blk_i1->flag_assi & (xmove_c<<a)) cos2=(&blk_i1->cosx)[a];
				delta_cos = fabs(cos2-cos1);
				if(delta_cos>0.000001){
						max_vel_intersezione = Vx2[a].Vi;
					vel_int = fmin(vel_int,max_vel_intersezione/delta_cos);
				}
				}
			}
			
			blk_i->Vfm = blk_i1->Vim = fmaxf(min_feed,vel_int);
		}
		
		/**********************************************************************************************
		2) Valutazione della velocità massima di esecuzione, riconosce l'interpolazione di archi in XYZ
		***********************************************************************************************/
	
		if(controllo_curvatura){
			if(IsBloccoArco(&block_list(i))){	
				//Nel caso di archi ne elabora la curvatura: |Acc_max|=V_max^2/R  ==> V_max = SQRT(Acc_max*R)
				float f = fmaxf(0.000001,GetXYZComponent(&block_list(i)));
				float velocity = fmaxf(min_feed,sqrtf(max_acc*blk_i->raggio));
				blk_i->Vmt = fminf(blk_i->Vmt,velocity/f);
			
				if(interpolazione_attiva){
					//Termina la sequenza di interpolazione
					int start_index = i_start;
					int end_index = i-1;
				
					if(end_index-start_index>0){
						//Calcola il raggio dell'arco interpolante
						float radius = 10000;//Evitiamo divisioni per zero
						if(fabs(arc_sweep)>0.00000001) radius=fabs(tan_len/arc_sweep);
						//Ottiene la velocità
					velocity = fmaxf(min_feed,sqrtf(max_acc*radius));
						//Setta le velocità massime della sequenza interpolata
						int j;
						for(j = start_index;j<=end_index;j++){
						f = fmaxf(0.000001,GetXYZComponent(&block_list(j)));
							block_list(j).Vmt = fminf(block_list(j).Vmt,velocity/f);					
						}
					}
					//else, segmento singolo, lascia il valore corrente
				
					//Reinizializza la sequenza
					tan_len = 0;
					//Variazione angolare cumulata
					arc_sweep = 0;
					//Indice inizio interpolazione arco
					i_start = 0;
					//Sezione angolare corrente [alpha_max ; alpha_min]
					alpha_max = 1000000;
					alpha_min = -1000000;
					interpolazione_attiva = false;
				}
			}
			else if(interpolazione_attiva){
				//Aggiorna l'arco interpolato corrente, se possibile, altrimenti aggiusta velocità e riparte
				V3 tan;	
				GetEndTangentV3(&tan,blk_i);
				float len = GetXYZLength(blk_i);
				float delta_a = V3_GetAngleBetween(&tan,&tan_prec);
				//Vettore segmento interpolate
				V3 v; v.x = tan_len+len/2-tan_len_0; v.y = arc_sweep+delta_a;
			
				float seg_len = V3_GetNormXY(&v);
				float seg_angle = V3_GetAngle(&v);
				float tolleranza_a = fabs(atan2(max_deviazione,seg_len));
			
				alpha_max = fmin(alpha_max,seg_angle+tolleranza_a);
				alpha_min = fmax(alpha_min,seg_angle-tolleranza_a);
			
				if(alpha_max<alpha_min || fabs(arc_sweep+delta_a)>M_PI/2){
					//Termina la sequenza di interpolazione
					int start_index = i_start;
					int end_index = i-1;
				
					if(end_index-start_index>0){
						//Calcola il raggio dell'arco interpolante
						float radius = 10000;//Evitiamo divisioni per zero
						if(fabs(arc_sweep)>0.00000001) radius=fabs(tan_len/arc_sweep);
						//Ottiene la velocità
						float velocity = fmaxf(min_feed,sqrtf(max_acc*radius));
						//Setta le velocità massime della sequenza interpolata
						int j;
						for(j = start_index;j<=end_index;j++){
							float f = fmaxf(0.000001,GetXYZComponent(&block_list(j)));
							block_list(j).Vmt = fminf(block_list(j).Vmt,velocity/f);					
						}
					}
					//else, segmento singolo, lascia il valore corrente
				
					//Reinizializza la sequenza
	
					//Variazione angolare cumulata
					arc_sweep = 0;
					//Indice inizio interpolazione arco
					i_start = i;
					//Sezione angolare corrente [alpha_max ; alpha_min]
					alpha_max = 1000000;
					alpha_min = -1000000;
					//Tangenge precendente
					GetStartTangentV3(&tan_prec,blk_i);
					//Ascissa curvilinea cumulata piano tangenti
					tan_len = GetXYZLength(blk_i);
					tan_len_0 = tan_len/2;
				}
				else{
					//Continua la sequenza di intepolazione
					tan_prec = tan;
					//Variazione angolare cumulata
					arc_sweep += delta_a;
					//Ascissa curvilinea cumulata piano tangenti
					tan_len += len;
				}
			}
			else{
				//Inizializza l'interpolazione
			
				//Variazione angolare cumulata
				arc_sweep = 0;
				//Indice inizio interpolazione arco
				i_start = i;
				//Sezione angolare corrente [alpha_max ; alpha_min]
				alpha_max = 1000000;
				alpha_min = -1000000;
				//Tangenge precendente
				GetStartTangentV3(&tan_prec,blk_i);
				//Ascissa curvilinea cumulata piano tangenti
				tan_len = GetXYZLength(blk_i);
				tan_len_0 = tan_len/2;
				interpolazione_attiva=true;
			}
		}
		
		//Aggiorna eventuale parametro di velocità di esecuzione
		if(blk_i->auxint == F_feed_rate) fvalue = blk_i->auxfloat;
		if(blk_i->Kinterp_max != 1) velocita_interpolate = true;
	}
	if(controllo_curvatura){
		if(interpolazione_attiva){
			//Termina la sequenza di interpolazione
			int start_index = i_start;
			int end_index = count-1;
		
			if(end_index-start_index>0){
				//Calcola il raggio dell'arco interpolante
				float radius = 10000;//Evitiamo divisioni per zero
				if(fabs(arc_sweep)>0.00000001) radius=fabs(tan_len/arc_sweep);
				//Ottiene la velocità
				float velocity = fmaxf(min_feed,sqrtf(max_acc*radius));
				//Setta le velocità massime della sequenza interpolata
				int j;
				for(j = start_index;j<=end_index;j++){
					float f = fmaxf(0.000001,GetXYZComponent(&block_list(j)));
					block_list(j).Vmt = fminf(block_list(j).Vmt,velocity/f);					
				}
			}
			//else, segmento singolo, lascia il valore corrente
	}}

	//Regolazione velocità globale
	//1) Limita velocità iniziali e finali ai vertici in base alla massima velocità interna dei blocchi
	for(i=0;i<count-1;i++){
		VETTORE *blk_i = &block_list(i);
		VETTORE *blk_i1 = &block_list(i+1);
	
		blk_i1->Vim = blk_i->Vfm = fminf(blk_i->Vfm,
			fminf(blk_i1->Vim,
			fminf(blk_i->Vmt,blk_i1->Vmt)));
	}
	
	//2) Limita velocità iniziali e finali in base allo spazio di decelerazione, partendo dall'ultimo vettore
	//   che certamente ha velocità finale minima
	
	float Fx_prod = Fxi_velocita_riferimento * Fix_spazio_riferimento;
	float Fx_prod2 = Fx_prod*Fx_prod;
	
	//Calcola la decelerazione dall'ultimo vettore se è richiesto un fine movimento (nel qual caso la velocità
	//finale della sequenza sarà quella minima, altrimenti dal vettore precedente
	if(fine_movimento) i = count-1;
	else i = count-2;
	
	for(;i>0;i--){
		VETTORE *blk_i = &block_list(i);

		if(blk_i->Vim<=blk_i->Vfm)
			//Se la velocità nel vettore corrente aumenta, non deve fare nulla
			continue;
		
		//Controllo lo spazio di decelerazione del vettore corrente: algoritmo ricavato dall'analisi accelerazione in Run.asm
		float spazio_dec = ((blk_i->Vim * blk_i->Vim) - (blk_i->Vfm * blk_i->Vfm)) * blk_i->Acc_inv;
		//La somma che segue rappresenta il numero di livelli eseguiti al primo e all'ultimo ciclo di esecuzione del vettore,
		//imponendo così la condizione che il primo ciclo sia eseguito a Vim, l'ultimo a Vfm
		spazio_dec += (blk_i->Vim + blk_i->Vfm) * Fx_prod;
		
		//Converte in livelli
		spazio_dec = spazio_dec*Fxi_spazio_riferimento;
		
		//Se la lunghezza del vettore non è sufficiente a garantire la decelerazione richiesta
		if(blk_i->len < spazio_dec) {
			//Converte la lunghezza vettore in mm
			spazio_dec = blk_i->len * Fix_spazio_riferimento;
			
			//Questa è semplicemente la formula che ricava Vi da l'equazione precedente, in funzione dello spazio di decelerazione posto uguale alla lunghezza del vettore
			float v_limite = (sqrtf(Fx_prod2 + (4. * blk_i->Acc_inv) * (spazio_dec+(blk_i->Vfm*blk_i->Vfm)*blk_i->Acc_inv - Fx_prod * blk_i->Vfm)) - Fx_prod) / (2*blk_i->Acc_inv);
			block_list(i-1).Vfm = blk_i->Vim = v_limite;
		}
	}
	
	//Se presenti valori K != 1 deve modularli per consentire la decelerazione opportuna
	if(velocita_interpolate && fvalue>0){
		int fine = count-1;
		int inizio = count-1;
		float feed = fvalue;
		
		for(;fine>=0;fine--){
			
			//Ricerca il valore di F corrente o  continua con la f corrente 
			if(fine>0){
				if(block_list(fine).auxint != F_feed_rate) continue;
				//Trovata la F
				feed = block_list(fine).auxfloat;
			}
			else feed = fvalue;
			
			//Rielabora con la F corrente
			i = inizio-1;
			for(;i>=fine;i--){
			
				VETTORE *blk_i = &block_list(i);
				VETTORE *blk_i1 = &block_list(i+1);

				if(blk_i->Kinterp_max<=blk_i1->Kinterp_max)
					//Se Kinterp_max nel vettore corrente aumenta, non deve fare nulla
					continue;
					
				float feed0 = blk_i->Kinterp_max*feed;
				float feed1 = blk_i1->Kinterp_max*feed;
		
				//Controllo lo spazio di decelerazione del vettore corrente: algoritmo ricavato dall'analisi accelerazione in Run.asm
				float spazio_dec = ((feed0*feed0) - (feed1*feed1)) * blk_i1->Acc_inv;
			
				//Converte in livelli
				spazio_dec = spazio_dec*Fxi_spazio_riferimento;
		
				//Se la lunghezza del vettore non è sufficiente a garantire la decelerazione richiesta
				if(blk_i1->len < spazio_dec) {
					//Converte la lunghezza vettore in mm
					float v_limite = sqrtf(feed1*feed1 + (blk_i1->len * Fix_spazio_riferimento)/blk_i1->Acc_inv);
					float k = v_limite/feed;
					if(k>0 && k<blk_i->Kinterp_max)
						blk_i->Kinterp_fin = k;
				
				}
			}
			
			inizio = fine-1;
		}
	}
	
	//se richiesto fine movimento in sequenza rilascia eventuali flag di arresto
	if(fine_movimento){
		vettore_inizio_arresto = 0;
		flag_arresto_sequenza = 0;
	}
	else{
		//Deve valutare qual'è il vettore da cui iniziare la decelerazione per fermarsi all'ultimo vettore della sequenza corrente
		float velocita_target = min_feed;
		
		for(i = count-1;i>0;i--){
			VETTORE *blk_i = &block_list(i);

			if(blk_i->Vim<=velocita_target)
				//Se la velocità nel vettore corrente aumenterebbe, ha finito
				break;
		
			//Controllo lo spazio di decelerazione del vettore corrente: algoritmo ricavato dall'analisi accelerazione in Run.asm
			float spazio_dec = ((blk_i->Vim * blk_i->Vim) - (velocita_target * velocita_target)) * blk_i->Acc_inv;
			//La somma che segue rappresenta il numero di livelli eseguiti al primo e all'ultimo ciclo di esecuzione del vettore,
			//imponendo così la condizione che il primo ciclo sia eseguito a Vim, l'ultimo a Vfm
			spazio_dec += (blk_i->Vim + velocita_target) * Fx_prod;
		
			//Converte in livelli
			spazio_dec = spazio_dec*Fxi_spazio_riferimento;
		
			//Se la lunghezza del vettore non è sufficiente a garantire la decelerazione richiesta
			if(blk_i->len < spazio_dec) {
				//Converte la lunghezza vettore in mm
				spazio_dec = blk_i->len * Fix_spazio_riferimento;
				//Questa è semplicemente la formula che ricava Vi da l'equazione precedente, in funzione dello spazio di decelerazione posto uguale alla lunghezza del vettore
				velocita_target = (sqrtf(Fx_prod2 + (4. * blk_i->Acc_inv) * (spazio_dec+(velocita_target*velocita_target)*blk_i->Acc_inv - Fx_prod * velocita_target)) - Fx_prod) / (2*blk_i->Acc_inv);
			}
			else
				break;
		}
		//All'uscita dal ciclo so l'indice del vettore da cui iniziare la decelerazione per fermarmi entro la fine della sequenza
		vettore_inizio_arresto = (unsigned char*)(SqV + SqVIndex(inizio_seq+(i)));
	}
}


segment("pm_sdram") void GetEndTangentV3(V3 *tangente,VETTORE *blocco){
	
	V3_Set(tangente,0,0,0);
	
	if(blocco->flag_assi & int_circolare_c){
		//arco
		int piano = GetPianoLavoro(blocco);
		
		float arco = 0;
		if(blocco->flag_assi & xmove_circolare_c)
			arco = blocco->len * blocco->cosx * Vx[Ax].Fix;
		else
			arco = blocco->len * blocco->cosy * Vx[Ay].Fix;
			
		float angolo_totale = arco/blocco->raggio;
		
		switch(piano){
		case 18:
			// XZ
			tangente->x = blocco->posx_f-blocco->centrox;
			tangente->y = (blocco->posy_f-blocco->posy_i)/angolo_totale;
			tangente->z = blocco->posz_f-blocco->centroz;
			V3_GetOrthoXZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->z=-tangente->z;
			}
			break;
		case 19:
			// YZ
			tangente->x = (blocco->posx_f-blocco->posx_i)/angolo_totale;
			tangente->y = blocco->posy_f-blocco->centroy;
			tangente->z = blocco->posz_f-blocco->centroz;
			V3_GetOrthoYZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->y=-tangente->y;
				tangente->z=-tangente->z;
			}
			break;
		case 17:
		default:
			// XY
			tangente->x = blocco->posx_f-blocco->centrox;
			tangente->y = blocco->posy_f-blocco->centroy;
			tangente->z = (blocco->posz_f-blocco->posz_i)/angolo_totale;
			V3_GetOrthoXY((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->y=-tangente->y;
			}
			break;
		}
			
		V3_Normalize(tangente);
	}
	else{
		//segmento
		if(blocco->flag_assi & xmove_c) tangente->x = blocco->cosx*blocco->len*Vx[Ax].Fix;
		if(blocco->flag_assi & ymove_c) tangente->y = blocco->cosy*blocco->len*Vx[Ay].Fix;
		if(blocco->flag_assi & zmove_c) tangente->z = blocco->cosz*blocco->len*Vx[Az].Fix;
		V3_Normalize(tangente);
	}
}

segment("pm_sdram") void GetStartTangentV3(V3 *tangente,VETTORE *blocco){

	V3_Set(tangente,0,0,0);
		
	if(blocco->flag_assi & int_circolare_c){
		//arco
		int piano = GetPianoLavoro(blocco);
		float arco = 0;
		if(blocco->flag_assi & xmove_circolare_c)
			arco = blocco->len * blocco->cosx * Vx[Ax].Fix;
		else
			arco = blocco->len * blocco->cosy * Vx[Ay].Fix;
			
		float angolo_totale = arco/blocco->raggio;
		
		//Ho calcolato che il vettore tangente di un arco 3D avente una coordinata interpolata
		//linearmente ha versore:
		//D/Dt(X(t),Y(t),Z(t))
		
		switch(piano){
		case 18:
			// XZ
			tangente->x = blocco->posx_i-blocco->centrox;
			tangente->y = (blocco->posy_f-blocco->posy_i)/angolo_totale;
			tangente->z = blocco->posz_i-blocco->centroz;
			V3_GetOrthoXZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->z=-tangente->z;
			}
			break;
		case 19:
			// YZ
			tangente->x = (blocco->posx_f-blocco->posx_i)/angolo_totale;
			tangente->y = blocco->posy_i-blocco->centroy;
			tangente->z = blocco->posz_i-blocco->centroz;
			V3_GetOrthoYZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->y=-tangente->y;
				tangente->z=-tangente->z;
			}
			break;
		case 17:
		default:
			// XY
			tangente->x = blocco->posx_i-blocco->centrox;
			tangente->y = blocco->posy_i-blocco->centroy;
			tangente->z = (blocco->posz_f-blocco->posz_i)/angolo_totale;
			V3_GetOrthoXY((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->y=-tangente->y;
			}
			break;
		}

		V3_Normalize(tangente);
	}
	else{
		//segmento		 
		if(blocco->flag_assi & xmove_c) tangente->x = blocco->cosx*blocco->len*Vx[Ax].Fix;
		if(blocco->flag_assi & ymove_c) tangente->y = blocco->cosy*blocco->len*Vx[Ay].Fix;
		if(blocco->flag_assi & zmove_c) tangente->z = blocco->cosz*blocco->len*Vx[Az].Fix;
		V3_Normalize(tangente);
	}
}



segment("pm_sdram") void GetEndCosine(V3 *tangente,VETTORE *blocco){
	
	V3_Set(tangente,0,0,0);
	
	if(blocco->flag_assi & int_circolare_c){
		//arco
		int piano = GetPianoLavoro(blocco);
		
		//Coseno per ricavare la lunghezza dell'arco dalla lunghezza vettore
		float cos_arco = 0;
		
		if(blocco->flag_assi & xmove_circolare_c)
			cos_arco = blocco->cosx;
		else
			cos_arco = blocco->cosy;
		
		switch(piano){
		case 18:
			// XZ
			tangente->x = blocco->posx_f-blocco->centrox;
			tangente->y = 0;
			tangente->z = blocco->posz_f-blocco->centroz;
			V3_GetOrthoXZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->z=-tangente->z;
			}
			V3_Normalize(tangente);
			V3_Product(tangente,cos_arco,tangente);
			if(blocco->flag_assi & ymove_c) tangente->y = blocco->cosy;
			break;
		case 19:
			// YZ
			tangente->x = 0;
			tangente->y = blocco->posy_f-blocco->centroy;
			tangente->z = blocco->posz_f-blocco->centroz;
			V3_GetOrthoYZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->y=-tangente->y;
				tangente->z=-tangente->z;
			}
			V3_Normalize(tangente);
			V3_Product(tangente,cos_arco,tangente);
			if(blocco->flag_assi & xmove_c) tangente->x = blocco->cosx;
			break;
		case 17:
		default:
			// XY
			tangente->x = blocco->posx_f-blocco->centrox;
			tangente->y = blocco->posy_f-blocco->centroy;
			tangente->z = 0;
			V3_GetOrthoXY((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->y=-tangente->y;
			}
			V3_Normalize(tangente);
			V3_Product(tangente,cos_arco,tangente);
			if(blocco->flag_assi & zmove_c) tangente->z = blocco->cosz;
			break;
		}
	}
	else{
		//segmento
		if(blocco->flag_assi & xmove_c) tangente->x = blocco->cosx;
		if(blocco->flag_assi & ymove_c) tangente->y = blocco->cosy;
		if(blocco->flag_assi & zmove_c) tangente->z = blocco->cosz;
	}
}

segment("pm_sdram") void GetStartCosine(V3 *tangente,VETTORE *blocco){

	V3_Set(tangente,0,0,0);
		
	if(blocco->flag_assi & int_circolare_c){
		//arco
		int piano = GetPianoLavoro(blocco);

		//Coseno per ricavare la lunghezza dell'arco dalla lunghezza vettore
		float cos_arco = 0;
		
		if(blocco->flag_assi & xmove_circolare_c)
			cos_arco = blocco->cosx;
		else
			cos_arco = blocco->cosy;
		
		//Ho calcolato che il vettore tangente di un arco 3D avente una coordinata interpolata
		//linearmente ha versore:
		//D/Dt(X(t),Y(t),Z(t))
		
		switch(piano){
		case 18:
			// XZ
			tangente->x = blocco->posx_i-blocco->centrox;
			tangente->y = 0;
			tangente->z = blocco->posz_i-blocco->centroz;
			V3_GetOrthoXZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->z=-tangente->z;
			}
			V3_Normalize(tangente);
			V3_Product(tangente,cos_arco,tangente);
			if(blocco->flag_assi & ymove_c) tangente->y = blocco->cosy;
			break;
		case 19:
			// YZ
			tangente->x = 0;
			tangente->y = blocco->posy_i-blocco->centroy;
			tangente->z = blocco->posz_i-blocco->centroz;
			V3_GetOrthoYZ((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->y=-tangente->y;
				tangente->z=-tangente->z;
			}
			V3_Normalize(tangente);
			V3_Product(tangente,cos_arco,tangente);
			if(blocco->flag_assi & xmove_c) tangente->x = blocco->cosx;
			break;
		case 17:
		default:
			// XY
			tangente->x = blocco->posx_i-blocco->centrox;
			tangente->y = blocco->posy_i-blocco->centroy;
			tangente->z = 0;
			V3_GetOrthoXY((V3*)tangente);
			if(blocco->flag_assi & int_oraria_c){
				//Arco orario, inverte vettore
				tangente->x=-tangente->x;
				tangente->y=-tangente->y;
			}
			V3_Normalize(tangente);
			V3_Product(tangente,cos_arco,tangente);
			if(blocco->flag_assi & zmove_c) tangente->z = blocco->cosz;
			break;
		}
	}
	else{
		//segmento		 
		if(blocco->flag_assi & xmove_c) tangente->x = blocco->cosx;
		if(blocco->flag_assi & ymove_c) tangente->y = blocco->cosy;
		if(blocco->flag_assi & zmove_c) tangente->z = blocco->cosz;
	}
}

