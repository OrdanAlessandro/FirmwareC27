// -----------------------------------------------------------
//	Exec_iso.c
// -----------------------------------------------------------

#include <sysreg.h>
#include <float.h>


segment("pm_sdram") void esegue_dati_iso(void) {
	POS_ASSI_DATA data;
	PROBING_DATA probing_data;

	int	cmd, i,t, time, m;
	float *addr, ftmp;

	//Post elaborazione dei vettori di movimento eseguiti:
	//-aggiorna nbe
	//-gestisce delay di acquisizione calibro
	//-gestisce trasmissione dati calibro
	while(vct_tot) {								// verifica se vi sono vettori nulli
		if(SqV[vct_out].cmd == null_vect) {
			
			//Verifica posizione calibro se richiesto
			if(SqV[vct_out].flag_assi & gage_req_c) {
				if(pos_corrente_mm_cage < QUOTA_ALLARME_CONTATTO) {
					//Metto in pausa e vado in allarme!
					Stato_di_Pausa(1);
					Fault = msg_alm_contatto_probe;
					request = rq_emergenza;
					return;
				}
				if(pos_corrente_mm_cage < QUOTA_MINIMA || pos_corrente_mm_cage > QUOTA_MASSIMA) {
					Stato_di_Pausa(1);
					float correzione = (QUOTA_MASSIMA+QUOTA_MINIMA)/2 - pos_corrente_mm_cage;

					posZ = Vx[Az].Cpos * Vx[Az].Fix + correzione;
					Pos_assi(zmove_c);
					
					//Delay per stabilizzare lettura
					Delay_Msec(TEMPO_ATTESA_CALIBRO);

					//Fine stato di pausa
					Stato_di_Pausa(0);
				}
			}
			
			int ret = TrasmissioneDatiCalibro();
		
			if(ret>0){
				Arresto();
				request = rq_emergenza;
				return;
			}
			if(ret==-1)
				//Non abbastanza memoria per scrivere le coordinate mappate oppure è ancora in attesa di elaborare il ritardo di acquisizione, attende un po'
				break;			

			vct_tot--;
			nbe=SqV[vct_out].nro_blocco_iso;	// aggiorna n.ro blocchi eseguiti
			vct_out++;
			if(vct_out == nro_max_vettori) vct_out = 0;
		}
		else
			break;
	}

	if(flag_run_int) return;			// in esecuzione?

	if(!vct_tot) return;				// vettori disponibili?

	if(!stop_elab_iso) {				// elabora iso bloccata?
		if(!flag_run) {					// no, elabora dati iso completata?

			if(vct_tot < nro_min_vettori_exe) return;	// no, ho almeno 5000 vettori pronti? se no, aspetta
		}
	}

	nbe=SqV[vct_out].nro_blocco_iso;	//aggiorna n.ro blocchi eseguiti

	cmd = SqV[vct_out].cmd;
	switch(cmd) {
		case null_vect:
			break;
			
		case M124_1:{	//Verifica angolo da due punti di tastatura
			SqV[vct_out].cmd = null_vect;
			VETTORE_MEASURE_POINTS *v = (VETTORE_MEASURE_POINTS *)&SqV[vct_out];
			
			float error = fabs(v->measured_angle - v->expected_angle);
			X_executionStatus = (error <= v->tolerance);
			
			if(X_executionStatus==0){
				//Superata la soglia di tolleranza per la verifica tastatura
				SetFaultType(v->fault_type,msg_verifica_tastatura,v->nro_blocco_iso);
				//Setta condizione di allarme
				Alarms|=Alm_check_tastatura;
			}


			//\cms=(measure_type=3),user_type,X_executionStatus,error,tol,id1,id2,flag,x1,y1,z1,x2,y2,z2,expected_angle,measured_angle
			int n=snprintf(usb_buf,SIZEOF_USB_BUF, 
				"\\cms=%d,%d,%d,%.3f,%.3f, %d,%d,%d, %.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r", 
				3,
				v->user_type,
				X_executionStatus,
				error,
				v->tolerance,
				v->probe_id1,
				v->probe_id2,
				v->axis_flag,
				v->measured_pt1.x,
				v->measured_pt1.y,
				v->measured_pt1.z,
				v->measured_pt2.x,
				v->measured_pt2.y,
				v->measured_pt2.z,
				v->measured_angle,
				v->expected_angle
				);
				
			Write_stringa(usb_buf,n);
				
				
			break;}
			
		case M124_2:{	//Verifica distanza da due punti di tastatura
			SqV[vct_out].cmd = null_vect;
			VETTORE_MEASURE_POINTS *v = (VETTORE_MEASURE_POINTS *)&SqV[vct_out];
		
			V3 diff = V3_CreateDifference(&v->measured_pt2,&v->measured_pt1);
			V3_Difference(&diff,&v->expected_pt1,&diff);

			if(!(v->axis_flag & X_funct)) diff.x = 0;
			if(!(v->axis_flag & Y_funct)) diff.y = 0;
			if(!(v->axis_flag & Z_funct)) diff.z = 0;
		
			float measured_distance = V3_GetNorm(&diff);
			float error = fabs(measured_distance - v->expected_distance);
			
			X_executionStatus = (error <= v->tolerance);
			
			if(X_executionStatus==0){
				//Superata la soglia di tolleranza per la verifica tastatura
				SetFaultType(v->fault_type,msg_verifica_tastatura,v->nro_blocco_iso);
				//Setta condizione di allarme
				Alarms|=Alm_check_tastatura;
			}
	
			
			//Dati utilizzabili da skipper per la tabella dei punti di tastatura
			//\cms=(measure_type=2),user_type,X_executionStatus,error,tol,id1,id2,flag,x1,y1,z1,x2,y2,z2,dx,dy,dz,measured_distance,expected_distance
			int n=snprintf(usb_buf,SIZEOF_USB_BUF, 
				"\\cms=%d,%d,%d,%.3f,%.3f,%d,%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r", 
				2,
				v->user_type,
				X_executionStatus,
				error,
				v->tolerance,
				v->probe_id1,
				v->probe_id2,
				v->axis_flag,
				v->measured_pt1.x,
				v->measured_pt1.y,
				v->measured_pt1.z,
				v->measured_pt2.x,
				v->measured_pt2.y,
				v->measured_pt2.z,
				v->expected_pt1.x,	//dx opzionale
				v->expected_pt1.y,	//dy opzionale
				v->expected_pt1.z,	//dz opzionale
				measured_distance,
				v->expected_distance);
			
				
			Write_stringa(usb_buf,n);
								
				
			break;}
				
		case M123_2:{
			SqV[vct_out].cmd = null_vect;
			VETTORE_MEASURE_POINTS *v = (VETTORE_MEASURE_POINTS *)&SqV[vct_out];
		
			int n=0;
			float error = 0;
					
			//Se indicato R valuta il raggio
			if(v->axis_flag & R_funct)
				//Misura di raggio
				error=fabs(v->measured_radius - v->expected_radius);
			else{
				//Misura di dimensione
				if(v->axis_flag & X_funct) error+=(v->measured_pt1.x-v->expected_pt1.x)*(v->measured_pt1.x-v->expected_pt1.x);
				if(v->axis_flag & Y_funct) error+=(v->measured_pt1.y-v->expected_pt1.y)*(v->measured_pt1.y-v->expected_pt1.y);
				if(v->axis_flag & Z_funct) error+=(v->measured_pt1.z-v->expected_pt1.z)*(v->measured_pt1.z-v->expected_pt1.z);
				error = sqrt(error);
			}
			
			X_executionStatus = (error <= v->tolerance);
			
			if(X_executionStatus==0){
				//Superata la soglia di tolleranza per la verifica tastatura
				SetFaultType(v->fault_type,msg_verifica_tastatura,v->nro_blocco_iso);
				//Setta condizione di allarme
				Alarms|=Alm_check_tastatura;
			}
			
				
			//Se indicato R valuta il raggio
			if(v->axis_flag & R_funct){
				//Misura di raggio

				//Dati utilizzabili da skipper per la tabella dei punti di tastatura
				//\cms=(measure_type=4),user_type,X_executionStatus,error,tol,id,flag,center_x,center_y,center_z,measured_radius,expected_radius
				n=snprintf(usb_buf,SIZEOF_USB_BUF, 
					"\\cms=%d,%d,%d,%.3f,%.3f,%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f\r", 
					4,
					v->user_type,
					X_executionStatus,
					error,
					v->tolerance,
					v->probe_id1,
					v->axis_flag,
					v->measured_pt1.x,
					v->measured_pt1.y,
					v->measured_pt1.z,
					v->measured_radius,
					v->expected_radius
					);
			}
			else{
				//Misura di quota o posizione

				//Dati utilizzabili da skipper per la tabella dei punti di tastatura
				//DimensionalMeaSure
				
				//\cms=(measure_type=1),user_type,X_executionStatus,error,tol,id,flag,x,y,z,ex,ey,ez,
				n=snprintf(usb_buf,SIZEOF_USB_BUF, 
					"\\cms=%d,%d,%d,%.3f,%.3f,%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r", 
					1,
					v->user_type,
					X_executionStatus,
					error,
					v->tolerance,
					v->probe_id1,
					v->axis_flag,
					v->measured_pt1.x,
					v->measured_pt1.y,
					v->measured_pt1.z,
					v->expected_pt1.x,
					v->expected_pt1.y,
					v->expected_pt1.z
					);
			}
			
			Write_stringa(usb_buf,n);
				
				
			break;}
			
	//-----------------------------------------------
	//	funzioni M per F25
	//-----------------------------------------------	
		
		case M2500_iF25_carico:
			SqV[vct_out].cmd = null_vect;
			
			i = Lux_iF25_Carico();
			
			if(i == 2){				// barriera?
				Msg_to_User(msg_barriera,1,0);
				request = rq_stop_run;
			}	
			else if(i == 3){			// pausa?
				request = rq_stop_run;
			}
			else if(i!=0){
				Arresto();
				request = rq_emergenza;
			}
			break;
			
		case M2503_iF25_pneu_spindle:
			SqV[vct_out].cmd = null_vect;
			if (i = Set_Pneu_Spindle(0)) {
				Msg_to_User(i,1,0);
				request = rq_stop_run;
			}
			break;
			
			
					
		case cmd_iso_usb:{
			SqV[vct_out].cmd = null_vect;
			//Esecuzione comando usb da ISO
			VETTORE_CMD_USB *vcmd = (VETTORE_CMD_USB *)&SqV[vct_out];
			Gestione_Str_Cmd(vcmd->cmd_string,strlen(vcmd->cmd_string));
			break;}
		
		case cmd_iso_m200:
			SqV[vct_out].cmd = null_vect;
			
			Subprogram_StartFromString(
				&M200IsoProgData,
				Seq_M200,
				M200Iso.buffer,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user|chk_sw_request,&nbe,true);

				
			if(((M200IsoProgData.function & (M_funct|P_funct)) == (M_funct|P_funct)) && (M200IsoProgData.M_value == 780)){
				//Chiamata a procedura ISO
				Init_Var_Eldata();
				Init_Data_Vettori();
				
				if(Init_Pnt_Fifo_Procedure_Iso(M200IsoProgData.P_value))
					request = rq_emergenza;
			}
			else{
				int breakme = 1;
				breakme = 2;
					
			}
				
			//Riabilita l'elaborazione ISO
			AvviaElaborazioneIso();
			break;
			

		case linear_move_Z:
			Ve = vzi;
			
			// esiste cmd F?
			if(SqV[vct_out].auxint == F_feed_rate) Ve = vzi = SqV[vct_out].auxfloat;
			goto lk01;

		case linear_move:
		case linear_move_seq:
			Ve = vxi;
			// esiste cmd F?
			if(SqV[vct_out].auxint == F_feed_rate) Ve = vxi = SqV[vct_out].auxfloat;

			
		lk01:
			// esiste cmd S?
			if(SqV[vct_out].s_auxint == S_spindle_speed) vcf = SqV[vct_out].s_auxfloat;
			
			Spray_on();
			if(Spindle_Check_Delay()) return;
			goto avvia_movimento;

// --- G0
		case linear_jump:
			Ve = vxr;
			if(!(E_neb & FLAG_SPRAY_SEMPRE_ATTIVI)) Spray_off();
			
avvia_movimento:
			vect_addr = (unsigned char *)(SqV + vct_out);
			Start_Run();
			break;
			
		case G11_screwing_move:{
			// annullo il vettore
			SqV[vct_out].cmd = null_vect;
			
			float save_x = Vx[Ax].Cpos * Vx[Ax].Fix;	// salva la posizione di partenza
			float save_y = Vx[Ay].Cpos * Vx[Ay].Fix;
			float save_z = Vx[Az].Cpos * Vx[Az].Fix;
			
			if(SqV[vct_out].auxint == F_feed_rate) Ve = vzi = SqV[vct_out].auxfloat;
			
			if(SqV[vct_out].Vmt>Ve) SqV[vct_out].Vmt=Ve;
			
			//Calcola le posizioni assolute di fine movimento, quindi il movimento relativo da compiere
			float cos_X = 0, X_rel = 0;
			float cos_Y = 0, Y_rel = 0;
			float cos_Z = 0, Z_rel = 0;
			float len = 0;
			
			if(SqV[vct_out].flag_assi & xmove_c){
				X_rel = SqV[vct_out].len * SqV[vct_out].cosx * Vx[Ax].Fix;
				len += X_rel*X_rel;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				Y_rel = SqV[vct_out].len * SqV[vct_out].cosy * Vx[Ay].Fix;
				len += Y_rel*Y_rel;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				Z_rel = SqV[vct_out].len * SqV[vct_out].cosz * Vx[Az].Fix;
				len += Z_rel*Z_rel;
			}
			
			len = sqrtd(len);
			cos_X = X_rel/len;
			cos_Y = Y_rel/len;
			cos_Z = Z_rel/len;
		
			//Ricerca segnale coppia raggiunta
			POS_ASSI_DATA data;
			ClearPosAssiData(&data);
			data.function = F_funct;
			data.F_value = Ve;
			data.c_routine = &CheckTermineAvvitatura;
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
			data.max_wait = SqV[vct_out].s_auxint;
			
			if(SqV[vct_out].flag_assi & xmove_c){
				data.X_value = Vx[Ax].Cpos * Vx[Ax].Fix + X_rel;
				data.function |= X_funct;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				data.Y_value = Vx[Ay].Cpos * Vx[Ay].Fix + Y_rel;
				data.function |= Y_funct;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + Z_rel;
				data.function |= Z_funct;
			}
			
			if(PosAssi(&data)){
				request = rq_emergenza;
				break;
			}
			
			if(data.exit_value == POS_ASSI_EXIT_TIMEOUT)
				Fault_s = msg_timeout_avvitatura;
			
			// ripristino posizione iniziale
			posX = save_x;
			posY = save_y;
			posZ = save_z;
			Pos_assi(xmove_c | ymove_c | zmove_c);
			break;}	

			
		// --- G52 nuova gestione
		case G52:
			SqV[vct_out].cmd = null_vect;
			
			ClearPosAssiData(&data);
			data.function = (SqV[vct_out].flag_assi & XYZABCVW_funct);
			data.X_value = SqV[vct_out].xid;
			data.Y_value = SqV[vct_out].yid;
			data.Z_value = SqV[vct_out].zid;
			data.A_value = SqV[vct_out].aid;
			data.B_value = SqV[vct_out].bid;
			data.C_value = SqV[vct_out].cid;
			data.V_value = SqV[vct_out].vid;
			data.W_value = SqV[vct_out].wid;
			
			if(SqV[vct_out].auxint == F_feed_rate){
				data.F_value = SqV[vct_out].auxfloat;
				data.function |= F_funct;
			}
			else if(SqV[vct_out].auxint == T_time){
				data.T_value = SqV[vct_out].auxfloat;
				data.function |= T_funct;
			}
				//Azzera il vettore corrente!
			memset(&SqV[vct_out], 0x00, sizeof(VETTORE));
			PosAssi(&data);
			break;
			
		case G52_non_azzera_giri:{
			//prepara un PosAssi utilizzando il vettore
			//corrente come struttura dati, questo consente di passare la gestione della
			//pausa al ciclo main!
			ClearPosAssiData(&data);
			data.function = (SqV[vct_out].flag_assi & XYZABCVW_funct);
			data.X_value = SqV[vct_out].xid;
			data.Y_value = SqV[vct_out].yid;
			data.Z_value = SqV[vct_out].zid;
			data.A_value = SqV[vct_out].aid;
			data.B_value = SqV[vct_out].bid;
			data.C_value = SqV[vct_out].cid;
			data.V_value = SqV[vct_out].vid;
			data.W_value = SqV[vct_out].wid;

						
			if(SqV[vct_out].auxint == F_feed_rate){
				data.F_value = SqV[vct_out].auxfloat;
				data.function |= F_funct;
			}
			else if(SqV[vct_out].auxint == T_time){
				data.T_value = SqV[vct_out].auxfloat;
				data.function |= T_funct;
			}
			data.vect_addr = &SqV[vct_out];
			data.non_bloccante =  true;
			data.rotazione_completa = true;
			
			//Azzera il vettore corrente!
			memset(&SqV[vct_out], 0x00, sizeof(VETTORE));
			PosAssi(&data);
			break;}
			
		case G120_ricerca_contatto_tastatore:{
			//Esegue il vettore corrente come G1 ricercando il contatto con il tastatore
			SqV[vct_out].cmd = null_vect;
			
			//Controllo posizione attuale del tastatore: se lìcontatto attivo a inizio movimento vado in allarme!
			if(CHK_SENSORE_PRESET){
				Fault = msg_errore_contatto_imprevisto;
				request = rq_emergenza;
				break;
			}
			
			i = (int) P_value;
			double save_posX = Vx[Ax].Cpos * Vx[Ax].Fix;	// salva la posizione
			double save_posY = Vx[Ay].Cpos * Vx[Ay].Fix;
			double save_posZ = Vx[Az].Cpos * Vx[Az].Fix;
			
			float save_Percent = Percent;
			if(Percent>100) Percent = 100;
			
			//Calcola le posizioni assolute di fine movimento, quindi il movimento relativo da compiere
			float cos_X = 0, X_rel = 0;
			float cos_Y = 0, Y_rel = 0;
			float cos_Z = 0, Z_rel = 0;
			float len = 0;
			
			if(SqV[vct_out].flag_assi & xmove_c){
				X_rel = SqV[vct_out].len * SqV[vct_out].cosx * Vx[Ax].Fix;
				len += X_rel*X_rel;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				Y_rel = SqV[vct_out].len * SqV[vct_out].cosy * Vx[Ay].Fix;
				len += Y_rel*Y_rel;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				Z_rel = SqV[vct_out].len * SqV[vct_out].cosz * Vx[Az].Fix;
				len += Z_rel*Z_rel;
			}
			
			len = sqrtd(len);
			cos_X = X_rel/len;
			cos_Y = Y_rel/len;
			cos_Z = Z_rel/len;
		
			//Preset su contatto tastatore: effettua pos assi lungo il movimento previsto
			//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
			POS_ASSI_DATA data;
			ClearPosAssiData(&data);
			data.function = F_funct;
			//La funzione di preset muove Z di 60 livelli/interrupt ==> dati:
			// -10000 imp/giro
			// -passo vite 5
			// -50000 interrupt/secondo
			// -720 livelli/impulso
			// ==> circa 2mm/sec
			// Tuttavia la velocità viene normalizzata rispetto l'asse X ==> serve una conversione

			data.F_value = 2. * Vx[Az].Fxi/Fxi_spazio_riferimento;
			
			if(SqV[vct_out].flag_assi & xmove_c){
				data.X_value = Vx[Ax].Cpos * Vx[Ax].Fix + X_rel;
				data.function |= X_funct;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				data.Y_value = Vx[Ay].Cpos * Vx[Ay].Fix + Y_rel;
				data.function |= Y_funct;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + Z_rel;
				data.function |= Z_funct;
			}
			
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
			data.asm_routine = (char*)&CheckContattoTastatore;

			flag_check_preset = 0;
			if(PosAssi(&data)){
				request = rq_emergenza;
				break;
			}
			
			if(!flag_check_preset){
				Fault = msg_err_max_discesa;
				request = rq_emergenza;
				break;
			}
					
			//Coordinate ripristino posizione
			posX = save_posX;
			posY = save_posY;
			posZ = save_posZ;
			
			dzs = (GetProbePreset()-Vx[Az].Cpos * Vx[Az].Fix) - zam;
			
			//Memorizza xyz in punto, Z relativa allo 0, XY rispetto l'origine corrente
			TST[i].flag = 1;
			
			
			TST[i].pt_abs.x = Vx[Ax].Cpos * Vx[Ax].Fix - probe_X;	//SOTTRAGGO OFFSET PER OTTENERE POSIZIONE RISPETTO T1
			TST[i].pt_abs.y = Vx[Ay].Cpos * Vx[Ay].Fix - probe_Y;
			TST[i].pt_abs.z = Vx[Az].Cpos * Vx[Az].Fix;
			
			TST[i].pt_prb = TST[i].pt_abs;
			TST[i].pt_prb.z = (GetProbePreset()-Vx[Az].Cpos * Vx[Az].Fix);
			
			TST[i].pt_rel.x = TST[i].pt_prb.x - X_xpi;
			TST[i].pt_rel.y = TST[i].pt_prb.y - X_ypi;
			TST[i].pt_rel.z = TST[i].pt_prb.z - X_zam;
			
			int j=snprintf(usb_buf,SIZEOF_USB_BUF, mlc_fmt, SqV[vct_out].nro_blocco_iso, dzs);
			Write_stringa(usb_buf,j);
			
			//Dati utilizzabili da skipper per la tabella dei punti di tastatura
			j=sprintf(usb_buf,"\\120=P%d X%.3f Y%.3f Z%.3f",i,TST[i].pt_rel.x,TST[i].pt_rel.y,dzs);
			Write_stringa(usb_buf,j);
			
			AvviaElaborazioneIso(); //Da G120_ricerca_contatto_tastatore
			
			//Ripristino posizione iniziale
			Pos_assi(xmove_c | ymove_c | zmove_c);
			
			if(save_Percent!=Percent && Percent==100)
				Percent = save_Percent;
			
			break;}
			
			
		case G121_ricerca_foro:{
			// annullo il vettore
			SqV[vct_out].cmd = null_vect;
			
			int ipunto = (int) P_value;
			
			double x = Vx[Ax].Cpos * Vx[Ax].Fix;
			double y = Vx[Ay].Cpos * Vx[Ay].Fix;
			double offset_X=0;
			double offset_Y=0;
			float radius = 0;
			int save_time = time_counter;
			

			V3 centro={0};
			
			if(!(function_iso & Q_funct)) Q_value = 0;
			
			if(X_acs == ACS_PROBE){
				
				offset_X = probe_X;
				offset_Y = probe_Y;
				
				if(RicercaForoProbe(x,y,0.3,Q_value,R_value,&centro.x,&centro.y,probe_tolleranza_ricerca_centro,flag_debug?ipunto:0,chk_vuoto)){
					request = rq_emergenza;
					break;
				}
				
			}
			else if(X_acs == ACS_PROBE_3D){
				V3 pos;
				
				offset_X = probe3d_offset_X;
				offset_Y = probe3d_offset_Y;
				
				pos.x = x;
				pos.y = y;
				pos.z = Vx[Az].Cpos * Vx[Az].Fix;
				
				DatiRicercaContatto params={0};
				
				params.ripetizioni = 1;
				params.media_misure = true;
				
				if(function_iso & O_funct)
					params.ripetizioni = (int)O_value;
				if(params.ripetizioni<1) params.ripetizioni = 1;
				
				params.feedrate = (function_iso & F_funct)?(F_value/60):vxi;
				params.z_ricerca = pos.z;
				params.raggio_iniziale = Q_value;
				params.raggio_finale = R_value;
				params.muovi_al_centro = false;
				
				if((function_iso & (A_funct|B_funct|C_funct)) == (A_funct|B_funct|C_funct)){
					params.angoli_specificati = true;
					params.angolo1=A_value;
					params.angolo2=B_value;
					params.angolo3=C_value;
				}
				
				if(RicercaForoProbe3D(pos,params,&centro,&radius)){
					request = rq_emergenza;
					break;
				}
			
			}
			else{
				request = rq_emergenza;
				break;
			}

			
			//Salva punto acquisito assoluto
			TST[ipunto].flag |= FLG_TST_ESEGUITA;
			TST[ipunto].pt_prb.x = centro.x - offset_X;	//SOTTRAGGO OFFSET PER OTTENERE POSIZIONE RISPETTO T1
			TST[ipunto].pt_prb.y = centro.y - offset_Y;
			
			//Salva punto acquisito in coordinate ISO
			TST[ipunto].pt_rel.x = TST[ipunto].pt_prb.x - X_xpi;
			TST[ipunto].pt_rel.y = TST[ipunto].pt_prb.y - X_ypi;
		
			//Salva punto teorico assoluto
			TST[ipunto].pt_pos_abs.x = x - offset_X;
			TST[ipunto].pt_pos_abs.y = y - offset_Y;
		
			//Salva punto teorico ISO
			TST[ipunto].pt_pos_iso.x = SqV[vct_out].xid;
			TST[ipunto].pt_pos_iso.y = SqV[vct_out].yid;
		
			//Raggio misurato
			TST[ipunto].radius = radius;
			
			
			int j=snprintf(usb_buf,SIZEOF_USB_BUF, gmp_fmt,cmd_usb_tot[RxTx_gmp],
				ipunto,
				TST[ipunto].flag,
				TST[ipunto].pt_prb.x, TST[ipunto].pt_prb.y, TST[ipunto].pt_prb.z,
				TST[ipunto].pt_rel.x, TST[ipunto].pt_rel.y, TST[ipunto].pt_rel.z,
				TST[ipunto].pt_abs.x, TST[ipunto].pt_abs.y, TST[ipunto].pt_abs.z,
				TST[ipunto].pt_pos_abs.x, TST[ipunto].pt_pos_abs.y, TST[ipunto].pt_pos_abs.z);
			Write_stringa(usb_buf,j);
			
			//Ripristino posizione iniziale
			posX = x;
			posY = y;
			Pos_assi(xmove_c | ymove_c);
			
			
			//Ripristino elaborazione iso
			AvviaElaborazioneIso();

			break;}
			
		case G122_ricerca_cilindro:{//Ricerca centro cilindo con tastatore elettrico o 3D
			//P  indice TST dove salvare la posizione acquisita
			//R	 raggio di partenza di ricerca dalla posizione corrente
			//Q  raggio massima ricerca verso il punto centrale (Q<R)
			//Z  quota di discesa laterale per la tastatura
			//ABC angoli di ricerca
			
			SqV[vct_out].cmd = null_vect;
			
			int ipunto = (int) P_value;
			
			double x = Vx[Ax].Cpos * Vx[Ax].Fix;
			double y = Vx[Ay].Cpos * Vx[Ay].Fix;
			double z = Vx[Az].Cpos * Vx[Az].Fix;
			float radius = 0;
			
			double offset_X=0;
			double offset_Y=0;
			V3 centro={0};
			int save_time = time_counter;

						
			if(X_acs == ACS_PROBE){
				//Tastatore a contatto elettrico

				offset_X = probe_X;
				offset_Y = probe_Y;
			
				if(RicercaCilindroProbe(x,y,z,E_zpi-Z_value,1,R_value,Q_value,&centro.x,&centro.y,probe_tolleranza_ricerca_centro,flag_debug?ipunto:0)){
					request = rq_emergenza;
					break;
				}
			}
			else if(X_acs == ACS_PROBE_3D){
				
				V3 pos;
				
				offset_X = probe3d_offset_X;
				offset_Y = probe3d_offset_Y;
				
				pos.x = x;
				pos.y = y;
				pos.z = z;
				
				DatiRicercaContatto params={0};
				
				params.ripetizioni = 1;
				params.media_misure = true;
				
				if(function_iso & O_funct)
					params.ripetizioni = (int)O_value;
				if(params.ripetizioni<1) params.ripetizioni = 1;
				
				params.feedrate = (function_iso & F_funct)?(F_value/60):vxi;
				params.z_ricerca = E_zpi-Z_value;
				params.raggio_iniziale = R_value;
				params.raggio_finale = Q_value;
				params.muovi_al_centro = false;
				if((function_iso & (A_funct|B_funct|C_funct)) == (A_funct|B_funct|C_funct)){
					params.angoli_specificati = true;
					params.angolo1=A_value;
					params.angolo2=B_value;
					params.angolo3=C_value;
				}
				if(RicercaCilindroProbe3D(pos,params,&centro,&radius)){
					request = rq_emergenza;
					break;
				}
			}
			else{
				request = rq_emergenza;
				break;
			}
					
			//Salva punto acquisito
			TST[ipunto].flag |= FLG_TST_ESEGUITA;
			TST[ipunto].pt_prb.x = centro.x - offset_X;	//SOTTRAGGO OFFSET PER OTTENERE POSIZIONE RISPETTO T1
			TST[ipunto].pt_prb.y = centro.y - offset_Y;

			//Salva punto acquisito in coordinate ISO
			TST[ipunto].pt_rel.x = TST[ipunto].pt_prb.x - X_xpi;
			TST[ipunto].pt_rel.y = TST[ipunto].pt_prb.y - X_ypi;
		
			//Salva punto teorico assoluto
			TST[ipunto].pt_pos_abs.x = x - offset_X;
			TST[ipunto].pt_pos_abs.y = y - offset_Y;
			
			//Salva punto teorico ISO
			TST[ipunto].pt_pos_iso.x = SqV[vct_out].xid;
			TST[ipunto].pt_pos_iso.y = SqV[vct_out].yid;
			
			TST[ipunto].radius = radius;
		
			//Ripristino posizione iniziale
			posZ = z;
			Pos_assi(zmove_c);
		
			posX = x;
			posY = y;
			Pos_assi(xmove_c | ymove_c);
					
			//Dati utilizzabili da skipper per la tabella dei punti di tastatura
			Write_stringa(usb_buf,snprintf(usb_buf,SIZEOF_USB_BUF,"\\123=P%d X%.3f Y%.3f\r",i,TST[ipunto].pt_rel.x,TST[ipunto].pt_rel.y));

			//Ripristino elaborazione iso
			AvviaElaborazioneIso();
			
			break;}
		

		case RicercaContattoZProbe3D:{
			//Esegue il vettore corrente come G1 ricercando il contatto con il tastatore 3D
			//(generalizzabile in una versione più generica che coinvolge altri assi)
			SqV[vct_out].cmd = null_vect;
			
			VETTORE_PROBING *v = (VETTORE_PROBING*)&SqV[vct_out];
			
			//Controllo posizione attuale del tastatore: se il contatto è attivo a inizio movimento vado in allarme!
			if(CHK_PROBE3D_PRESET){
				Fault = msg_errore_contatto_imprevisto;
				request = rq_emergenza;
				break;
			}
			
			//Salva la posizione iniziale, che sarà ripristinata alla fine
			double save_posZ = Vx[Az].Cpos * Vx[Az].Fix;
			
			float save_Percent = Percent;
			if(Percent>100) Percent = 100;
			
			//Preset su contatto tastatore 3D: effettua pos assi lungo il movimento previsto
			//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
			ClearPosAssiData(&data);

			data.Z_value = v->max_pos_ricerca_z;
			data.function |= Z_funct;
			
			if(v->feedrate>0){
				data.function |= F_funct;
				data.F_value = v->feedrate;
			}
				
			probe3d_attivo &= ~probe3d_chk_contatto;//Ricerca contatto ON
			
			if(Probe3D_RicercaContatto(&data)){
				if(probe3d_attivo) probe3d_attivo |= probe3d_chk_contatto;//Ricerca contatto ALM
				request = rq_emergenza;
				break;
			}

			dzs = (probe3d_preset-Vx[Az].Cpos * Vx[Az].Fix) - X_zam;
			
			int j=snprintf(usb_buf,SIZEOF_USB_BUF, mlc_fmt, SqV[vct_out].nro_blocco_iso, dzs);
			Write_stringa(usb_buf,j);
			
			//Ripristina posizione Z di partenza
			ClearPosAssiData(&data);
			data.Z_value = save_posZ;
			data.function |= Z_funct;
			
			PosAssi(&data);
		
			if(probe3d_attivo) probe3d_attivo |= probe3d_chk_contatto;//Ricerca contatto OFF
			
			if(save_Percent!=Percent && Percent==100)
				Percent = save_Percent;
			
			break;}		
			

		case G123_ricerca_contatto_probe3d:{
			//Esegue il vettore corrente come G1 ricercando il contatto con il tastatore 3D
			SqV[vct_out].cmd = null_vect;
			
			G123_DATA *gdata = (G123_DATA*)&(SqV[vct_out].posx_i);
			
			//Controllo posizione attuale del tastatore: se il contatto è attivo a inizio movimento vado in allarme!
			if(CHK_PROBE3D_PRESET){
				Fault = msg_errore_contatto_imprevisto;
				request = rq_emergenza;
				break;
			}
			
			i = (int) P_value;
			double save_posX = Vx[Ax].Cpos * Vx[Ax].Fix;	// salva la posizione
			double save_posY = Vx[Ay].Cpos * Vx[Ay].Fix;
			double save_posZ = Vx[Az].Cpos * Vx[Az].Fix;
			int save_time = time_counter;
			int ripetizioni = gdata->ripetizioni;
			if(ripetizioni<1) ripetizioni = 1;
			
			float save_Percent = Percent;
			if(Percent>100) Percent = 100;
			
			//Preset su contatto tastatore 3D: effettua pos assi lungo il movimento previsto
			//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
			ClearPosAssiData(&data);

			if(SqV[vct_out].flag_assi & xmove_c){
				data.X_value = Vx[Ax].Cpos * Vx[Ax].Fix + SqV[vct_out].len * SqV[vct_out].cosx * Vx[Ax].Fix;
				data.function |= X_funct;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				data.Y_value = Vx[Ay].Cpos * Vx[Ay].Fix + SqV[vct_out].len * SqV[vct_out].cosy * Vx[Ay].Fix;
				data.function |= Y_funct;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + SqV[vct_out].len * SqV[vct_out].cosz * Vx[Az].Fix;
				data.function |= Z_funct;
			}
			if(SqV[vct_out].auxint == F_feed_rate){
				data.function |= F_funct;
				vxi = data.F_value = SqV[vct_out].auxfloat;
			}
				
			probe3d_attivo &= ~probe3d_chk_contatto;//Ricerca contatto ON
			
		
			TST[i].pt_prb.x = 0;
			TST[i].pt_prb.y = 0;
			TST[i].pt_prb.z = 0;
			
			//Ripete per il numero di volte richiesto
			int n = 0;
			for(n=0;n<ripetizioni;n++){

				probing_data.mdata = &data;
				probing_data.attesa_ripetizione_ms = gdata->attesa_ripetizione_ms;
				probing_data.velocita_fine = gdata->velocita_fine;
	
				if(Probe3D_RicercaContattoEx(&probing_data)){
					if(probe3d_attivo) probe3d_attivo |= probe3d_chk_contatto;//Ricerca contatto ALM
					request = rq_emergenza;
					break;
				}

				dzs = (probe3d_preset-Vx[Az].Cpos * Vx[Az].Fix) - X_zam;
			
				//Memorizza xyz in punto, Z relativa allo 0, XY rispetto l'origine corrente
				TST[i].pt_prb.x += Vx[Ax].Cpos * Vx[Ax].Fix - probe3d_offset_X;	//SOTTRAGGO OFFSET PER OTTENERE POSIZIONE RISPETTO T1
				TST[i].pt_prb.y += Vx[Ay].Cpos * Vx[Ay].Fix - probe3d_offset_Y;
				TST[i].pt_prb.z += (probe3d_preset-Vx[Az].Cpos * Vx[Az].Fix);
				
				if(ripetizioni>1){
					V3 delta = {0};
					if(data.function & X_funct)
						delta.x = save_posX-Vx[Ax].Cpos * Vx[Ax].Fix;
					if(data.function & Y_funct)
						delta.y = save_posY-Vx[Ay].Cpos * Vx[Ay].Fix;
					if(data.function & Z_funct)
						delta.z = save_posZ-Vx[Az].Cpos * Vx[Az].Fix;
						
					double svincolo = 1;
					double len = V3_GetNorm(&delta);
					if(len>svincolo)
						//Normalizza il vettore alla lunghezza svincolo
						V3_Product(&delta,svincolo/len,&delta);
					
					//Calcola il punto finale del movimento di svincolo
					delta.x += Vx[Ax].Cpos * Vx[Ax].Fix;
					delta.y += Vx[Ay].Cpos * Vx[Ay].Fix;
					delta.z += Vx[Az].Cpos * Vx[Az].Fix;
					
					//Effettua il movimento di svincolo
					posX = delta.x;
					posY = delta.y;
					posZ = delta.z;
					Pos_assi(xmove_c | ymove_c | zmove_c);
				}
			}
			
			//Ripristino posizione iniziale
			posX = save_posX;
			posY = save_posY;
			posZ = save_posZ;
			Pos_assi(xmove_c | ymove_c | zmove_c);
			
			//Effettua la media
			TST[i].pt_prb.x /= ripetizioni;
			TST[i].pt_prb.y /= ripetizioni;
			TST[i].pt_prb.z /= ripetizioni;
		
			//Salva i dati
			TST[i].flag |= FLG_TST_ESEGUITA;
			TST[i].pt_rel.x = TST[i].pt_prb.x - X_xpi;
			TST[i].pt_rel.y = TST[i].pt_prb.y - X_ypi;
			TST[i].pt_rel.z = TST[i].pt_prb.z - X_zam;
			
			TST[i].pt_abs = TST[i].pt_prb;
			TST[i].pt_abs.z = probe3d_preset-TST[i].pt_prb.z;
				
			int j=snprintf(usb_buf,SIZEOF_USB_BUF, mlc_fmt, SqV[vct_out].nro_blocco_iso, dzs);
			Write_stringa(usb_buf,j);
			
			//Dati utilizzabili da skipper per la tabella dei punti di tastatura
			j=snprintf(usb_buf,SIZEOF_USB_BUF,"\\123=P%d X%.3f Y%.3f Z%.3f\r",i,TST[i].pt_rel.x,TST[i].pt_rel.y,dzs);
			Write_stringa(usb_buf,j);
			
			AvviaElaborazioneIso();
			
			if(probe3d_attivo) probe3d_attivo |= probe3d_chk_contatto;//Ricerca contatto OFF
			
			if(save_Percent!=Percent && Percent==100)
				Percent = save_Percent;
			
			break;}	
			
		case G124_ricerca_contatto_calibro:
		case G125_ricerca_contatto_calibro:{
			//Esegue il vettore corrente come G1 ricercando il contatto con il calibro lineare
			SqV[vct_out].cmd = null_vect;
			
			pos_intermedia_cage = 0.2;
			
			//Controllo posizione attuale del calibro: se la compressione a inizio movimento è maggiore di 0.2 vado in allarme!
			if(pos_corrente_mm_cage>0.2 && flag_debug!=101){
				Fault = msg_errore_contatto_imprevisto;
				request = rq_emergenza;
				break;
			}
			
			i = (int) P_value;
			double save_posX = Vx[Ax].Cpos * Vx[Ax].Fix;	// salva la posizione
			double save_posY = Vx[Ay].Cpos * Vx[Ay].Fix;
			double save_posZ = Vx[Az].Cpos * Vx[Az].Fix;
			int save_time = time_counter;
			
			if(SqV[vct_out].auxint == F_feed_rate) Ve = SqV[vct_out].auxfloat;
			else Ve = 30.0;
			
			float limite_vel = Ve;
			if(SqV[vct_out].Vmt>limite_vel) SqV[vct_out].Vmt=limite_vel;
			
			float save_Percent = Percent;
			if(Percent>100) Percent = 100;
			
			//Calcola le posizioni assolute di fine movimento, quindi il movimento relativo da compiere
			float cos_X = 0, X_rel = 0;
			float cos_Y = 0, Y_rel = 0;
			float cos_Z = 0, Z_rel = 0;
			float len = 0;
			
			if(SqV[vct_out].flag_assi & xmove_c){
				X_rel = SqV[vct_out].len * SqV[vct_out].cosx * Vx[Ax].Fix;
				len += X_rel*X_rel;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				Y_rel = SqV[vct_out].len * SqV[vct_out].cosy * Vx[Ay].Fix;
				len += Y_rel*Y_rel;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				Z_rel = SqV[vct_out].len * SqV[vct_out].cosz * Vx[Az].Fix;
				len += Z_rel*Z_rel;
			}
			
			len = sqrtd(len);
			cos_X = X_rel/len;
			cos_Y = Y_rel/len;
			cos_Z = Z_rel/len;
		
			//Preset su contatto calibro lineare: effettua pos assi lungo il movimento previsto
			//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
			ClearPosAssiData(&data);
			data.function = F_funct;
			data.F_value = Ve;
			
			if(SqV[vct_out].flag_assi & xmove_c){
				data.X_value = Vx[Ax].Cpos * Vx[Ax].Fix + X_rel;
				data.function |= X_funct;
			}
			if(SqV[vct_out].flag_assi & ymove_c){
				data.Y_value = Vx[Ay].Cpos * Vx[Ay].Fix + Y_rel;
				data.function |= Y_funct;
			}
			if(SqV[vct_out].flag_assi & zmove_c){
				data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + Z_rel;
				data.function |= Z_funct;
			}
			
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
			data.asm_routine = (char*)&CheckContattoCalibro;

			flag_check_preset = 0;
			if(PosAssi(&data)){
				request = rq_emergenza;
				break;
			}
			
			if(!flag_check_preset){
				Fault = msg_err_max_discesa;
				request = rq_emergenza;
				break;
			}
			
			//Delay
			Delay_Msec(delay_lettura_probe);
			
			//Coordinate ripristino posizione
			posX = save_posX;
			posY = save_posY;
			posZ = save_posZ;
			
			dzs = (cage_Z-Vx[Az].Cpos * Vx[Az].Fix) + cos_Z * pos_corrente_mm_cage - X_zam;
			
			// memorizza xyz in punto, Z relativa allo 0, XY rispetto l'origine corrente
			TST[i].flag |= FLG_TST_ESEGUITA;
			TST[i].pt_prb.x = Vx[Ax].Cpos * Vx[Ax].Fix - cos_X * pos_corrente_mm_cage - cage_X;	//SOTTRAGGO OFFSET PER OTTENERE POSIZIONE RISPETTO T1
			TST[i].pt_prb.y = Vx[Ay].Cpos * Vx[Ay].Fix - cos_Y * pos_corrente_mm_cage - cage_Y;
			TST[i].pt_prb.z = (cage_Z-Vx[Az].Cpos * Vx[Az].Fix) + cos_Z * pos_corrente_mm_cage;
			
			TST[i].pt_rel.x = TST[i].pt_prb.x - X_xpi;
			TST[i].pt_rel.y = TST[i].pt_prb.y - X_ypi;
			TST[i].pt_rel.z = TST[i].pt_prb.z - X_zam;
			
			/*
			Settaggio posizione ISO spostata su GetIso!
			//Questa operazione ha senso solo per tastature Z!
			TST[i].pt_pos_iso.x = TST[i].pt_prb.x - X_xpi;
			TST[i].pt_pos_iso.y = TST[i].pt_prb.y - X_ypi;
			*/
						
			//Dati che possono essere utilizzati da PigrecoGold x calibrazione lente. Vuole posizione XY rispetto centro rotazione assi ==> coordinate ISO
			snprintf(usb_buf,SIZEOF_USB_BUF,"\\124=P%d X%.3f Y%.3f Z%.3f",i,TST[i].pt_rel.x,TST[i].pt_rel.y,dzs);
			int j = 0;
			for(j=Aa;j<HMA;j++){
				if(VxAbi(j)){
					float pos = Vx[j].Cpos * Vx[j].Fix;
					int n = strlen(usb_buf);
					snprintf(usb_buf+n, SIZEOF_USB_BUF-n," %c%.3f",Vx[j].Sa,pos);
				}
			}
			strcat(usb_buf,"\r\n");
			j=strlen(usb_buf);
			Write_stringa(usb_buf,j);
			
			AvviaElaborazioneIso();
			
			//Ripristino posizione iniziale
			Pos_assi(xmove_c | ymove_c | zmove_c);
			
			if(save_Percent!=Percent && Percent==100)
				Percent = save_Percent;
			
			break;	}	
			
		case F_feed_rate:
			SqV[vct_out].cmd = null_vect;
			Ve = vxi = vzi = SqV[vct_out].auxfloat;
			break;

		case S_spindle_speed:
			SqV[vct_out].cmd = null_vect;
			vcf = SqV[vct_out].auxfloat;
			Set_Spindle_Speed();
			/*
			icf = (int) (kfresa * (float)vcf / (float)vmf);
			ANALOGICA_SPINDLE(icf);*/
			break;

		case update_Epi:
			SqV[vct_out].cmd = null_vect;

			X_xpi = SqV[vct_out].xid;
			X_ypi = SqV[vct_out].yid;
			X_zpi = SqV[vct_out].zid;
			X_api = SqV[vct_out].aid;
			X_bpi = SqV[vct_out].bid;
			X_cpi = SqV[vct_out].cid;
			X_vpi = SqV[vct_out].vid;
			X_wpi = SqV[vct_out].wid;
			X_zam = SqV[vct_out].auxfloat;
			
			Send_Fparm(X_xpi, RxTx_exi);
			Send_Fparm(X_ypi, RxTx_eyi);
			Send_Fparm(X_zpi, RxTx_ezi);
			Send_Fparm(X_api, RxTx_eki);
			Send_Fparm(X_bpi, RxTx_ehi);
			Send_Fparm(X_cpi, RxTx_eci);
			Send_Fparm(X_vpi, RxTx_evi);
			Send_Fparm(X_wpi, RxTx_ewi);;
			
			Send_Fparm(X_zam, RxTx_zam);
			Send_Iparm(SqV[vct_out].auxint, RxTx_ntc);
			break;

		case T_turret:
			SqV[vct_out].cmd = null_vect;
			X_nuc = nts = SqV[vct_out].auxint;
			break;

		case M06_change_tool:{
			SqV[vct_out].cmd = null_vect;
			
			int save_time = time_counter;
			
			//Rimosso il 31/10/2023 non eseguiva il cambio utensile già calcolato ==> generava errore encoder!!
			//I comando M6 possono solo essere filtrati in fase di GetIso, ma se il comando tastatura è successivo alla TxM6 il cambio devo farlo!
			//niente cambio se sono in tastatura
			//if((probe_flg == M252_Esegue_Tastatura) || (probe_flg == M254_Esegue_Tastatura)) break;

			Gruppo_Mandrino(GM_ARRESTO);

			if(cgm == TGM_ATC) {
				if(acu & acu_abilita_cu) {				// se esiste c.u., attua il cambio utensile
					if(CU_cambio_utensile(nts)) request = rq_emergenza;
				}
			}
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			
			break;}
			
		case M06_deposit_tool:{		// --- M06 DEPOSITO UTENSILE
			SqV[vct_out].cmd = null_vect;
			
			int save_time = time_counter;
			
			if(probe_flg) break;				// niente cambio se sono in tastatura

			Gruppo_Mandrino(GM_ARRESTO);

			if(!Fault && cgm == TGM_ATC) {		// se esiste cambio utensile
				if((acu & acu_abilita_cu)!=0 && sdc){
					CU_deposito_utensile(ntc);
					posZ = 0;
					Pos_assi(zmove_c);
					Muovi_Magazzino(M_CHIUDE_MAGUT,true);
				}
			}
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}
			
		case M06_custom_tool:{
			//Effettua abbassamento custom tool se definito
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			X_nct=SqV[vct_out].auxint-40;
			CustomToolDw(X_nct);
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}

		case M00_pause:{			// --- M00 PAUSA
			SqV[vct_out].cmd = null_vect;
			t = SqV[vct_out].auxint;
			bool stopElabIso = (SqV[vct_out].auxfloat==1);
			
			if(t) {
				time = time_counter;
				do {
					if(Check_Allarmi(chk_emergenza,0))
						return;	
					if(request == rqhome){
						// passa nello stato inattivo
						status &= clear_stato_run;
						status &= clear_stato_pausa;
						request = rq_stop_run;
						return;
					}
					
					//Se c'è una richiesta pendente e la devo gestire
					if(sw_request){
						switch(sw_request){
						case srq_cmd_idle_status:
						case srq_cmd_null_status:
						case srq_cmd_jog:
						case srq_cmd_start:
						case srq_cmd_start_procedure:
						case srq_cmd_stop:
						case srq_cmd_stop_as_is:
						case srq_cmd_gohome:
						case srq_cmd_check_tool:
						case srq_cmd_preset_tool:
						case srq_cmd_load_iso:
							//Passa la gestione al programma chiamante
							return;
						
						case srq_cmd_pause:
						case srq_cmd_continue:
							sw_result=1;
							sw_request=srq_null;
							break;
						}	
					}
				} while (abs(time_counter-time) < (t * msec));
				break;
			}

			status |= stato_pausa;
			Gestione_Led(led_pausa, 1);		// accende led pausa
			do {
				if(Check_Allarmi(chk_emergenza,0))
					return;		 
				if(request == rqhome){
					// passa nello stato inattivo
					status &= clear_stato_run;
					status &= clear_stato_pausa;
					request = rq_stop_run;
					Gestione_Led(led_pausa, 0);		// spegne led pausa
					return;
				}
				
			} while (request != rq_pause);
			
			if(stopElabIso)
				AvviaElaborazioneIso();
			
			request=0;
			Gestione_Led(led_pausa, 0);		// spegne led pausa
			status &= clear_stato_pausa;
			break;}

		case M02_program_end:
			SqV[vct_out].cmd = null_vect;
			nbe=SqV[vct_out].nro_blocco_iso;		// aggiorna n.ro blocchi eseguiti
			vct_tot--;								// solo per un controllo
			status &= clear_stato_run;				// passa nello stato inattivo
			
			if(probe_flg) {
				sprintf(usb_buf,"\\mlc=eof\r\n");
				Write_stringa(usb_buf,strlen(usb_buf));
			}
			if(X_probe_flg) CheckCalDataFunction(X_probe_flg);
			break;

		case M951_conta_pezzi:
			SqV[vct_out].cmd = null_vect;
			cmi++;
			if(nmi) {
				if(cmi >= nmi) status &= clear_stato_run;	// passa nello stato inattivo
			}
			break;

		case M07_cooling1_on:				// on nebulizzatore 1 (=liquido)
		case M08_cooling2_on:				// nebulizzatore 2 (=aria)
			SqV[vct_out].cmd = null_vect;
			E_neb |= SqV[vct_out].auxint;
			Spray_on();
			break;

		case M09_cooling1_off:				// off nebulizzatore 1
		case M10_cooling2_off:			// off nebulizzatore 2
			SqV[vct_out].cmd = null_vect;
			E_neb &= ~(SqV[vct_out].auxint);
			Spray_on();
			break;

		case M03_avvio_fresa_cw:{	// --- M03 GRUPPO MANDRINO ON
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			X_gmc = SqV[vct_out].auxint;
			SPD_reverse = 3;
			if(Gruppo_Mandrino(GM_START)) {
				status &= clear_stato_run;
				request = rq_emergenza;
			}
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}
			

		case M04_avvio_fresa_ccw:{	// --- M04 GRUPPO MANDRINO ON
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			X_gmc = SqV[vct_out].auxint;
			SPD_reverse = 4;
			if(Gruppo_Mandrino(GM_START)) {
				status &= clear_stato_run;
				request = rq_emergenza;
			}
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}

		case UCM_OFF:
		case M05_arresto_fresa:{
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			Gruppo_Mandrino(GM_ARRESTO);
			X_gmc = -1;
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}
			
		case cmd_M50:
			SqV[vct_out].cmd = null_vect;
			Gruppo_Mandrino(GM_ARRESTO);
			ACCESSORI_OFF;
			break;

		case M60:		
			SqV[vct_out].cmd = null_vect;
			M60_OFF;
			break;
			
		case M61:		
			SqV[vct_out].cmd = null_vect;
			M60_ON;
			break;

		case M62:
			SqV[vct_out].cmd = null_vect;
			M62_OFF;
			break;

		case M63:
			SqV[vct_out].cmd = null_vect;
			M62_ON;
			break;

		case M64:
			SqV[vct_out].cmd = null_vect;
			M64_OFF;
			break;
			
		case M65:
			SqV[vct_out].cmd = null_vect;
			M64_ON;
			break;

		case M70:		
			SqV[vct_out].cmd = null_vect;
			M70_OFF;
			break;
			
		case M71:		
			SqV[vct_out].cmd = null_vect;
			M70_ON;
			break;

		case M80:
			SqV[vct_out].cmd = null_vect;
			M80_OFF;
			break;
			
		case M81:
			SqV[vct_out].cmd = null_vect;
			M80_ON;
			break;

		case M90_in_on_auxiliary:		// attesa cambio stato da "0" a "1" segnale HOMEEXT (bit3) porta IAX
			SqV[vct_out].cmd = null_vect;
			R_IAX=IAX_port;
			R_IAX&=on_in_aux;
			// se R_IAX=8 allora aspetto che il segnale diventi = 0 oppure se e' richiesto uno stop
			if(R_IAX==8) {
				do {
					if(Check_Allarmi(chk_emergenza | chk_user, 0)) return;
					R_IAX=IAX_port;
					R_IAX&=on_in_aux;
				}while (R_IAX!=0);
			}
			break;

		case M91_in_off_auxiliary:		// attesa cambio stato da "1" a "0" segnale HOMEEXT (bit3) porta IAX
			SqV[vct_out].cmd = null_vect;
			R_IAX=IAX_port;
			R_IAX&=on_in_aux;
			// se R_IAX=0 allora aspetto che il segnale diventi = 1 oppure se e' richiesto uno stop
			if(R_IAX==0) {
				do {
					if(Check_Allarmi(chk_emergenza | chk_user, 0)) return;
					R_IAX=IAX_port;
					R_IAX&=on_in_aux;
				}while (R_IAX!=8);
			}
			break;

		case spray_set:
			E_neb = SqV[vct_out].auxint;
			SqV[vct_out].cmd = null_vect;
			break;

		case M199:
			SqV[vct_out].cmd = null_vect;
			i=sprintf(usb_buf,"\\199=%d\r\n",SqV[vct_out].auxint);
			Write_stringa(usb_buf,i);
			break;
			
		case M200:
		case M201:
		case M202:
		case M203:
		case M204:
		case M205:
		case M206:
		case M207:
		case M208:
		case M209:{
			int i = cmd-M200;
			VETTORE_M200 *v200 = (VETTORE_M200 *)&SqV[vct_out];
			int save_time = time_counter;
			
			SqV[vct_out].cmd = null_vect;
						
			Subprogram_Start(M_ISO_M200+i,
				&M200ProgData[i],
				Seq_M200,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user|chk_sw_request,
				0,&v200->data,
				true);
				
			//Sblocca elaborazione iso se era stata bloccata
			if(v200->stop_elab_iso)
				AvviaElaborazioneIso();
				
			if(((M200ProgData[i].function & (M_funct|P_funct)) == (M_funct|P_funct)) && (M200ProgData[i].M_value == 780)){
				//Chiamata a procedura ISO
				Init_Var_Eldata();
				Init_Data_Vettori();
				if(Init_Pnt_Fifo_Procedure_Iso(M200ProgData[i].P_value))
					request = rq_emergenza;				
			}

			pieceTimers.timer_LOAD += (time_counter-save_time)/50;	//M200.x
			cycleTimers.timer_LOAD += (time_counter-save_time)/50;	//M200.x
			return;}
			
		case M265_Cage_jump:
			SqV[vct_out].cmd = null_vect;
			posZ = SqV[vct_out].zid;
			Pos_assi(zmove_c);
			break;
		
		case M270_Start_Probing:
			//Serve a pigreco per la calibrazione lente
			X_acs = ACS_CAGE;
			SqV[vct_out].cmd = null_vect;
			i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\270\r\n");
			Write_stringa(usb_buf,i);
			break;
			
		
		case M271_End_Probing:
			//Serve a pigreco per la calibrazione lente
			SqV[vct_out].cmd = null_vect;
			X_acs = ACS_NULL;
			i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\271\r\n");
			Write_stringa(usb_buf,i);
			
			if(X_probe_flg) CheckCalDataFunction(X_probe_flg);
		
			X_probe_flg = 0;
			break;

					
		case M273_End_Probing:
			SqV[vct_out].cmd = null_vect;	
			break;
					
		case M252_2_Start_Probing:
		case M274_Start_Probing:{
			X_acs = ACS_PROBE_3D;
			
			if(X_enableaAdditionalLimitsCheck){
				V9 pos;
				V9_GetPosAssi(&pos,0);
				if(!CheckCollisionBox(&pos,NULL,
					probe3d_offset_X,
					probe3d_offset_Y,
					probe3d_preset,
					true)){
			
					//Il punto di discesa sarebbe in collisione!		
					goto set_error;
				}
			}
			
			//Accende se necessario il tastatore!
			Probe3D_DownOn();
			SqV[vct_out].cmd = null_vect;
			break;}
					
		case M275_End_Probing:
			//Spegne se necessario il tastatore!
			Probe3D_UpOff();
			X_acs = ACS_NULL;
			SqV[vct_out].cmd = null_vect;
			break;	

		case StartProbing_ACS_PROBE:
			SqV[vct_out].cmd = null_vect;
			X_acs = ACS_PROBE;
			break;
			
		case EndProbing_ACS_PROBE:
			SqV[vct_out].cmd = null_vect;
			X_acs = ACS_NULL;
			break;
			
// --- CONTROLLO MORSE ------------------------------------------


		case M311_Carico_dx:			// Carro dx in carico
			SqV[vct_out].cmd = null_vect;
			Subprogram_Start(M_ISO_M200,
				&M200ProgData[0],
				Seq_M200,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
			break;

		case M312_Lavoro_dx:			// Carro dx pronto?
			SqV[vct_out].cmd = null_vect;
			Subprogram_Start(M_ISO_M201,
				&M200ProgData[0],
				Seq_M200,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
			break;

		case M313_Carico_sx:			// Carro sx in carico
			SqV[vct_out].cmd = null_vect;
			Subprogram_Start(M_ISO_M202,
				&M200ProgData[0],
				Seq_M200,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
			break;

		case M314_Lavoro_sx:			// Carro sx pronto?
			SqV[vct_out].cmd = null_vect;
			Subprogram_Start(M_ISO_M203,
				&M200ProgData[0],
				Seq_M200,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
			break;


// --- CAMBIO ANELLI ------------------------------------------


		case M205_Cambio_anelli:{			// Cambio anelli
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			
			Gruppo_Mandrino(GM_ARRESTO);

			status |= stato_load;
			if(Cambio_Anelli(M_SCARICO_ANELLO)) goto lb_error;
			if(Cambio_Anelli(M_DEPOSITO_ANELLO)) goto lb_error;
			if(Cambio_Anelli(M_PRELIEVO_ANELLO)) goto lb_error;
			if(Cambio_Anelli(M_CARICO_ANELLO)) goto lb_error;
			lb_error:
			
			pieceTimers.timer_LOAD += (time_counter-save_time)/50;	//M205_Cambio_anelli + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50;	//M205_Cambio_anelli + stato_load
			
			status &= ~stato_load;
			break;}


// --- GIRATUBO ------------------------------------------


		case M206_Giratubo:		// gira tubo avanti
			SqV[vct_out].cmd = null_vect;
			Gruppo_Mandrino(GM_ARRESTO);
//ddt			GiraTubo_Sequence(M_GIRATUBO_AVANTI);
			break;

		case M207_Giratubo:		// gira tubo indietro
			SqV[vct_out].cmd = null_vect;
			Gruppo_Mandrino(GM_ARRESTO);
//ddt			GiraTubo_Sequence(M_GIRATUBO_INDIETRO);
			break;


// --- CARICA LASTRA -------------------------------------------


		case M208_Carica_Lastra:{		// Carica lastra
			SqV[vct_out].cmd = null_vect;
			ycl = SqV[vct_out].auxfloat;
			int save_time = time_counter;
			
			Gruppo_Mandrino(GM_ARRESTO);

			status |= stato_load;
			if(!Fault) Carica_Lastra(M_CARICA_LASTRA_Y);
			if(Fault_p == msg_cl_vuoto) {
				request = rq_pause;						// CN in pausa
			}
				
			pieceTimers.timer_LOAD += (time_counter-save_time)/50;	//M208_Carica_Lastra + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50;	//M208_Carica_Lastra + stato_load
			
			status &= ~stato_load;
			break;}
			
			
		case M209_Carica_Lastra:{		// Carica lastra rulli
			SqV[vct_out].cmd = null_vect;
			ycl = SqV[vct_out].auxfloat;
			int save_time = time_counter;

			Gruppo_Mandrino(GM_ARRESTO);

			status |= stato_load;
			if(!Fault){
				Carica_Lastra(M_CARICA_LASTRA_RULLI);
				//Va in pausa se errore presa vuoto
				if(Fault_p == msg_cl_vuoto){
					request = rq_pause;						// CN in pausa
				}
			}
			status &= ~stato_load;
						
			pieceTimers.timer_LOAD += (time_counter-save_time)/50;	//M209_Carica_Lastra + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50;	//M209_Carica_Lastra + stato_load
			
			break;}

			
// --- SATINATRICE -----------------------------------------------


		case M210_Sat_off:
			SqV[vct_out].cmd = null_vect;
			SATINATRICE_UP;
			break;

		case M211_Sat_on:
			SqV[vct_out].cmd = null_vect;
			SATINATRICE_DW;
			break;


// --- TAVOLA ROTANTE PNEUMATICA -------------------------------------------


		case M212_ruota_tavola:		// rotazione tavola
			SqV[vct_out].cmd = null_vect;
			break;

		case M213_chk_ruota_tavola:	// Controllo pedale e Rotazione Tavola
			SqV[vct_out].cmd = null_vect;
			break;
			
		case M214_apri_morsa:		// apri morsa
			SqV[vct_out].cmd = null_vect;
			break;

		case M216_chiudi_morsa:		// chiudi morsa
			SqV[vct_out].cmd = null_vect;
			break;


// --- TAVOLA ROTANTE STANDARD ---------------------------------


		case M217_Rotazione_Tavola:{
			
			int save_time = time_counter;
			
			// controllo pos assi YZ = 0
			ftmp = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
			if(fabs(ftmp) >	0.1) Fault = msg_alm_posYZ;

			ftmp = (float)Vx[Az].Cpos * Vx[Az].Fix;
			if(fabs(ftmp) >	0.1) Fault = msg_alm_posYZ;
			if(Fault) {
				status &= clear_stato_run;
				request = rq_pause;
				SqV[vct_out].cmd = null_vect;
				return;
			}
		
			//Inizio attesa se carico non pronto
			bool fine_attesa = CHK_CONSENSO_PLC;

			while(!fine_attesa) {
				
				//Imposto stato di attesa
				status |= stato_load;
				
				if(Check_Allarmi(chk_emergenza |
								 chk_drive |
								 chk_user,
								 0)) {
					request = rq_emergenza;
					break;
				}
			
				//Se c'è una richiesta pendente e la devo gestire
				if(sw_request){
					switch(sw_request){
					case srq_cmd_idle_status:
					case srq_cmd_null_status:
					case srq_cmd_jog:
					case srq_cmd_start:
					case srq_cmd_start_procedure:
					case srq_cmd_stop:
					case srq_cmd_stop_as_is:
					case srq_cmd_gohome:
					case srq_cmd_check_tool:
					case srq_cmd_preset_tool:
					case srq_cmd_load_iso:
						//Passa la gestione al programma chiamante
						status &= ~stato_load;
						return;
					
					case srq_cmd_pause:
					case srq_cmd_continue:
						sw_result=1;
						sw_request=srq_null;
						break;
					}	
				}
			
				if(request == rq_pause)
					break;
					
				if(CHK_CONSENSO_PLC)
					fine_attesa = true;
			
			} 
			//Interrompo stato di attesa
			status &= ~stato_load;
		
			consenso_CN = 0;
			
			pieceTimers.timer_LOAD += (time_counter-save_time)/50;	//M217_Rotazione_Tavola + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50;	//M217_Rotazione_Tavola + stato_load
			
			if(fine_attesa){
				SqV[vct_out].cmd = null_vect;
				
				//Se accessorio Yumi presente su macchina multi-mandrino
				if((acs & Caricatore_Yumi)  && YUMI_GET_PRESENZA){
				
					//Se richiesto effettuo preset mandrini!
					if(CHK_CONTROLLO_INTEGRITA_UTENSILE){
					
						//Morsa con preset interna, effettua il preset dei mandrini!
						float save_x = Vx[Ax].Cpos * Vx[Ax].Fix;
						float save_y = Vx[Ay].Cpos * Vx[Ay].Fix;
						float save_z = Vx[Az].Cpos * Vx[Az].Fix;
						float save_a = Vx[Aa].Cpos * Vx[Aa].Fix;
						float save_b = Vx[Ab].Cpos * Vx[Ab].Fix;
						float save_c = Vx[Ac].Cpos * Vx[Ac].Fix;
						float save_v = Vx[Av].Cpos * Vx[Av].Fix;
						float save_w = Vx[Aw].Cpos * Vx[Aw].Fix;
	
						save_time = time_counter;
						
						//Alzo Z
						posZ = 0.0;
						if(Pos_assi(zmove_c)){
							request = rq_emergenza;
							break;
						}
					
						//Posiziono asse A: per la rotazione mi affido alla posizione delle eventuali
						//bascule effettuate da ISO
						posA = 0.0;
						if(Pos_assi(amove_c)){
							request = rq_emergenza;
							break;
						}
						
						ControlloIntegritaUtensile(0,0.1,true);
						
						//Ripristino la posizione degli assi antecedente al controllo integrita
						posZ = 0.0;
						if(Pos_assi(zmove_c)){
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
						int cmd = xmove_c|ymove_c;
						if(Vx[Ab].Pa && save_b != (Vx[Ab].Cpos * Vx[Ab].Fix)) cmd|=bmove_c;
						if(Vx[Ac].Pa && save_c != (Vx[Ac].Cpos * Vx[Ac].Fix)) cmd|=cmove_c;
						if(Vx[Av].Pa && save_v != (Vx[Av].Cpos * Vx[Av].Fix)) cmd|=vmove_c;
						if(Vx[Aw].Pa && save_w != (Vx[Aw].Cpos * Vx[Aw].Fix)) cmd|=wmove_c;
				
						if(Pos_assi(cmd)){
							request = rq_emergenza;
							break;
						}
					
						posA = save_a;
						if(Pos_assi(amove_c)){
							request = rq_emergenza;
							break;
						}
					
						posZ = save_z;
						if(Pos_assi(zmove_c)){
							request = rq_emergenza;
							break;
						}
						
						pieceTimers.timer_PRESET += (time_counter-save_time)/50;
						cycleTimers.timer_PRESET += (time_counter-save_time)/50;
					}
				}	
				
				if(opt & opt_abil_timer_produzione){
					if((atp & ATP_NO_M217)==0){
						OnPieceCompleted(); //M217
						dati_produzione_inviati = true;
					}
				}
			}
			
			break;}
			
		case M280_IncrementCyleCounter:
			//Trasmette timer produzione ed incrementa numero cicli
			OnPieceCompleted(); //M280
			
			dati_produzione_inviati = true; //M280
			
			SqV[vct_out].cmd = null_vect;
			break;
			
// --------------------------------------------------------------


		case M218_preset:{			// Preset function
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			if(Preset(false, SqV[vct_out].auxfloat, 0.0,true)) {
				status &= clear_stato_run;
				request = rq_pause;
			}
			
			pieceTimers.timer_PRESET += (time_counter-save_time)/50;
			cycleTimers.timer_PRESET += (time_counter-save_time)/50;
	
			break;}
			
		case M219_preset_calibro:{
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			if(PresetCalibro(0,false))
				request = rq_emergenza;
				
			pieceTimers.timer_PRESET += (time_counter-save_time)/50;
			cycleTimers.timer_PRESET += (time_counter-save_time)/50;
	
			break;}
			
		case M231_limite_tastatura:	// limite x tastatura
			SqV[vct_out].cmd = null_vect;
			lmt = SqV[vct_out].auxfloat;
			break;

		case M232_tastatura:			// Preset function x tastatura
			SqV[vct_out].cmd = null_vect;
			if(Preset(false, SqV[vct_out].auxfloat, lmt,true)) status &= clear_stato_run;
			else {
				Send_Iparm(100, RxTx_inf);
				SetPosAbs(Az,dzs);
			}
			break;

		case M233_mappatura:			// mappatura
			SqV[vct_out].cmd = null_vect;
			if(SqV[vct_out].flag_assi & xmove_c) m = 0;
			else m = 1;
			if(Mappatura(m, SqV[vct_out].auxint)) {
				status &= clear_stato_run;
				request = rq_pause;
			}
			
			SetPosAbs(Ax,(float)Vx[Ax].Cpos * Vx[Ax].Fix);
			SetPosAbs(Ay,(float)Vx[Ay].Cpos * Vx[Ay].Fix);
			
			Send_Iparm(cmd_pos_assi_ok, RxTx_cmd);
			break;

		case M223_execha:
			SqV[vct_out].cmd = null_vect;
			if(Controllo_Automatico_H(SqV[vct_out].auxint)) {
				status &= clear_stato_run;
				request = rq_pause;
			}
			else {
				SetPosAbs(Ax,(float)Vx[Ax].Cpos * Vx[Ax].Fix);
				SetPosAbs(Ay,(float)Vx[Ay].Cpos * Vx[Ay].Fix);
				SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);
				
				AvviaElaborazioneIso(); //Da M223_execha

				Send_All(Rid_daa);
			}
			break;
			
		case M240_consenso_cn_OFF:
			SqV[vct_out].cmd = null_vect;
			consenso_CN = 0;
			break;
			
		case M241_consenso_cn_ON:
			SqV[vct_out].cmd = null_vect;
			consenso_CN = 1;
			break;

		case M250_Probe_up:
			SqV[vct_out].cmd = null_vect;
			PROBE_UP;
			break;
			
		case M250_Cage_up:
			SqV[vct_out].cmd = null_vect;
			CageUp(true);
			break;
			
		case M250_Probe3D_up:{
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			Probe3D_UpOff();
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}

		case M251_Probe_dw:{
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			
			if((probe_flag & probe_pneumatico) && !CHK_PROBE_DW){
				PROBE_DW;
				Wait_Func(NULL,SqV[vct_out].auxint);
			}
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}
			
		case M251_LegacyProbe_dw:{
			//Funzione di abbassamento tastatore legacy, gestiva anche il calibro
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			
			PROBE_DW;
			//Azzera contatore encoder probe
			if(!(probe_flag & probe_no_zero)) AzzeraEncoderCalibro(SqV[vct_out].auxint);
			else Wait_Func(NULL,500);
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}
			
		case M251_Cage_dw:{
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			
			if(!CHECK_CAGE_DW){
				CageDw(true);
				//Azzera contatore encoder probe
				if(!(probe_flag & probe_no_zero)) AzzeraEncoderCalibro(SqV[vct_out].auxint);
				else if(!DEFINED_CHK_CAGE_DW) Wait_Func(NULL,500);
			}
			else{
				CageDw(true);
				
				//Se il calibro era già abbassato ==> azzera se necessario il contatore senza attendere
				if(!(probe_flag & probe_no_zero)) AzzeraEncoderCalibro(0);
			}
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}
			
		case M251_Probe3D_dw:{
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			
			if(X_enableaAdditionalLimitsCheck){
				//Prima di scendere effettua controllo collisioni!
				V9 pos;
				V9_GetPosAssi(&pos,0);
			
				if(!CheckCollisionBox(&pos,NULL,
					probe3d_offset_X,
					probe3d_offset_Y,
					probe3d_preset,
					true)){
			
					//Il punto di discesa sarebbe in collisione!		
					goto set_error;
				}
			}

			Probe3D_DownOn();
			
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}

			
		case M252_Esegue_Tastatura:{
			/*	Esegue la tastatura meccanica con avvicinamento in rapido alla quota di rapido dei parametri tastatore (solo la prima volta)
				quindi effettua un preset fino alla quota limite indicata nei parametri del tastatore. La quota tastata viene scorporata della
				zam e inviata a Skipper con comando mlc ==> utilizzabile con file cnt di tastatura percorso utensile
			*/
			SqV[vct_out].cmd = null_vect;
			
			float zrapido = probe_zrapido - zam;
			float zlimite = probe_zlimite - zam;

			if(!probe_is_down) {
				posZ = zrapido;
				if (Pos_assi(zmove_c)) goto set_error;
				probe_is_down++;
			}

			if(Fault = Preset(false, -probe_zsic, zlimite,true)) goto set_error;
		
			float zvalue = GetProbePreset() - dzs - zam;
			int nroblocco = SqV[vct_out].nro_blocco_iso;
			
			int j=snprintf(usb_buf,SIZEOF_USB_BUF, mlc_fmt, nroblocco, zvalue);
			Write_stringa(usb_buf,j);
			break;}
			
			

		case M252_1_Esegue_Tastatura:{
			//Effettua discesa Z fino a contatto

			SqV[vct_out].cmd = null_vect;
			
			VETTORE_PROBING *v = (VETTORE_PROBING*)&SqV[vct_out];
			
			double save_z = Vx[Az].Cpos * Vx[Az].Fix;
			
			float save_Percent = Percent;
			if(Percent>100) Percent = 100;
		
			//Preset su contatto tastatore: effettua pos assi lungo il movimento previsto
			//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta

			ClearPosAssiData(&data);
			data.function = F_funct;
			//La funzione di preset muove Z di 60 livelli/interrupt ==> dati:
			// -10000 imp/giro
			// -passo vite 5
			// -50000 interrupt/secondo
			// -720 livelli/impulso
			// ==> circa 2mm/sec
			// Tuttavia la velocità viene normalizzata rispetto l'asse X ==> serve una conversione

			data.F_value = 2. * Vx[Az].Fxi/Fxi_spazio_riferimento;
			data.Z_value = v->max_pos_ricerca_z;
			data.function |= Z_funct;
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
			data.asm_routine = (char*)&CheckContattoTastatore;

			flag_check_preset = 0;
			if(PosAssi(&data)){
				request = rq_emergenza;
				break;
			}
			
			if(!flag_check_preset){
				Fault = msg_err_max_discesa;
				request = rq_emergenza;
				break;
			}
			
			double z_contact = Vx[Az].Cpos * Vx[Az].Fix;
			
			dzs = (GetProbePreset()-z_contact) - X_zam;
			
			int j=snprintf(usb_buf,SIZEOF_USB_BUF, mlc_fmt, SqV[vct_out].nro_blocco_iso, dzs);
			Write_stringa(usb_buf,j);
			
			//Ripristino posizione iniziale
			if(v->sollevamento_z==0)
				posZ = save_z;
			else
				posZ = fmax(0,z_contact - v->sollevamento_z);
			
			Pos_assi(zmove_c);
			
			if(save_Percent!=Percent && Percent==100)
				Percent = save_Percent;
			
			break;}
			
		case LetturaQuotaCalibro:		// cattura quota 
			SqV[vct_out].cmd = null_vect;
			SqV[vct_out].flag_assi |= gage_on_c;
			SqV[vct_out].xid = Vx[Ax].Cpos * Vx[Ax].Fix;
			SqV[vct_out].yid = Vx[Ay].Cpos * Vx[Ay].Fix;
			SqV[vct_out].zid = Vx[Az].Cpos * Vx[Az].Fix;
			
			{
			//Delay per stabilizzare lettura e cage_delay
			int time_start = time_counter;
			while(time_counter-time_start<(TEMPO_ATTESA_CALIBRO+cage_delay)*msec) Polling();
			}
			
			SqV[vct_out].aid = pos_corrente_mm_cage;
			SqV[vct_out].auxint = 0;
			break;
			
			
		case M256_Cage_UP:			// svincolo 
			SqV[vct_out].cmd = null_vect;
			ftmp = Vx[Az].Cpos * Vx[Az].Fix;
			if(fabs(ftmp) > probe_zrapido) {
				posZ = cage_zrapido;
				Pos_assi(zmove_c);
			}
			break;
			
			
		case M257_Cage_DW:
			SqV[vct_out].cmd = null_vect;
			posZ = cage_zrapido;
			if (Pos_assi(zmove_c)) break;
			//Passa a controllo contatto
				
		case ControlloContattoCalibro:
			SqV[vct_out].cmd = null_vect;
			if(fabs(pos_corrente_mm_cage) < 1.0){

				//Preset su contatto calibro lineare: effettua pos assi lungo il movimento previsto
				//per il vettore, quindi si arresta appena viene raggiunta la compressione richiesta
				POS_ASSI_DATA data;
				ClearPosAssiData(&data);
				data.function = F_funct;
				data.F_value = vxr;
			
				//Dato uno spazio di decelerazione di 5mm valuta la massima velocità del movimento:
				float sd = 5;				//Spazio Decelerazione
				float acc = Vx[Az].mx_Acc;	//Accelerazione Z
				float vmax = sqrt(sd*2*acc);//S=V^2/2a ==> V=sqrt(S*2a)
				if(data.F_value>vmax) data.F_value = vmax;
			
				//La quota di massima discesa viene passata nel campo auxfloat
				data.Z_value = SqV[vct_out].auxfloat;
				data.function |= Z_funct;
				data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
				data.asm_routine = (char*)&CheckContattoCalibro;

				float save_Percent = Percent;
				if(Percent>100) Percent = 100;
				float save_pos_intermedia_cage = pos_intermedia_cage;
				pos_intermedia_cage = 1;//0.2;
			
				flag_check_preset = 0;
				if(PosAssi(&data)){
					request = rq_emergenza;
					break;
				}
			
				if(!flag_check_preset){
					Fault = msg_err_max_discesa;
					request = rq_emergenza;
					break;
				}
			
				pos_intermedia_cage = save_pos_intermedia_cage;
	
				//Delay per stabilizzare lettura
				int time_start = time_counter;
				while(time_counter-time_start<100*msec) Polling();	
							
				//Verifica i due comandi successivi, se il primo è uno svincolo o è una lettura e il successivo è uno svincolo allora non effettua abbassamento poichè non serve!
				bool salta_abbassamento = false;
				
				int vct_next = vct_out;
				vct_next++;
				if(vct_next == nro_max_vettori) vct_next = 0;
				
				if(SqV[vct_next].cmd == linear_jump || SqV[vct_next].cmd == G52_non_azzera_giri || SqV[vct_next].cmd == G52)
					salta_abbassamento=true;
				else if(SqV[vct_next].cmd == LetturaQuotaCalibro){
					vct_next++;
					if(vct_next == nro_max_vettori) vct_next = 0;
					if(SqV[vct_next].cmd == linear_jump || SqV[vct_next].cmd == G52_non_azzera_giri || SqV[vct_next].cmd == G52)
						salta_abbassamento=true;
					else if(SqV[vct_next].cmd == M00_pause){
						vct_next++;
						if(vct_next == nro_max_vettori) vct_next = 0;
						if(SqV[vct_next].cmd == linear_jump || SqV[vct_next].cmd == G52_non_azzera_giri || SqV[vct_next].cmd == G52)
							salta_abbassamento=true;
					}
				}
				
				Percent = save_Percent;
				
				if(!salta_abbassamento){
					//Delay per stabilizzare lettura
					Delay_Msec(100);
											
					//Lettura quota effettiva e posizionamento alla quota intermedia
					posZ = Vx[Az].Cpos * Vx[Az].Fix + (pos_intermedia_cage-pos_corrente_mm_cage);
					Pos_assi(zmove_c);
				}
			}
			break;
						
			

		case M264_Esegue_Tastatura:{
			
			SqV[vct_out].cmd = null_vect;
			
			
			//Se era già attiva un'altra tastatura, verifica la funzione attiva
			if(X_probe_flg) CheckCalDataFunction(X_probe_flg);
			
			X_probe_flg = cmd;
			
			VETTORE_PROBING_FUNCTION *vpf = (VETTORE_PROBING_FUNCTION *)&SqV[vct_out];
			if(vpf->measure_function_ptr){
				//Deve attivare una funzione di misura
				
				calDataTSTIndex = vpf->probe_id;
				
				TST[calDataTSTIndex].flag = 0;
				TST[calDataTSTIndex].pt_pos_iso = vpf->pt_pos_iso;
					
				if(vpf->pt_pos_iso.flag & X_funct) TST[calDataTSTIndex].flag |= FLG_TST_POS_ISO_X;
				if(vpf->pt_pos_iso.flag & Y_funct) TST[calDataTSTIndex].flag |= FLG_TST_POS_ISO_Y;
				if(vpf->pt_pos_iso.flag & Z_funct) TST[calDataTSTIndex].flag |= FLG_TST_POS_ISO_Z;
				
				//Azzera le struttura dati per la cattura del valore
				memset(&calDataMin,0,sizeof(calDataMin));
				memset(&calDataMax,0,sizeof(calDataMin));
				
				calDataMin.data = FLT_MAX;
				calDataMax.data = -FLT_MAX;
				
				calReadDataIndex = 0;
				calDataIndex = 0;
				calDataWritten = 0;
				calReadDataTime = time_counter;
				
				//Imposta la funzione attiva
				calDataFunctionId = vpf->measure_function_id;
				calDataFunction = vpf->measure_function_ptr;
								
			}
			break;}


		case M260:	// forcella up
			SqV[vct_out].cmd = null_vect;
			FORCELLA_UP;
			break;

		case M261:	// ricerca offset
			SqV[vct_out].cmd = null_vect;
			
			DIA_CILINDRO_UP;
			FORCELLA_UP;
			posZ = 0.0;
			if(Pos_assi(zmove_c)) break;

			posA = sf_apos;
			posB = sf_bpos;
			posC = sf_cpos;
			if(Pos_assi(amove_c | bmove_c | cmove_c)) break;

			posX = sf_xpos;
			posY = sf_ypos;
			if(Pos_assi(xmove_c | ymove_c)) break;

			DIA_CILINDRO_DW;
			FORCELLA_DW;

			posZ = sf_discesaZ;
			if(Pos_assi(zmove_c)) break;
			
			posZ = 0.0;
			sf_offset = 3.0;
			Pos_asse_Z();
			
			if(nud == 96) sf_offset = pd1;
			if(nud == 97) sf_offset = pd2;
			if(nud == 98) sf_offset = pd3;
			sf_offset = sf_offset - (dzs + sf_spessore);
			Send_All(Rid_snf);
			SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);
			AvviaElaborazioneIso(); //Da M261
			break;

		case M262:	// ricerca sensore a forcella
			SqV[vct_out].cmd = null_vect;
			posZ = SqV[vct_out].auxfloat;
			if(Pos_asse_Z()) {
				status &= clear_stato_run;
				request = rq_pause;
			}
			break;


// -----------------------------------------


		case M302_Lux_listelli:
			SqV[vct_out].cmd = null_vect;
			Subprogram_Start(M_ISO_M200,
				&M200ProgData[0],
				Seq_M200,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
			break;
			
		case M95_AutoSinc:
			//Sincronismo automatico di assi di rotazione
			SqV[vct_out].cmd = null_vect;
			if(SqV[vct_out].flag_assi & bmove_c)
				SetPosAsse(Ab,SqV[vct_out].bid);
			if(SqV[vct_out].flag_assi & cmove_c)
				SetPosAsse(Ac,SqV[vct_out].cid);
			if(SqV[vct_out].flag_assi & vmove_c)
				SetPosAsse(Av,SqV[vct_out].vid);
			if(SqV[vct_out].flag_assi & wmove_c)
				SetPosAsse(Aw,SqV[vct_out].wid);
			break;

		case sinc_A:				// sincronismo asse A
			SqV[vct_out].cmd = null_vect;
			Sinc_Pos_A(1,SqV[vct_out].auxfloat);
			break;
			
		case sinc_B:				// sincronismo asse B
			SqV[vct_out].cmd = null_vect;
			Sinc_Pos_B(1,SqV[vct_out].auxfloat);
			break;
			
		case sinc_C:				// sincronismo asse C
			SqV[vct_out].cmd = null_vect;
			Sinc_Pos_C(1,SqV[vct_out].auxfloat);
			break;
			
		case sinc_W:				// sincronismo asse W
			SqV[vct_out].cmd = null_vect;
			Sinc_Pos_W(1,SqV[vct_out].auxfloat);
			break;
			
		case sinc_V:				// sincronismo asse V
			SqV[vct_out].cmd = null_vect;
			Sinc_Pos_V(1,SqV[vct_out].auxfloat);
			break;

		case change_tool_dia:{	// cambio utensile diamantatrice
			SqV[vct_out].cmd = null_vect;
			int save_time = time_counter;
			if(Diacu_Cambio_Utensile(SqV[vct_out].auxint)) request = rq_emergenza;
		
			pieceTimers.timer_CU += (time_counter-save_time)/50;
			cycleTimers.timer_CU += (time_counter-save_time)/50;
			break;}

		case change_tool_sat:	// cambio utensile satinatrice
			SqV[vct_out].cmd = null_vect;
			posZ = 0.0;		// Z in posizione 0
			Pos_assi(zmove_c);
			break;

		case M400_Allinea_Lastra:
			SqV[vct_out].cmd = null_vect;
			for (i=0; i<3; i++) Lastra[i].flag &= ~flg_lastra_eseguito;
			Flag_Rotazione = aal = 0;
			Send_Iparm(aal, RxTx_aal);
			AvviaElaborazioneIso(); //Da M400_Allinea_Lastra
			break;

		case M401_Allinea_Lastra:
		case M402_Allinea_Lastra:
		case M403_Allinea_Lastra:
			SqV[vct_out].cmd = null_vect;
			m = cmd - M401_Allinea_Lastra;
			if(!(Lastra[m].flag & flg_lastra_eseguito)) {
				if(Allinea_Lastre(m)) {
					request = rq_emergenza;
					return;
				}

				SetPosAbs(Ax,(float)Vx[Ax].Cpos * Vx[Ax].Fix);	// posizioni assolute in mm
				SetPosAbs(Ay,(float)Vx[Ay].Cpos * Vx[Ay].Fix);
				SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);

				if(cgd == GD_DIASTD_C || cgd == GD_DIACU)
					SetPosAbs(Ac,90.);
				else if(cgd == GD_DIASTD_A)
					SetPosAbs(Aa,90.);
				else if(cgd == GD_DIASTD_B)
					SetPosAbs(Ab,90.);
			}

			AvviaElaborazioneIso(); //M401/2/3_Allinea_Lastra
			aal = m+1;
			Send_Iparm(aal, RxTx_aal);
			if((flagAllineaLastre & FLG_ALLINEA_LASTRE_DISABLE_LOAD) == 0)
				Load_Allinea_Lastre();
			break;

			
		case M500_Mappatura_Lastra:
			SqV[vct_out].cmd = null_vect;
			flag_map = 0;
			break;

			
		case M501_Mappatura_Lastra:
			SqV[vct_out].cmd = null_vect;

			// lastra già mappata?
			if(Map_Lastra.flag == (flg_mappa_abilitato|flg_mappa_eseguito)) {
				flag_map = 1;
				AvviaElaborazioneIso(); //Da M501_Mappatura_Lastra
				return;
			}

			// lastra da mappare (abilitata ma non eseguita)?
			if(Map_Lastra.flag == flg_mappa_abilitato) {

				// si, esegui mappatura
				if(Mappatura_Lastra()) {
					request = rq_emergenza;
					return;
				}

				SetPosAbs(Ax,(float)Vx[Ax].Cpos * Vx[Ax].Fix);	// aggiorna pos assolute
				SetPosAbs(Ay,(float)Vx[Ay].Cpos * Vx[Ay].Fix);
				SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);

				flag_map = 1;
				AvviaElaborazioneIso(); //Da M501_Mappatura_Lastra
			}
			else {
				Fault = msg_err_dati_lastra;
				request = rq_emergenza;
			}
			break;

		case M601_contatto:		// allineamento F35
			SqV[vct_out].cmd = null_vect;
			if(Bordo_Foro(SqV[vct_out].auxint, SqV[vct_out].s_auxint)) {
				Arresto();
				request = rq_emergenza;
			}
			break;
			
// ---------- M1000 gestione sw_register ---------------------------------------------------------
			
		case M1000_set_sw_register:
		case M1000_cond_set_sw_register:{
			
			SqV[vct_out].cmd = null_vect;
				
			VETTORE_M1000 *v = (VETTORE_M1000*)&SqV[vct_out];
			
			//I_value = mask
			//J_value = value
			//R_value = register index
			int mask = (int)v->data.I_value;
			int value = (int)v->data.J_value;
			int test_mask = (int)v->data.A_value;
			int test_value = (int)v->data.B_value;
			
			int reg = (int)v->data.R_value;
			int old_value = 0;
			
			if(reg<NUM_SW_REGISTER){
				old_value = sw_register[reg];
				
				if(cmd != M1000_cond_set_sw_register || ((sw_register[reg] & test_mask) == (test_value & test_mask)))
					sw_register[reg] = (sw_register[reg] & (~mask)) | (value & mask);
				else
					//Per evitare aggiornamento timer produzione
					mask = value = 0;
					
				//Trasmette il registro modificato
				old_sw_register[reg] = sw_register[reg];
				int i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\srg=%d,%u\r\n",reg,sw_register[reg]);
				Write_stringa(usb_buf,i);	
			}
			
			if(v->data.function & S_funct)
				//Resetto condizione di stop elaborazione ISO
				AvviaElaborazioneIso();
				
			//Aggiorna e invia contatori su attivazione area completata
			if((mask & BIT_AREA_COMPLETATA)!=0 && (value & BIT_AREA_COMPLETATA)!=0 && (old_value & BIT_AREA_COMPLETATA)==0){
				//Il comando ha settato il bit area completata
					
				if(opt & opt_abil_timer_produzione){
					if((atp & ATP_M1000_AREA_COMPLETED)!=0){
						OnPieceCompleted(); //M1000 su area completata
						dati_produzione_inviati = true;
					}

				}
			}
				
			break;}
			
		case M30_1: //M30.1 disabilita check limiti aggiuntivi
			SqV[vct_out].cmd = null_vect;
			X_enableaAdditionalLimitsCheck = false;
			break;
			
		case M31_1: //M31.1 abilita check limiti aggiuntivi
			SqV[vct_out].cmd = null_vect;
			X_enableaAdditionalLimitsCheck = true;
			break;
			
		case M1000_1_set_sw_register:{
			SqV[vct_out].cmd = null_vect;
				
			VETTORE_M1000 *v = (VETTORE_M1000*)&SqV[vct_out];
			
			//I_value = mask per TRUE
			//J_value = value per TRUE
			
			//A_value = mask per FALSE
			//B_value = value per FALSE
			
			//R_value = register index
			unsigned int true_mask = (unsigned int)v->data.I_value;
			unsigned int true_value = (unsigned int)v->data.J_value;
			
			unsigned int false_mask = (unsigned int)v->data.A_value;
			unsigned int false_value = (unsigned int)v->data.B_value;
			
			unsigned int reg = (unsigned int)v->data.R_value;
			
			if(reg<NUM_SW_REGISTER){
				
				if(X_executionStatus && (v->data.function & (I_funct|J_funct)) == (I_funct|J_funct)){
					//Definita condizione per TRUE
					sw_register[reg] = (sw_register[reg] & (~true_mask)) | (true_value & true_mask);
				}
				
				if(X_executionStatus==0 && (v->data.function & (A_funct|B_funct)) == (A_funct|B_funct)){
					//Definita condizione per FALSE
					sw_register[reg] = (sw_register[reg] & (~false_mask)) | (false_value & false_mask);
				}
								
				//Trasmette il registro modificato
				old_sw_register[reg] = sw_register[reg];
				int i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\srg=%d,%u\r\n",reg,sw_register[reg]);
				Write_stringa(usb_buf,i);	
			}
			
			if(v->data.function & S_funct)
				//Resetto condizione di stop elaborazione ISO
				AvviaElaborazioneIso();
				
			break;}
			
		case M1000_wait_goto_procedure:{
			//I_value = wait mask
			//J_value = wait value
			//R_value = register index
			//A_value = test mask
			//B_value = test  value
			//P_value = iso procedure
			//D_value = delayed branch
			
			VETTORE_M1000 *v = (VETTORE_M1000*)&SqV[vct_out];
			
			int test_mask = (int)v->data.A_value;
			int test_value = (int)v->data.B_value;
			int procedure = (int)v->data.P_value;
			int wait_mask = (int)v->data.I_value;
			int wait_value = (int)v->data.J_value;
			int reg = (int)v->data.R_value;
			int db = (int)v->data.D_value;
			int save_time = time_counter;
			bool stato_load_set = false;
			
			do{
				//Controlla allarmi
				if(Check_Allarmi(chk_emergenza |
								 chk_drive |
								 chk_user,
								 0)) {
					request = rq_emergenza;
					break;
				}
				
				//Se si verifica la condizione di GOTO effettua il salto
				if((sw_register[reg] & test_mask) == (test_value & test_mask)){
					if(db>0){
						delayed_goto_counter = db+1;
						delayed_procedure = procedure;
					}
					else{
						//Ha verificato la condizione sul sw_register, effettua il salto alla procedura indicata
						Init_Var_Eldata();
						Init_Data_Vettori();
						if(Init_Pnt_Fifo_Procedure_Iso(procedure))
							request = rq_emergenza;
					}
					break;
				}
				
				//Se c'è una richiesta pendente e la devo gestire
				if(sw_request){
					switch(sw_request){
					case srq_cmd_idle_status:
					case srq_cmd_null_status:
					case srq_cmd_jog:
					case srq_cmd_start:
					case srq_cmd_start_procedure:
					case srq_cmd_stop:
					case srq_cmd_stop_as_is:
					case srq_cmd_gohome:
					case srq_cmd_check_tool:
					case srq_cmd_preset_tool:
					case srq_cmd_load_iso:
					case srq_cmd_pause:
						//Passa la gestione al programma chiamante
						if(stato_load_set)
							status &= ~stato_load;
						return;
						
					//case srq_cmd_pause:
					case srq_cmd_continue:
						sw_result=1;
						sw_request=srq_null;
						break;
					}
				}
				
				if(request == rq_pause)
					break;
					
									
				//E' attivo il wait sul bit area caricata? Allora setto stato attesa carico!
				//Aggiorna e invia contatori su attivazione area completata
				if((wait_mask & BIT_AREA_CARICATA)!=0 && (wait_value & BIT_AREA_CARICATA)!=0){
					status |= stato_load;
					stato_load_set=true;
				}
					
			}while((sw_register[reg] & wait_mask) != (wait_value & wait_mask));
			
						
			if(stato_load_set)
				status &= ~stato_load;
			
			if(request == rq_pause)
				break;
				
			if(v->data.function & S_funct)
				//Resetto condizione di stop elaborazione ISO
				AvviaElaborazioneIso(); //Da M1000_wait_goto_procedure
			
			SqV[vct_out].cmd = null_vect;
			
			
			pieceTimers.timer_LOAD += (time_counter-save_time)/50; //M1000_wait_goto_procedure + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50; //M1000_wait_goto_procedure + stato_load
				
			//Fine attesa
			break;}
			
		case M1000_goto_procedure:{
		
			//Vc.aid = A_value = mask
			//Vc.bid = B_value = value
			//Vc.zid = R_value = register index
			//Vc.cid = P_value = iso procedure
			//Vc.vid = D_value = delayed branch
			
			
			VETTORE_M1000 *v = (VETTORE_M1000*)&SqV[vct_out];
			
			int mask = (int)v->data.A_value;
			int value = (int)v->data.B_value;
			int reg = (int)v->data.R_value;
			int procedure = (int)v->data.P_value;
			int db = (int)v->data.D_value;
			
			
			SqV[vct_out].cmd = null_vect;
			
			if(v->data.function & S_funct)
				//Resetto condizione di stop elaborazione ISO
				AvviaElaborazioneIso(); //Da M1000_goto_procedure
			
			if((sw_register[reg] & mask) != (value & mask))
				//Prosegue normalmente
				break;
			
			//Ha verificato la condizione sul sw_register, effettua il salto alla procedura indicata
			if(db>0){
				delayed_goto_counter = db+1;
				delayed_procedure = procedure;
			}
			else{
				Init_Var_Eldata();
				Init_Data_Vettori();
				if(Init_Pnt_Fifo_Procedure_Iso(procedure))
					request = rq_emergenza;	
			}
			break;}
			
		case M1000_mutex_sw_register:{
			//Accesso esclusivo ai bit di un registro, attende se necessario che i bit siano liberati
			
			VETTORE_M1000 *v = (VETTORE_M1000*)&SqV[vct_out];
			
			//I_value = mask
			//J_value = value
			//R_value = register index
			int mask = (int)v->data.I_value;
			int value = (int)v->data.J_value;
			int reg = (int)v->data.R_value;
			bool stato_load_set = false;
			
			int save_time = time_counter;
			
			if(reg<0 || reg>=NUM_SW_REGISTER){
				Fault = msg_errore_parametri;
				break;
			}

			while(value!=0 && (sw_register[reg] & mask) != 0){
				if(Check_Allarmi(chk_emergenza |
								 chk_drive |
								 chk_user,
								 0)) {
					Arresto();
					request = rq_emergenza;
					
					if(stato_load_set) status &= ~stato_load;
					return;
				}
				
				//Se c'è una richiesta pendente e la devo gestire
				if(sw_request){
					switch(sw_request){
					case srq_cmd_idle_status:
					case srq_cmd_null_status:
					case srq_cmd_jog:
					case srq_cmd_start:
					case srq_cmd_start_procedure:
					case srq_cmd_stop:
					case srq_cmd_stop_as_is:
					case srq_cmd_gohome:
					case srq_cmd_check_tool:
					case srq_cmd_preset_tool:
					case srq_cmd_load_iso:
					case srq_cmd_pause:
						//Passa la gestione al programma chiamante
						if(stato_load_set) status &= ~stato_load;
						return;
						
					//case srq_cmd_pause:
					case srq_cmd_continue:
						sw_result=1;
						sw_request=srq_null;
						break;
					}	
				}
				
				if(request == rq_pause)
					break;
					
					
				status |= stato_load;
				stato_load_set=true;
				
			}
			
			if(stato_load_set)
				status &= ~stato_load;
			
			if(request == rq_pause)
				break;
				
			//Se arriva qui allora può settare i bit
			sw_register[reg] = (sw_register[reg] & (~mask)) | (value & mask);
			//Trasmette il registro modificato
			old_sw_register[reg] = sw_register[reg];
			int i=sprintf(usb_buf,"\\srg=%d,%d\r\n",reg,sw_register[reg]);
			Write_stringa(usb_buf,i);
			
			if(v->data.function & S_funct)
				//Resetto condizione di stop elaborazione ISO
				AvviaElaborazioneIso(); //Da M1000_mutex_sw_register
			
			SqV[vct_out].cmd = null_vect;
			
						
			pieceTimers.timer_LOAD += (time_counter-save_time)/50; //M1000_mutex_sw_register + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50; //M1000_mutex_sw_register + stato_load
			
			break;}
			
			
		case M1000_wait_sw_register:{
	
			VETTORE_M1000 *v = (VETTORE_M1000*)&SqV[vct_out];
			
			//I_value = mask
			//J_value = value
			//R_value = register index
			int mask = (int)v->data.I_value;
			int value = (int)v->data.J_value;
			int reg = (int)v->data.R_value;
			int save_time = time_counter;
			
			bool stato_load_set = false;
			
			while((sw_register[reg] & mask) != (value & mask)){
				if(Check_Allarmi(chk_emergenza |
								 chk_drive |
								 chk_user,
								 0)) {
					request = rq_emergenza;
					break;
				}
				
				//Se c'è una richiesta pendente e la devo gestire
				if(sw_request){
					switch(sw_request){
					case srq_cmd_idle_status:
					case srq_cmd_null_status:
					case srq_cmd_jog:
					case srq_cmd_start:
					case srq_cmd_start_procedure:
					case srq_cmd_stop:
					case srq_cmd_stop_as_is:
					case srq_cmd_gohome:
					case srq_cmd_check_tool:
					case srq_cmd_preset_tool:
					case srq_cmd_load_iso:
					case srq_cmd_pause:
						//Passa la gestione al programma chiamante
						if(stato_load_set)
							status &= ~stato_load;
						return;
						
					//case srq_cmd_pause:
					case srq_cmd_continue:
						sw_result=1;
						sw_request=srq_null;
						break;
					}
				}
				
				if(request == rq_pause)
					break;
					
				//E' attivo il wait sul bit area caricata? Allora setto stato attesa carico!
				//Aggiorna e invia contatori su attivazione area completata
				if((mask & BIT_AREA_CARICATA)!=0 && (value & BIT_AREA_CARICATA)!=0){
					status |= stato_load;
					stato_load_set=true;
				}
			}
			
			if(stato_load_set)
				status &= ~stato_load;
			
			if(request == rq_pause)
				break;
				
			if(v->data.function & S_funct)
				//Resetto condizione di stop elaborazione ISO
				AvviaElaborazioneIso(); //Da M1000_wait_sw_register
			
			SqV[vct_out].cmd = null_vect;
				
			pieceTimers.timer_LOAD += (time_counter-save_time)/50;	//M1000_wait_sw_register + stato_load
			cycleTimers.timer_LOAD += (time_counter-save_time)/50;	//M1000_wait_sw_register + stato_load
				
			break;}
				
//-----------------------------------------------
//	funzioni M per nuova F9
//-----------------------------------------------		
		
		
		case M2500:			// muove carro dx e sx in posizione di carico
			SqV[vct_out].cmd = null_vect;
			break;
	
				
		case M2501:			// muove carro dx in posizione di lavoro
			SqV[vct_out].cmd = null_vect;
			break;

						
		case M2502:			// muove carro dx in posizione di carico
			SqV[vct_out].cmd = null_vect;
			break;
	
					
		case M2503:			// muove carro sx in posizione di lavoro
			SqV[vct_out].cmd = null_vect;
			break;
	
					
		case M2504:			// muove carro sx in posizione di carico
			SqV[vct_out].cmd = null_vect;
			break;
			
		case M3000_io_ctrl:{
			int set = (SqV[vct_out].auxint & 0x80000000)!=0;
			int bit = SqV[vct_out].auxint & 0xffff;
			int mask = 1<<bit;
			int address = (SqV[vct_out].auxint >> 16) & 0x7fff;
			SqV[vct_out].cmd = null_vect;

			switch(address){
			case 1:
				//OUT1
				if(set)
					OUT1_port |= mask;
				else 
					OUT1_port &= ~mask;
				break;
				
			case 2:
				//OUT2
				if(set)
					OUTB_port |= mask;
				else 
					OUTB_port &= ~mask;
				break;
			
			case 3:
			//PLC
				if(set)
					plc_uscite |= mask;
				else 
					plc_uscite &= ~mask;
				break;	
			}
			break;
		}
			
		case M4000:						
		case M4001:
			SqV[vct_out].cmd = null_vect;
			break;		
			
		case M180_controllo_integrita:{
			SqV[vct_out].cmd = null_vect;
			int torretta = 0;	//Torretta corrente di default
			VETTORE_M180 *v = (VETTORE_M180*)&SqV[vct_out];
			
			if(v->function_iso & T_funct)
				torretta = v->torretta;
				
			//Controllo integrità utensile
			ControlloIntegritaUtensile(torretta,0.1,false);
			break;}	
			
		default:
			//SE ARRIVA QUI ALLORA NON HA TROVATO ALCUNA GESTIONE PER IL COMANDO!!!
			//l'esecuzione resterà in loop qui accettando stop da operatore!
			Fault = msg_errore_esecuzione_iso;
			WriteHostMessage("\\war=Unmanaged command %d in ExecIso\r",cmd);
			request = rq_emergenza;
			break;
			
	}

	if(delayed_goto_counter>0){
		delayed_goto_counter--;
		if(delayed_goto_counter<=0){
			//Effettua il GOTO ritardato!
			delayed_goto_counter = 0;
			Init_Var_Eldata();
			Init_Data_Vettori();
			if(Init_Pnt_Fifo_Procedure_Iso(delayed_procedure))
				request = rq_emergenza;
		}
	}
	
	
	if(Fault) {
		Arresto();
		request = rq_emergenza;
	}
	else if(Fault_p){
		request = rq_pause;
	}
	return;
	
set_error:
	status &= clear_stato_run;
	request	= rq_pause;
}



// -----------------------------------------------------


segment("pm_sdram") void Load_Allinea_Lastre(void) {

	if(aal>=1 && aal<=3) {
		int i = aal-1;
		if(Lastra[i].flag & flg_lastra_eseguito) {
			E_xpi = L_xpi = xpi = Lastra[i].xcforo1;// posizioni iniziali
			E_ypi = L_ypi = ypi = Lastra[i].ycforo1;
			Angolo_Rotazione = Lastra[i].angolo;
			Coseno = Lastra[i].coseno;
			Seno = Lastra[i].seno;
			if(!fal) zam = Lastra[i].hvalue + cha;
			ScalaX = 1;
			ScalaY = 1;
			
			if(Lastra[i].flag & flg_lastra_scala){
				//Calcola fattore di scala Y in base al rapporto tra le distanze dei centri (terica e misurata)
				float distanza_teorica = sqrt(Lastra[i].dxc2*Lastra[i].dxc2 + Lastra[i].dyc2*Lastra[i].dyc2);
				float distanza_misurata = sqrt((Lastra[i].xcforo1-Lastra[i].xcforo2)*(Lastra[i].xcforo1-Lastra[i].xcforo2) + (Lastra[i].ycforo1-Lastra[i].ycforo2)*(Lastra[i].ycforo1-Lastra[i].ycforo2));
				ScalaY = distanza_misurata/distanza_teorica;
			}
			
			Flag_Rotazione = 1;//da Load_Allinea_Lastre (M401...)
			flagAllineaLastre |= FLG_ALLINEA_LASTRE_ENABLED; //da Load_Allinea_Lastre (M401...)
						
			if(flag_debug) WriteHostMessage("\\war=ScaleFactorY=%.3f\r",ScalaY);
		
			Send_Iparm(aal, RxTx_aal);
			Send_Fparm(zam, RxTx_zam);
		}
	}
}


segment("pm_sdram") int Mappatura(int asse, int step) {

	Vx[asse].Iflag = 0;
	Vx[asse].Scnt = step;
	Vx[asse].Iflag = c_move_in;
	
	if(!asse) IntFA= (char*)&Map_int_x;		// int function addr
	else IntFA= (char*)&Map_int_y;

	do {
		if(Check_Allarmi(chk_emergenza |
						 chk_user,
						 0)) break;
						 
	}while (Vx[asse].Iflag & c_move_in);

	StopMovimento();

	return Fault;
}


// --------------------------------------------

segment("pm_sdram") int Bordo_Foro2(bool ripete,int asse, int step,float ricerca_massima,int additional_alarms_to_check) {
		
	float	ipos, cpos, pos_prec=0;
	int nro_rip = 0,i;
	ipos = (float)Vx[asse].Cpos * Vx[asse].Fix;

	for (i=0; i<HMA; i++)
		Vx[i].Iflag = 0;

	StopMovimento();
		
ripeti:

	Vx[asse].Iflag = 0;
	Vx[asse].Scnt = step;
	Vx[asse].Iflag = c_move_in;
	
	if(asse==Ax) IntFA= (char*)&Lastra_int_x;		// int function addr
	else IntFA= (char*)&Lastra_int_y;
	
	do {
		if(Check_Allarmi(chk_emergenza |
						 chk_encoder |
						 chk_selettore |
						 chk_user|
						 additional_alarms_to_check|
						 skip_arresto,
						 0)){
			//15/07/2025 da segnalazione di rottura tastatore su allineamento F35 ipotizzo che in caso di errore e assenza del flag skip_arresto
			//Check_Allarmi passasse a chiamare Arresto() che eventualmente va ad attendere arresto sottoprogrammi non bloccanti prima di
			//procedere all'arresto movimento. Lo gestisco quindi qui anticipando l'arresto movimento!
			Vx[asse].Iflag = 0;
			StopMovimento();
			Arresto();
			if(!Fault) Fault=msg_mancato_contatto;
			break;
		}

		cpos = (float)Vx[asse].Cpos * Vx[asse].Fix;
		if(fabs(cpos-ipos) > ricerca_massima) { Fault=msg_mancato_contatto; break; }

	}while (Vx[asse].Iflag & c_move_in);

	Vx[asse].Iflag = 0;
	StopMovimento();
	
	if(ripete && !Fault) {
		// se deve essere ripetuto
		float errore = fabs((float)Vx[asse].Cpos * Vx[asse].Fix - pos_prec);
		if(errore > (tpu / 10.0)) {
			pos_prec = (float)Vx[asse].Cpos * Vx[asse].Fix;
			if(asse==Ax){
				posX = pos_prec - Sgn(step)*0.5;
				if(Pos_assi(xmove_c)) return Fault;
			}
			else{
				posY = pos_prec - Sgn(step)*0.5;
				if(Pos_assi(ymove_c)) return Fault;	
			}
			nro_rip++;
			if(nro_rip < 5) goto ripeti;
			Fault = msg_err_sensore_preset;
		}
	}

	return Fault;
}



segment("pm_sdram") int Bordo_Foro(int asse, int step) {
	return Bordo_Foro2(false, asse,step,5.0,0);
}


segment("pm_sdram") int CompletaTrasmissioneDatiCalibro(void){
	//Finchè ci sono vettori da elaborare
	while(vct_tot && SqV[vct_out].cmd == null_vect){
		
		if(Check_Allarmi(chk_emergenza |
						 chk_user,
						 0)) break;
		
		int ret = TrasmissioneDatiCalibro();
	
		if(ret == 0){
			vct_tot--;
			nbe=SqV[vct_out].nro_blocco_iso;	// aggiorna n.ro blocchi eseguiti
			vct_out++;
			if(vct_out == nro_max_vettori) vct_out = 0;
		}
	}
	
	return Fault;
	
}

segment("pm_sdram") int TrasmissioneDatiCalibro(void){

	if(SqV[vct_out].flag_assi & gage_on_c) {
		//Verifica i byte liberi per la trasmissione	
		int byte_liberi = Rd_fifo_pnt-Rd_curr_add;
		if(byte_liberi<0) byte_liberi+=L_RD;
		byte_liberi=L_RD-byte_liberi;
		if(byte_liberi<100)
			return -1;
			
		//Verifica eventuale ritardo di acquisizione
		if(cage_delay && SqV[vct_out].auxint)
			return -1;
		
		//Calcola la quota da trasmettere: zid contiene la posizione assoluta Z raggiunta dal vettore
		//aid la lettura (compressione) del calibro al termine del movimento ==> (zid-aid) è la quota assoluta riferita alla punta del calibro non compresso
		//==> cage_Z-(zid-aid)-zam è la quota di lettura rispetto al piano Z=0 corretto dalla zam
		float zvalue = cage_Z - (SqV[vct_out].zid - SqV[vct_out].aid) - zam - shift_z_lettura_calibro;
		int nroblocco = SqV[vct_out].nro_blocco_iso;
		
		if(flag_debug == 264){
			int j=0;
			if(SqV[vct_out].flag_assi & N_funct)
				j = snprintf(usb_buf,SIZEOF_USB_BUF,"\\mlc=G1 X%.3f Y%.3f (R%d N%d X%.3f Y%.3f Z%.3f)\r",
					SqV[vct_out].yid,
					zvalue,
					nroblocco,
					SqV[vct_out].nLine,
					SqV[vct_out].xid,
					SqV[vct_out].yid,
					zvalue);
			else
				j = snprintf(usb_buf,SIZEOF_USB_BUF,"\\mlc=G1 X%.3f Y%.3f (R%d X%.3f Y%.3f Z%.3f)\r",
					SqV[vct_out].yid,
					zvalue,nroblocco,
					SqV[vct_out].xid,
					SqV[vct_out].yid,
					zvalue);
			
				
			Write_stringa(usb_buf,j);
		}
		else{
			int j=0;
			
			if(SqV[vct_out].flag_assi & N_funct)
				j = snprintf(usb_buf,SIZEOF_USB_BUF, "\\mlc=r%d z%.3f n%d\r\n", nroblocco, zvalue, SqV[vct_out].nLine );
			else
				j = snprintf(usb_buf,SIZEOF_USB_BUF, "\\mlc=r%d z%.3f\r\n", nroblocco, zvalue);
				
			Write_stringa(usb_buf,j);
		}
	}
	
	return 0;
}



segment("pm_sdram") void CheckCalDataFunction(int function){
	if(!calDataFunctionId) return;
	if(!function) return;
	int i;
	
	//Se il flag di tastatura era ancora attivo, effettua le elaborazioni del caso
	switch(function){
	case M264_Esegue_Tastatura:
		if(0<=calDataTSTIndex && calDataTSTIndex<MAX_TST_PUNTI){
			ContactSensorMeasure *data = 0;
			switch(calDataFunctionId){
			case 1:	//Cattura il punto avente Z minima (massima discesa => usa calDataMax)
			case 3: //Derivative Min (massima variazione positiva della profondità)
				data = 	&calDataMax;
				break;
			case 2:	//Cattura il punto avente Z massima (minima discesa => usa calDataMin)
			case 4: //Derivative Max
				data = 	&calDataMin;
				break;
	
			case 5: //Absolute derivativa Max
				if(fabs(calDataMin.data)>fabs(calDataMax.data))
					data = 	&calDataMin;
				else
					data = 	&calDataMax;
				break;
			default:
				//Funzione non supportata	
				break;
			}
			
			if(data){
				TST[calDataTSTIndex].flag |= FLG_TST_ESEGUITA;
				TST[calDataTSTIndex].pt_prb.x = data->x - cage_X;
				TST[calDataTSTIndex].pt_prb.y = data->y - cage_Y;
				TST[calDataTSTIndex].pt_prb.z = cage_Z - data->z;
			
				TST[calDataTSTIndex].pt_rel.x = TST[calDataTSTIndex].pt_prb.x - X_xpi;
				TST[calDataTSTIndex].pt_rel.y = TST[calDataTSTIndex].pt_prb.y - X_ypi;
				TST[calDataTSTIndex].pt_rel.z = TST[calDataTSTIndex].pt_prb.z - X_zam;
			
				i = snprintf(usb_buf,SIZEOF_USB_BUF,"\\123=P%d X%.3f Y%.3f Z%.3f\r",
					calDataTSTIndex,
					TST[calDataTSTIndex].pt_rel.x,
					TST[calDataTSTIndex].pt_rel.y,
					TST[calDataTSTIndex].pt_rel.z);
				Write_stringa(usb_buf,i);
			}
		}
		break;
	default:
		//Fuzione non supportata
		break;
	}
	calDataFunctionId = 0;
	calDataFunction = 0;
}

// eof


