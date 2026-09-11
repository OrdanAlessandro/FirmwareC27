//---------------------------------------------------------
//
//				ALLINEAMENTO E MAPPATURA LASTRA
//
//---------------------------------------------------------

// ricerca per contatto	il centro def foro
// ritorna 0 se	la ricerca è stata completata, 1 se errore, 2 altrimenti

#define	nro_step	10

int Init_Tabella_Mappatura(int *ptr_cnt);


segment("seg_msg") char	ral_fmt[]="\\RAL=%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.5f\r\n";

/*	Routine di ricerca del centro di un foro:
	Condizioni iniziali:
		- Sonda già inserita nel foro alla quota Z corretta
	Condizioni finali:
		- Assi fermi
		- Sonda al centro misurato o errore e posizione non determinata
		
	Parametri:
		x,y posizione iniziale ricerca del centro
		avv_rapido: indicare 0 per nessun rapido, oppure in mm la distanza di avvicinamento	in rapito delle misure successive alla prima
		raggio_minimo: indicare 0 se la ricerca parte dal centro, oppure il raggio di inizio ricerca
		raggio_massimo: raggio di massima ricerca contatto
		tolleranza: precisione di ricerca centro, ripete la misura ed effettua una media fino ad ottenere una variazione inferiore alla tolleranza
		debug_index: 0 per nessuna stampa di debug
			altrimenti l'indice 1,2,... della stampa da effettuare
	Ritorna: xc,yc posizione del centro misurate
		0 se Ok
		Fault se errore
*/

segment("pm_sdram") int	RicercaForoProbe(float x,float y,float avv_rapido,float raggio_minimo,float raggio_massimo,
float *xc,float *yc,float tolleranza,int debug_index,int additional_alarms_to_check){
	
	float x1,x2; 	//bordo dx e sx in X
	float y1,y2; 	//bordo alto e basso in Y
	float xc1,yc1;	//primo centro misurato
	float xc2,yc2;	//successivi centri misurati
	float raggio = -1;
	//Accumulatori media posizione
	float accumul_x=0;
	float accumul_y=0;
	int num_misure = 0;	//Numero di misure effettuate
	float err_x,err_y,errore;
	
	float massima_ricerca1 = raggio_massimo;
	float massima_ricerca2 = raggio_massimo;
	
	if(raggio_minimo>0) massima_ricerca1-=raggio_minimo;
	
//Prima ricerca
	posX = x;
	posY = y;

	//Avvicinamento a DX
	if(raggio_minimo>0){
		posX = x+raggio_minimo;
		ctrl_sens = 1;
		if(Pos_assi(xmove_c)) goto ra_end;
	}
	//Bordo DX foro
	if(Fault = Bordo_Foro2(false, Ax, nro_step,massima_ricerca1,additional_alarms_to_check)) goto ra_end;
	x1 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	posX = x;
	if(Pos_assi(xmove_c)) goto ra_end;


	//Avvicinamento a SX
	if(raggio_minimo>0){
		posX = x-raggio_minimo;
		ctrl_sens = 1;
		if(Pos_assi(xmove_c)) goto ra_end;
	}
	//Bordo SX foro
	if(Fault = Bordo_Foro2(false, Ax, -nro_step,massima_ricerca1,additional_alarms_to_check)) goto ra_end;
	x2 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	posX = xc1 = (x1 + x2)/2;
	if(Pos_assi(xmove_c)) goto ra_end;

	//Avvicinamento in ALTO
	if(raggio_minimo>0){
		posY = y+raggio_minimo;
		ctrl_sens = 1;
		if(Pos_assi(ymove_c)) goto ra_end;
	}
	//Bordo ALTO foro
	if(Fault = Bordo_Foro2(false, Ay, nro_step,massima_ricerca1,additional_alarms_to_check)) goto ra_end;
	y1 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	posY = y;
	if(Pos_assi(ymove_c)) goto ra_end;

	//Avvicinamento in BASSO
	if(raggio_minimo>0){
		posY = y-raggio_minimo;
		ctrl_sens = 1;
		if(Pos_assi(ymove_c)) goto ra_end;
	}
	//Bordo BASSO foro
	if(Fault = Bordo_Foro2(false, Ay, -nro_step,massima_ricerca1,additional_alarms_to_check)) goto ra_end;
	y2 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	posY = yc1 = (y1 + y2)/2;

	if(debug_index){
		int i=snprintf(usb_buf,SIZEOF_USB_BUF, "\\F%d  xc1=%.3f yc1=%.3f\r\n",debug_index,xc1,yc1);
		Write_stringa(usb_buf,i);
	}

	//Se richiesto riavvicinamento rapido calcola il raggio del foro (al netto del raggio sonda) come minima
	//distanza tra il centro calcolato e i punti di contatto misurati
	if(avv_rapido>0){
		raggio = sqrt((x1-xc1)*(x1-xc1)+(y-yc1)*(y-yc1));
		raggio = fmin(raggio,sqrt((x2-xc1)*(x2-xc1)+(y-yc1)*(y-yc1)));
		raggio = fmin(raggio,sqrt((x-xc1)*(x-xc1)+(y1-yc1)*(y1-yc1)));
		raggio = fmin(raggio,sqrt((x-xc1)*(x-xc1)+(y2-yc1)*(y2-yc1)));
		raggio-=avv_rapido;
	}

	accumul_x = xc1;
	accumul_y = yc1;
	num_misure = 1;

	// Ripete la ricerca del centro
ra01:	
	//Invariante: posX e posY mantengono la posizione dell'ultimo centro misurato

	//Si posiziona nell'ultimo centro valutato
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	massima_ricerca2 = raggio_massimo;

	//Avvicinamento a DX
	if(raggio>0){
		double sav_posX = posX;
		posX +=raggio;
		ctrl_sens = 1;
		if(Pos_assi(xmove_c)) goto ra_end;
		posX = sav_posX;
		massima_ricerca2-=raggio;
	}

	//Bordo DX
	if(Fault = Bordo_Foro2(false, Ax, nro_step,massima_ricerca2,additional_alarms_to_check)) goto ra_end;
	x1 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;

	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	//Avvicinamento a SX
	if(raggio>0){
		double sav_posX = posX;
		posX -= raggio;
		ctrl_sens = 1;
		if(Pos_assi(xmove_c | ymove_c)) goto ra_end;
		posX = sav_posX;
	}

	//Bordo SX
	if(Fault = Bordo_Foro2(false, Ax, -nro_step,massima_ricerca2,additional_alarms_to_check)) goto ra_end;
	x2 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	posX = xc2 = (x1 + x2)/2;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	//Avvicinamento in ALTO
	if(raggio>0){
		double sav_posY = posY;
		posY += raggio;
		ctrl_sens = 1;
		if(Pos_assi(ymove_c)) goto ra_end;
		posY = sav_posY;
	}

	//Bordo ALTO
	if(Fault = Bordo_Foro2(false, Ay, nro_step,massima_ricerca2,additional_alarms_to_check)) goto ra_end;
	y1 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;

	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	//Avvicinamento in BASSO
	if(raggio>0){
		double sav_posY = posY;
		posY -= raggio;
		ctrl_sens = 1;
		if(Pos_assi(xmove_c | ymove_c)) goto ra_end;
		posY = sav_posY;
	}

	//Bordo BASSO
	if(Fault = Bordo_Foro2(false, Ay, -nro_step,massima_ricerca2,additional_alarms_to_check)) goto ra_end;
	y2 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	posY = yc2 = (y1 + y2)/2;

	//Valuta la variazione della media
	err_x = (accumul_x+xc2)/(num_misure+1) - accumul_x/num_misure;
	err_y = (accumul_y+yc2)/(num_misure+1) - accumul_y/num_misure;
	errore = sqrt(err_x*err_x+err_y*err_y);
	
	if(debug_index){
		int i=snprintf(usb_buf,SIZEOF_USB_BUF, "\\F%d  xc2=%.3f yc2=%.3f error=%.3f\r\n",debug_index, xc2, yc2,errore);
		Write_stringa(usb_buf,i);
	}
	
	accumul_x+=xc2;
	accumul_y+=yc2;
	num_misure++;
	
	posX = xc2 = accumul_x/num_misure;
	posY = yc2 = accumul_y/num_misure;
	
	if(errore > tolleranza){
		if(avv_rapido>0){
			raggio = sqrt((x1-xc2)*(x1-xc2)+(yc1-yc2)*(yc1-yc2));
			raggio = fmin(raggio,sqrt((x2-xc2)*(x2-xc2)+(yc1-yc2)*(yc1-yc2)));
			raggio = fmin(raggio,sqrt((xc1-xc2)*(xc1-xc2)+(y1-yc2)*(y1-yc2)));
			raggio = fmin(raggio,sqrt((xc1-xc2)*(xc1-xc2)+(y2-yc2)*(y2-yc2)));
			raggio-=avv_rapido;
		}
		
		xc1 = xc2;
		yc1 = yc2;
		
		goto ra01;	
	}	

	*xc = posX;
	*yc = posY;
	
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;
	
ra_end:
	StopMovimento();
	return Fault;
}

segment("pm_sdram") int	Allinea_Lastre(int nro_lastra) {

	int		i;
	float	zrif, savevxr;
	double	angolo;
	LASTRA	tmp_lastra;
	float x1, x2;
	float y1, y2;
	double  xc1, yc1, xc2, yc2;	
	float distanza;
	double err_x,err_y,errore;
	double accumul_x,accumul_y;
	int num_misure;
	double raggio;
	static float avvicinamento_rapido = 0.2;
	float ricerca_max = probe_massima_ricerca;
	float ricerca_max_H = 20;
		
	//Valore default per massima ricerca
	if(ricerca_max<1)
		ricerca_max = 5;
		
	//Se il parametro di ricerca massima è maggiore della ricerca H default
	//usa il parametro anche per la ricerca di H
	if(ricerca_max>ricerca_max_H)
		ricerca_max_H = ricerca_max;
	
	if(!(Lastra[nro_lastra].flag & flg_lastra_valido)) Fault = msg_err_lastra;
	if(Lastra[nro_lastra].idx_G<0) Fault = msg_err_lastra;
	
	Check_Speed();
	if(Fault) return Fault;
	
	if(Lastra[nro_lastra].idx_G>0){
		//Allineamento lastra specificato da DAL o DAX
		int m = Lastra[nro_lastra].idx_G-1;
		Lastra[nro_lastra].xc1 = G54[m].xpos;		// pos X 1 foro
		Lastra[nro_lastra].yc1 = G54[m].ypos;		// pos Y 1 foro
		Lastra[nro_lastra].zrapido = G54[m].zpos;	// pos Z rapido
		Lastra[nro_lastra].xc2 = Lastra[nro_lastra].xc1 + Lastra[nro_lastra].dxc2;	// agg pos X 2 foro
		Lastra[nro_lastra].yc2 = Lastra[nro_lastra].yc1 + Lastra[nro_lastra].dyc2;	// agg pos Y 2 foro
		Lastra[nro_lastra].xph = Lastra[nro_lastra].xc1 + Lastra[nro_lastra].dxph;	// agg pos X tastatura H
		Lastra[nro_lastra].yph = Lastra[nro_lastra].yc1 + Lastra[nro_lastra].dyph;	// agg pos Y tastatura H
	}
	else if(Lastra[nro_lastra].idx_G==0){
		//Allineamento lastra specificato da DAE	
		
	}
	else{
		Fault = msg_err_lastra;
		if(Fault) return Fault;
	}
	
	tmp_lastra = Lastra[nro_lastra];

	if(probe_flag & probe_std) {
		tmp_lastra.xc1 += probe_X;
		tmp_lastra.yc1 += probe_Y;
		tmp_lastra.xc2 += probe_X;
		tmp_lastra.yc2 += probe_Y;
		tmp_lastra.xph += probe_X;
		tmp_lastra.yph += probe_Y;
	}

	Load_ProbeTool();

	posZ = 0.0;					// Z in	posizione 0
	if(Pos_assi(zmove_c)) return Fault;

	if(acs & Carica_lastra) {
		if(cgd == GD_DIASTD_C || cgd == GD_DIACU){
			posC = 90.0;
			if(Pos_assi(cmove_c)) return Fault;
		}
		else if(cgd == GD_DIASTD_A){
			posA = 90.0;
			if(Pos_assi(amove_c)) return Fault;
		}
		else if(cgd == GD_DIASTD_B){
			posB = 90.0;
			if(Pos_assi(bmove_c)) return Fault;
		}
	}
		
	if(probe_flag & probe_pneumatico) PROBE_DW;


// --- ricerca H


	savevxr = vxr;

	posX = tmp_lastra.xph;
	posY = tmp_lastra.yph;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;
	
	//Accende lo spray aria
	Spray_off();
	SPRAY1_ARIA_ON;

	ctrl_sens = 1;
	posZ = tmp_lastra.zrapido;		// Z in	posizionamento rapido
	if(Pos_assi(zmove_c)) goto ra_end;

	if(Preset(false, 0.0, tmp_lastra.zrapido + ricerca_max_H,false)) goto ra_end;

	//Spegne gli spray
	Spray_off();
	
	zrif = dzs;
	Lastra[nro_lastra].hvalue = GetProbePreset() - zrif;

	//Solleva Z
	if(Lastra[nro_lastra].flag & flg_lastra_svincolo_z0)
		posZ = 0;
	else
		posZ = zrif - 2.0;		// Z in	posizione di sicurezza
	if(Pos_assi(zmove_c)) goto ra_end;

// --- ricerca allineamento

	posX = tmp_lastra.xc1;
	posY = tmp_lastra.yc1;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	//Si avvicina rapido al foro in Z
	if(Lastra[nro_lastra].flag & flg_lastra_svincolo_z0){
		posZ = zrif - 2.0;		// Z in	posizione di sicurezza
		if(Pos_assi(zmove_c)) goto ra_end;
	}
	
	vxr = 10.0;

	ctrl_sens = 1;
	posZ = zrif + 1.50;		// abbassa Z di	1.5 mm dentro al foro
	if(Pos_assi(zmove_c)) goto ra_end;
	
	if(RicercaForoProbe(
				tmp_lastra.xc1,
				tmp_lastra.yc1,
			   	avvicinamento_rapido,
			   	0,
			   	ricerca_max,
			   	&tmp_lastra.xcforo1,&tmp_lastra.ycforo1,
			   	probe_tolleranza_ricerca_centro,
			   	1,
			   	chk_vuoto)) goto ra_end;
	
// --- ricerca 2° punto di allineamento

	vxr = savevxr;

	//Solleva Z
	if(Lastra[nro_lastra].flag & flg_lastra_svincolo_z0)
		posZ = 0;
	else
		posZ = zrif - 20.0;		// Z in	posizione di sicurezza
	if(Pos_assi(zmove_c)) goto ra_end;

	double xc2_calc,yc2_calc;
	
	posX = xc2_calc = posX+(tmp_lastra.xc2-tmp_lastra.xc1);
	posY = yc2_calc = posY+(tmp_lastra.yc2-tmp_lastra.yc1);
	
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	posZ = zrif - 2.0;		//  Z a 2 mm
	if(Pos_assi(zmove_c)) goto ra_end;

	vxr = 10.0;
	ctrl_sens = 1;
	posZ = zrif + 1.50;		// Z in	posizionamento dentro al foro
	if(Pos_assi(zmove_c)) goto ra_end;

	
	
	if(RicercaForoProbe(
					xc2_calc,
					yc2_calc,
				   	avvicinamento_rapido,
				   	0,
				   	ricerca_max,
				  	&tmp_lastra.xcforo2,&tmp_lastra.ycforo2,
				  	probe_tolleranza_ricerca_centro,
				  	2,
				   	chk_vuoto)) goto ra_end;
				   
	Lastra[nro_lastra].xcforo1 = tmp_lastra.xcforo1;
	Lastra[nro_lastra].ycforo1 = tmp_lastra.ycforo1;
	Lastra[nro_lastra].xcforo2 = tmp_lastra.xcforo2;
	Lastra[nro_lastra].ycforo2 = tmp_lastra.ycforo2;

	if(probe_flag & probe_pneumatico) {

		Lastra[nro_lastra].xcforo1 -= probe_X;
		Lastra[nro_lastra].ycforo1 -= probe_Y;
		Lastra[nro_lastra].xcforo2 -= probe_X;
		Lastra[nro_lastra].ycforo2 -= probe_Y;
	}

	{
	//Angolo che andrà calcolato
	double v1_x = Lastra[nro_lastra].xc2-Lastra[nro_lastra].xc1;
	double v1_y = Lastra[nro_lastra].yc2-Lastra[nro_lastra].yc1;
	
	double v2_x = Lastra[nro_lastra].xcforo2-Lastra[nro_lastra].xcforo1;
	double v2_y = Lastra[nro_lastra].ycforo2-Lastra[nro_lastra].ycforo1;
	
	double a1 = atan2(v1_y,v1_x);
	double a2 = atan2(v2_y,v2_x);

	if(a1<0) a1+=2*PI;
	if(a2<0) a2+=2*PI;

	angolo = a2-a1;
	}
	
	//angolo = atan2(-(Lastra[nro_lastra].xcforo2-Lastra[nro_lastra].xcforo1),(Lastra[nro_lastra].ycforo2-Lastra[nro_lastra].ycforo1));

	Lastra[nro_lastra].angolo = angolo;
	Lastra[nro_lastra].seno	= sin(angolo);
	Lastra[nro_lastra].coseno = cos(angolo);
	Lastra[nro_lastra].flag	|=flg_lastra_eseguito;		// allineamento	eseguito

	i=sprintf(usb_buf, ral_fmt,
		nro_lastra,
		Lastra[nro_lastra].xcforo1,
		Lastra[nro_lastra].ycforo1,
		Lastra[nro_lastra].xcforo2,
		Lastra[nro_lastra].ycforo2,
		Lastra[nro_lastra].hvalue,
		Lastra[nro_lastra].angolo);
	Write_stringa(usb_buf,i);

ra_end:

	StopMovimento();

	vxr = savevxr;

	posZ = 0.0;				// Z in	posizione 0
	Pos_assi(zmove_c);

	if(probe_flag & probe_pneumatico) PROBE_UP;
	Spray_off();

	return Fault;
}



// --------------------------------------------------------------

//segment("dm_sdram") float	xdelta;
//segment("dm_sdram") float	ydelta;
//segment("dm_sdram") int		xrip;
//segment("dm_sdram") int		yrip;

segment("seg_msg") char	mappa_fmt[]="[%d]	x=%.3f y=%.3f z=%.3f";

segment("pm_sdram") int	Mappatura_Lastra(void) {

	int		i, j ,xrip ,yrip;
	float xdelta,ydelta;

	if(!Map_Lastra.flag) return(Fault = msg_dati_mappatura);

	Load_ProbeTool();
	if(probe_flag & probe_pneumatico) PROBE_DW;

	posZ = 0.0;					// Z in	posizione 0
	if(Pos_assi(zmove_c)) return Fault;

	posX = Map_Lastra.xc1;
	posY = Map_Lastra.yc1;

	if(probe_flag & probe_std) {
		posX += probe_X;
		posY += probe_Y;
	}

	if(Pos_assi(xmove_c | ymove_c)) return Fault;

	ctrl_sens = 1;
	posZ = Map_Lastra.zrapido;	// Z in	posizionamento rapido
	if(Pos_assi(zmove_c)) return Fault;

	float zrif = GetProbePreset() - zam;


// x debug ---------------------------------------------

	j=sprintf(usb_buf,"zrif=%.3f",zrif);
	usb_buf[j] = 0x0d;
	usb_buf[j+1] = 0x0a;
	Write_stringa(usb_buf,j+2);

// ----------------------------------------------------

	int cnt=0;
	if(Init_Tabella_Mappatura(&cnt)) return Fault;

// mappatura

	for (i=0; i<cnt; i++) {

		posX = MAP[i].xpos;
		posY = MAP[i].ypos;

		if(probe_flag & probe_std) {
			posX += probe_X;
			posY += probe_Y;
		}
		if(Pos_assi(xmove_c | ymove_c)) return Fault;

		if(Preset(false, -1.0, Map_Lastra.zrapido + 20.0,false)) goto err_Mappatura;

		MAP[i].zvalue =	zrif - dzs;

		j=sprintf(usb_buf, mappa_fmt, i+1, MAP[i].xpos, MAP[i].ypos, MAP[i].zvalue);

		usb_buf[j] = 0x0d;
		usb_buf[j+1] = 0x0a;
		Write_stringa(usb_buf,j+2);
	}

	Map_Lastra.flag	|=flg_lastra_eseguito;			// mappatura eseguita =	1;
	Map_Lastra.cnt = cnt;

	SetPosAbs(Ax,(float)Vx[Ax].Cpos * Vx[Ax].Fix);
	SetPosAbs(Ay,(float)Vx[Ay].Cpos * Vx[Ay].Fix);
	SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);

err_Mappatura:
	if(probe_flag & probe_pneumatico) PROBE_UP;

	posZ = 0.0;			// Z in	posizione 0
	Pos_assi(zmove_c);

	return Fault;
}

// -----------------------------------------------------------------
// se la mappatura è attiva (flag_map =	1) e il	movimento è un G1,
// aggiunge un movimento Z, se non esiste, o ne	modifica il valore Z
// secondo i dati di mappatura.
// tiene conto dell'eventuale offset del mandrino
// l'inversione	yi<>yf è dovuta	alla creazione della tabella di	mappatura
// che prevede un saliscendi per ottimizzare la	tastatura.

segment("pm_sdram") float ApplicaMappatura(float x,float y){
	if(!flag_map || Vc.cmd == linear_jump) return 0;
	return correzioneZ(x,y);
}

segment("pm_sdram") int IJ2INDEX(int i_row,int j_col,int n_rows){
	int index = 0;
	if(j_col>0) index += n_rows * j_col;
	if(j_col%2==0) index += (n_rows-1)-i_row;
	else index+=i_row;
	return index;
}

segment("pm_sdram") float correzioneZ(float x,float y) {

	int i,j,kk0,kk1,kk2,kk3;
	int i1,i2,j1,j2;
	
	int n=Map_Lastra.ndiv_y+1;
	int m=Map_Lastra.ndiv_x+1;

	float xdelta = fabs(Map_Lastra.delta_x);
	float ydelta = fabs(Map_Lastra.delta_y);

	if(x<Map_Lastra.xc1 || x>Map_Lastra.xc2 || y<Map_Lastra.yc1 || y>Map_Lastra.yc2){
		FUORI_MAPPATURA:
		
		if(!(cka & cka_mappatura)){
			if(!errore_fuori_mappatura){
				
				if(opt & opt_no_pause_alarm){
					Fault = msg_fuori_mappatura;
					request	= rq_emergenza;
				}
				else{
					Fault_p = msg_fuori_mappatura;
					request	= rq_pause;
				}				
			}
			errore_fuori_mappatura = true;
		}
		return 0;
	}
	/*

	Immagino i punti di mappatura caricati in una matrice n	x m con n=yrip+1, m=xrip+1

	Pertanto il primo punto	di mappatura sarà in posizione (n-1,0)
	della matrice

i2	  __|___________|__
	p2	|			| p3			p0=MAP[k0]=MATRICE(i1,j1)
		|			|				p1=MAP[k1]
		| .(x,y)	| risy			p2=MAP[k2]
		|			|				p3=MAP[k3]=MATRICE(i2,j2)
i1	  __|___________|__
	p0	|	risx	| p1
	
		j1			j2

*/

	// 1) individuo	gli indici i,j della matrice dei punti di mappatura
	i = n-1	- abs((int)((y-Map_Lastra.yc1)/ydelta));
	j = (int)fabs(((x-Map_Lastra.xc1)/xdelta));

	/* Gestione casi particolari: p0 sul bordo dx o	alto, non potrei
	   trovare p1, p2 o p3 */
	if(j>m-1 || j<0 || i>n-1 || i<0)
		goto FUORI_MAPPATURA;

	//Calcola gli indici matrice estremi della cella
	i1=i;
	j1=j;
	
	i2=i-1;
	j2=j+1;

	if(i2<0)
		i2=0;
	if(j2>m-1)
		j2=m-1;


	// 2) converto (i,j) in	indice del vettore MAP
	kk0 = IJ2INDEX(i1,j1,n);
	kk1 = IJ2INDEX(i1,j2,n);
	kk2 = IJ2INDEX(i2,j1,n);
	kk3 = IJ2INDEX(i2,j2,n);


	if(x-MAP[kk0].xpos<-0.001 || x-MAP[kk1].xpos>0.001 || y-MAP[kk0].ypos<-0.001 || y-MAP[kk2].ypos>0.001 ||
	   x-MAP[kk2].xpos<-0.001 || x-MAP[kk3].xpos>0.001 || y-MAP[kk1].ypos<-0.001 || y-MAP[kk3].ypos>0.001) {
	
	   	if(!(cka & cka_mappatura)) Fault = msg_err_dati_lastra;
	}
	
	// 3) Applico mappatura tramite interpolazione lineare delle quattro quote
	
	long double alfa_x = (x - MAP[kk0].xpos)/xdelta;
	long double beta_y = (y - MAP[kk0].ypos)/ydelta;

	long double zval = MAP[kk0].zvalue*(1-alfa_x)*(1-beta_y) + 
					   MAP[kk1].zvalue*(alfa_x)*(1-beta_y) + 
					   MAP[kk2].zvalue*(1-alfa_x)*(beta_y) +
					   MAP[kk3].zvalue*(alfa_x)*(beta_y);
					   
	return (float)zval;	
	
}

segment("pm_sdram") int Init_Tabella_Mappatura(int *ptr_cnt) {
	
	int		i, j ,xrip ,yrip;
	float xdelta,ydelta;
	
	float xpos = Map_Lastra.xc2 -	Map_Lastra.xc1;
	float ypos = Map_Lastra.yc2 -	Map_Lastra.yc1;

	xrip = Map_Lastra.ndiv_x = (int)(fabs(xpos)	/ Map_Lastra.risxy) +1;
	yrip = Map_Lastra.ndiv_y = (int)(fabs(ypos)	/ Map_Lastra.risxy) +1;

	xdelta = Map_Lastra.delta_x = xpos /	(float)	xrip;
	ydelta = Map_Lastra.delta_y = ypos /	(float)	yrip;

	int cnt = 0;

	xpos = Map_Lastra.xc1;
	ypos = Map_Lastra.yc1;

	for (j=0; j<(xrip+1); j++) {
		
		if(cnt>MAX_MAP_PUNTI) return(Fault = msg_punti_mappatura);
		
		MAP[cnt].flag =	0;
		MAP[cnt].xpos =	xpos;
		MAP[cnt].ypos =	ypos;
		MAP[cnt].zvalue	= 0.0;
		cnt++;

		for (i=0; i<yrip; i++) {

			ypos +=	ydelta;

			if(cnt>MAX_MAP_PUNTI) return(Fault = msg_punti_mappatura);
			
			MAP[cnt].flag =	0;
			MAP[cnt].xpos =	xpos;
			MAP[cnt].ypos =	ypos;
			MAP[cnt].zvalue	= 0.0;
			cnt++;

		}

		xpos +=	xdelta;
		ydelta = -ydelta;
	}
	
	*ptr_cnt = cnt;
	if(cnt>MAX_MAP_PUNTI) return(Fault = msg_punti_mappatura);
	
	return 0;
}



segment("pm_sdram") int Load_ProbeTool(void) {
	
	int turret = probe_tool;
	if(turret<=0) turret = 7;

	if(cgm == TGM_ATC) {
		if(ntc	!= turret) {
			//Deposita se necessario
			if(sdc){
				if(CU_deposito_utensile(ntc)) return Fault;
			}
			
			if(CU_prelievo_utensile(turret)) return Fault;
		}

		E_ntc =	E_nuc =	turret;
	}

	return 0;
}



/*	Routine di ricerca del centro di un cilindro allineato a Z:
	Condizioni iniziali: NN
	Condizioni finali:
		- Assi fermi
		- Sonda al centro misurato o errore e posizione non determinata
		
	Parametri:
		x,y posizione iniziale ricerca del centro
		z quota di sicurezza per i posizionamenti
		z_ricerca quota z di ricerca contatto
		avv_rapido: indicare 0 per nessun rapido, oppure in mm la distanza di avvicinamento
			in rapido laterale dalla seconda misurazione
		raggio_iniziale: raggio di partenza ricerca contatto	
		raggio_finale: raggio di massima ricerca contatto (raggio_finale<raggio_iniziale)
		
		debug_index: 0 per nessuna stampa di debug
			altrimenti l'indice 1,2,... della stampa da effettuare
	Ritorna: xc,yc posizione del centro misurate
		0 se Ok
		Fault se errore
*/

segment("pm_sdram") int RicercaCilindroProbe(float x,float y,float z,float z_ricerca,float avv_rapido,float raggio_iniziale,float raggio_finale,float *xc,float *yc,float tolleranza,int debug_index){
	double x1,x2; 	//bordo dx e sx in X
	double y1,y2; 	//bordo alto e basso in Y
	double xc1,yc1;	//primo centro misurato
	double xc2,yc2;	//successivi centri misurati
	double raggio = -1;
	double cx,cy;
	//Accumulatori media posizione
	double accumul_x=0;
	double accumul_y=0;
	int num_misure = 0;	//Numero di misure effettuate
	double err_x,err_y,errore;
	
	float massima_ricerca = raggio_iniziale-raggio_finale;
	
	float massima_ricerca2 = massima_ricerca;
	float raggio_iniziale2 = raggio_iniziale;

//Prima ricerca: prima X poi Y
	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	posX = x - raggio_iniziale;
	posY = y;
	ctrl_sens = 1;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo SX cilindro
	if(Fault = Bordo_Foro2(false,Ax, nro_step,massima_ricerca,0)) goto ra_end;
	x1 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	posX = Vx[Ax].Cpos * Vx[Ax].Fix - 1;
	if(Pos_assi(xmove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	posX = x + raggio_iniziale;
	posY = y;
	ctrl_sens = 1;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo DX cilindro
	if(Fault = Bordo_Foro2(false,Ax, -nro_step,massima_ricerca,0)) goto ra_end;
	x2 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	posX = Vx[Ax].Cpos * Vx[Ax].Fix + 1;
	if(Pos_assi(xmove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	posX = cx = xc1 = (x1 + x2)/2;
	posY = y - raggio_iniziale;
	ctrl_sens = 1;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo BASSO cilindro
	if(Fault = Bordo_Foro2(false,Ay, nro_step,massima_ricerca,0)) goto ra_end;
	y1 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	posY = Vx[Ay].Cpos * Vx[Ay].Fix - 1;
	if(Pos_assi(ymove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	posY = y + raggio_iniziale;
	ctrl_sens = 1;
	if(Pos_assi(ymove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;


	//Bordo ALTO cilindro
	if(Fault = Bordo_Foro2(false,Ay, -nro_step,massima_ricerca,0)) goto ra_end;
	y2 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	posY = Vx[Ay].Cpos * Vx[Ay].Fix + 1;
	if(Pos_assi(ymove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	posY = cy = yc1 = (y1 + y2)/2;

	if(debug_index){
		int i=snprintf(usb_buf,SIZEOF_USB_BUF, "\\F%d  xc1=%.3f yc1=%.3f error=%.3f\r\n",debug_index,xc1,yc1);
		Write_stringa(usb_buf,i);
	}

	//Se richiesto riavvicinamento rapido calcola il raggio del foro (al netto del raggio sonda) come minima
	//distanza tra il centro calcolato e i punti di contatto misurati
	if(avv_rapido>0){
		raggio = sqrt((x1-xc1)*(x1-xc1)+(y-yc1)*(y-yc1));
		raggio = fmax(raggio,sqrt((x2-xc1)*(x2-xc1)+(y-yc1)*(y-yc1)));
		raggio = fmax(raggio,sqrt((x-xc1)*(x-xc1)+(y1-yc1)*(y1-yc1)));
		raggio = fmax(raggio,sqrt((x-xc1)*(x-xc1)+(y2-yc1)*(y2-yc1)));
		raggio+=avv_rapido;
	}

	accumul_x = xc1;
	accumul_y = yc1;
	num_misure = 1;

	// Ripete la ricerca del centro
ra01:	

	//Svincola
	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Si posiziona nell'ultimo centro valutato
	ctrl_sens = 1;
	posX = cx;
	posY = cy;
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;

	if(raggio>0) raggio_iniziale2 = raggio;

	//Rapido a SX
	posX = cx - raggio_iniziale2;

	ctrl_sens = 1;
	if(Pos_assi(xmove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo SX
	if(Fault = Bordo_Foro2(false,Ax, nro_step,massima_ricerca2,0)) goto ra_end;
	x1 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	posX = Vx[Ax].Cpos * Vx[Ax].Fix - 1;
	if(Pos_assi(xmove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Rapido a DX
	posX = cx + raggio_iniziale2;

	ctrl_sens = 1;
	if(Pos_assi(xmove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo DX
	if(Fault = Bordo_Foro2(false,Ax, -nro_step,massima_ricerca2,0)) goto ra_end;
	x2 = (float)Vx[Ax].Cpos * Vx[Ax].Fix;
	cx = xc2 = (x1 + x2)/2;
	posX = Vx[Ax].Cpos * Vx[Ax].Fix + 1;
	if(Pos_assi(xmove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	posX = cx;

	//Rapido in BASSO
	posY = cy - raggio_iniziale2;
	
	ctrl_sens = 1;
	if(Pos_assi(xmove_c|ymove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo BASSO
	if(Fault = Bordo_Foro2(false,Ay, nro_step,massima_ricerca2,0)) goto ra_end;
	y1 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	posY = Vx[Ay].Cpos * Vx[Ay].Fix - 1;
	if(Pos_assi(ymove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;


	//Rapido in ALTO
	posY = cy + raggio_iniziale2;
	
	ctrl_sens = 1;
	if(Pos_assi(ymove_c)) goto ra_end;

	posZ = z_ricerca;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;

	//Bordo ALTO
	if(Fault = Bordo_Foro2(false,Ay, -nro_step,massima_ricerca2,0)) goto ra_end;
	y2 = (float)Vx[Ay].Cpos * Vx[Ay].Fix;
	cy = yc2 = (y1 + y2)/2;
	posY = Vx[Ay].Cpos * Vx[Ay].Fix + 1;
	if(Pos_assi(ymove_c)) goto ra_end;

	posZ = z;
	ctrl_sens = 1;
	if(Pos_assi(zmove_c)) goto ra_end;
	
	//Valuta la variazione della media
	err_x = (accumul_x+xc2)/(num_misure+1) - accumul_x/num_misure;
	err_y = (accumul_y+yc2)/(num_misure+1) - accumul_y/num_misure;
	errore = sqrt(err_x*err_x+err_y*err_y);
	
	if(debug_index){
		int i=snprintf(usb_buf,SIZEOF_USB_BUF, "\\F%d  xc2=%.3f yc2=%.3f error=%.3f\r\n",debug_index, xc2, yc2,errore);
		Write_stringa(usb_buf,i);
	}
	
	accumul_x+=xc2;
	accumul_y+=yc2;
	num_misure++;
	
	posX = xc2 = accumul_x/num_misure;
	posY = yc2 = accumul_y/num_misure;
	
	if(errore > tolleranza){
		if(avv_rapido>0){
			raggio = sqrt((x1-xc2)*(x1-xc2)+(yc1-yc2)*(yc1-yc2));
			raggio = fmax(raggio,sqrt((x2-xc2)*(x2-xc2)+(yc1-yc2)*(yc1-yc2)));
			raggio = fmax(raggio,sqrt((xc1-xc2)*(xc1-xc2)+(y1-yc2)*(y1-yc2)));
			raggio = fmax(raggio,sqrt((xc1-xc2)*(xc1-xc2)+(y2-yc2)*(y2-yc2)));
			raggio+=avv_rapido;
		}
		
		xc1 = xc2;
		yc1 = yc2;
		
		goto ra01;	
	}	

	*xc = posX;
	*yc = posY;
	
	if(Pos_assi(xmove_c | ymove_c)) goto ra_end;
	
ra_end:
	StopMovimento();
	return Fault;
}


// --- eof
