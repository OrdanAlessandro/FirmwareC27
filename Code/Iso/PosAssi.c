

extern float LimVel;
extern float Amov;

segment("pm_sdram") int PosAssi(POS_ASSI_DATA *data) {
	VETTORE	Vloc={0};
	int		i=0,n;
	long double Len;
	float Rmov;
	float a_rel[9] = {0};
	int a;
	int num_sudd = 1;
	V9 vdelta;
	V9 vabs0;
	V9 vabs1;
	bool normalizza_velocita = data->normalizza_velocita;
	bool normalizza_assi_rotazione = (data->rotazione_completa==0);
	int save_runOpt = runOpt;
	
	LimVel = Amov = Len = 0.0;
	
	VETTORE *vect = &Vloc;
	
	if(data->vect_addr) vect=data->vect_addr;
	
	
	for(a=Ax;a<HMA;a++) (&vabs1.x)[a] = (&data->X_value)[a];
	
	//In caso di movimento relativo somma il punto di partenza con quello di arrivo, interpretata come variazione
	if(data->movimento_relativo){
		V9_GetPosAssi(&vabs0,data->function);
		V9_Sum(&vabs0,&vabs1,&vabs1);
		//Con movimento relativo non effettua normalizzazione assi rotazione
		normalizza_assi_rotazione = false;
	}
	
	//Valuta i limiti del movimento
	if(!data->salta_check_limiti){
		for(a=Ax;a<HMA;a++){
			if((data->function & (X_funct<<a)) && Check_Limiti(a,(&vabs1.x)[a]))
				return msg_alm_limite_pos;
		}
	}
		
	if(normalizza_assi_rotazione){
		//Se deve eseguire movimento angolari al multiplo più vicino
		for(a=Aa;a<HMA;a++){
			if(data->function & (X_funct<<a))
				NormalizzaPosizioneAsseRotazione(a,((float*)&vabs1)[a]);
		}
	}
	else if(data->non_bloccante == false){
		//Potenziali giri multipli su movimento bloccante, valuta se è necessario suddividere il movimento
		V9_GetPosAssi(&vabs0,data->function);
		
		float* ipt1 = &vabs1.x;
		float* ipt0 = &vabs0.x;

		for(a=Ax;a<HMA;a++){
			if(Vx[a].Pv == 360. && (data->function & (X_funct << a))){
				float delta = fabs(ipt1[a] - ipt0[a]);
				if(delta > 720.0){
					n = (int)(delta/720.0)+1;
					num_sudd = max(num_sudd,n);
				}
			}
		}
		
		if(num_sudd>1){
			//Calcola il movimento relativo
			V9_Difference(&vabs1,&vabs0,&vdelta);
			V9_Division(&vdelta,(float)num_sudd,&vdelta);
		}
	}
	
		
	for(n=0;n<num_sudd;n++){
		i = 0;
		
		if(n==num_sudd-1){
			//All'ultimo giro calcola il movimento finale
			V9_GetPosAssi(&vabs0,data->function);
			V9_Difference(&vabs1,&vabs0,&vdelta);
		}
		
		// --- assi lineari XYZ ---------------------------
	
		for(a = Ax;a<=Az;a++){
			if(data->function & (X_funct<<a)) {		// asse da muovere?
				Rmov = (&vdelta.x)[a];
				if(Rmov != 0) {
					a_rel[a] = Rmov * Vx[a].Fxi;		// converte in livelli
					vect->flag_assi |= (xmove_c<<a);		
					(&vect->xid)[a] = (float) Vx[a].Cpos;
					Len += (a_rel[a] * a_rel[a]);
					i++;
				}
			}
		}
		
		// --- assi di rotazione ABCVW ---------------------------
	
		for(a = Aa;a<HMA;a++){
			if(data->function & (X_funct<<a)) {		// asse da muovere?
				Rmov = (&vdelta.x)[a];
				if(Rmov != 0) {
					a_rel[a] = Rmov * Vx[a].Fxi;		// converte in livelli
					vect->flag_assi |= (xmove_c<<a);		
					(&vect->xid)[a] = (float) Vx[a].Cpos;
					(&vect->agiri)[a-Aa] = Vx[a].Ngiri;
					Len += (a_rel[a] * a_rel[a]);
					i++;
				}
			}
		}

		
		if(!i)
			return 0;

		// lunghezza del vettore in impulsi motore
		Len = sqrtd(Len);

		if(Len < 0.001)
			return 0;		// movimento nullo


		vect->len = (int) (Len + 0.5);

		inv_lunghezza = 1.0 / Len;

		// coseni direttori assi
		for(a=Ax;a<HMA;a++){
			if(vect->flag_assi & (xmove_c<<a)) {
				(&vect->cosx)[a] = a_rel[a] * inv_lunghezza;
				Speed_Limit(a, (&vect->cosx)[a]);
			}	
		}
		
		//Si assume che Speed_Limit ritorni:
		//	- in Amov l'accelerazione massima in livelli/ciclo^2
		//	- in LimVel la velocità massima in livelli/ciclo

		vect->Kinterp_max = vect->Kinterp_fin = 1.0;

		if(data->disabilita_accelerazione){
			//Disabilita accelerazioni movimento ==> il movimento verrà eseguito a velocità costante
			vect->Acc = 0;
			vect->Acc_inv = 0;
		}
		else{
					//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
			vect->Acc = Amov * Fix_velocita_riferimento;
			//Accelerazione utilizzata a denominatore per il calcolo dello spazio di
			//accelerazione, mm/s^2
			vect->Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
		}

		//velocita in livelli/ciclo
		vect->Vmt = LimVel;
	
		//Conversione velocità in mm/s rispetto asse X
		vect->Vmt = vect->Vmt*Fix_velocita_riferimento;
		vect->Vim = vect->Vfm = vin;
	
		if((data->function & XYZABCVW_funct) == Z_funct){
			//Muove solo z, calcolo velocità usando il suo dato
			Ve = vzr;
			normalizza_velocita = true;
		}
		else
			Ve = vxr;
			
		if(data->disabilita_percentuale && !data->non_bloccante)
			runOpt |= runOpt_disabilita_perc;
			
		bool velocita_impostata = false;
		
		if(data->function & F_funct){
			Ve = data->F_value;
			velocita_impostata = true;
		}
		else if((data->function & T_funct) && data->T_value>0){
			//Tempo di esecuzione specificato in secondi
			float vel = (Len*Fix_spazio_riferimento)/data->T_value;
			Ve = vel;
			velocita_impostata = true;
		}
		
		if(normalizza_velocita){
			double 	Len_mm = 0;
			for(a=Ax;a<HMA;a++){
				if(data->function & (X_funct<<a))
					Len_mm+=(&vdelta.x)[a]*(&vdelta.x)[a];
			}
			
			//Lunghezza in unità non normalizzate
			Len_mm = sqrtd(Len_mm);
			//Normalizza la velocità
			Ve = Ve*Len/(Len_mm*Fxi_spazio_riferimento);
		}
	
		if(velocita_impostata){
			if(Ve<vect->Vmt)
				vect->Vmt = Ve;
		}
		
		if(Ve > vect->Vmt)
			Ve = vect->Vmt;
		
		if(data->opt_cmd)
			vect->cmd = data->opt_cmd;
		else
			vect->cmd = linear_jump;
		
		vect_addr = (unsigned char *)vect;
		if(data->asm_routine) IntFA2 = data->asm_routine;	// interrupt function address
	
		if(data->disabilita_accelerazione)
			StartRunVel(Ve);
		else
			Start_Run();

		Check_Speed();
	
		//Preimposta uscita normale (fine movimento) o da asm_routine,
		//eventualmente modificato successivamente
		data->exit_value = POS_ASSI_EXIT_NORMAL;
	
		int start_time = time_counter;
		
		if(data->non_bloccante) return Fault;

		do {
			if(Check_Allarmi(data->flag_emergenza,data->flag_pausa)){
				data->exit_value = POS_ASSI_EXIT_ALARM;
				goto STOP_MOVIMENTO;
			}
		
			if(data->c_routine){
				if(data->c_routine(data)){
					data->exit_value = POS_ASSI_EXIT_C_ROUTINE;
					goto STOP_MOVIMENTO;
				}
			}
			
			if(data->max_wait>0 && ((time_counter-start_time)>(data->max_wait*msec))){
				//Timeout!
				data->exit_value = POS_ASSI_EXIT_TIMEOUT;
				goto STOP_MOVIMENTO;
			}

		} while (flag_run_int);			// in esecuzione?

	}
	
STOP_MOVIMENTO:
	StopMovimento();
		
	
	IntFA2 = 0;
	ctrl_sens = 0;
	vect_addr = 0;
	runOpt = save_runOpt;
	
	return Fault;
}


segment("pm_sdram") void AzzeraGiri(float *value){
	while(*value>=360) *value-=360;
	while(*value<=-360) *value+=360;
}

