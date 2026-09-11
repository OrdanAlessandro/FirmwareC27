segment("dm_sdram") float   Amov;
segment("dm_sdram") float   LimVel;



// --------------------------------------------------------------

segment("pm_sdram") int Pos_assi2(int cmd,int flag_emergenza,int flag_pausa) {

	int		i=0;
	long double Len;
	float	Rmov,
			X_rel, Y_rel, Z_rel, A_rel, B_rel, C_rel, W_rel, U_rel, V_rel;

	X_rel = Y_rel = Z_rel = A_rel = B_rel = C_rel = W_rel = U_rel = V_rel = 0.0;
	LimVel = Amov = Len = 0.0;

	memset(&Vj, 0x00, sizeof(VETTORE)); // azzera vettore

	Vj.cmd = linear_jump;

// --- asse X ---------------------------

	if((cmd & xmove_c)!=0 && (Vx[Ax].Pa & pa_presenza)!=0) {						// asse X da muovere?
		if(Check_Limiti(Ax, posX)) return Fault;

		// calcola il movimento relativo
		Rmov = (posX * Vx[Ax].Fxi) - (float)(Vx[Ax].Cpos);
		if(fabs(Rmov) >= 1.0) {
			X_rel = Rmov;					// se movimento non nullo
			Vj.flag_assi |= xmove_c;		// se movimento non nullo, asse da muovere
			Vj.xid = (float) Vx[Ax].Cpos;	// pos. iniziale = pos. corrente
			Len += (X_rel * X_rel);
			i++;
		}
	}


// --- asse Y ---------------------------

	if((cmd & ymove_c)!=0 && (Vx[Ay].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Ay, posY)) return Fault;

		Rmov = (posY * Vx[Ay].Fxi) - (float)(Vx[Ay].Cpos);
		if(fabs(Rmov) >= 1.0) {
			Y_rel = Rmov;
			Vj.flag_assi |= ymove_c;
			Vj.yid = (float) Vx[Ay].Cpos;
			Len += (Y_rel * Y_rel);
			i++;
		}
	}


// --- asse Z ---------------------------

	if((cmd & zmove_c)!=0 && (Vx[Az].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Az, posZ)) return Fault;

		Rmov = (posZ * Vx[Az].Fxi) - (float)(Vx[Az].Cpos);
		if(fabs(Rmov) >= 1.0) {
			Z_rel = Rmov;
			Vj.flag_assi |= zmove_c;
			Vj.zid = (float) Vx[Az].Cpos;
			Len += (Z_rel * Z_rel);
			i++;
		}
	}


// --- asse A ---------------------------


	if((cmd & amove_c)!=0 && (Vx[Aa].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Aa, posA)) return Fault;

		AzzeraGiriAsse(Aa);

		Rmov = (posA * Vx[Aa].Fxi) - (float)(Vx[Aa].Cpos);
		if(fabs(Rmov) >= 1.0) {
			A_rel = Rmov;
			Vj.flag_assi |= amove_c;
			Vj.aid = (float) Vx[Aa].Cpos;
			Len += (A_rel * A_rel);
			i++;
		}
	}


// --- asse B ---------------------------


	if((cmd & bmove_c)!=0 && (Vx[Ab].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Ab, posB)) return Fault;

		AzzeraGiriAsse(Ab);

		Rmov = (posB * Vx[Ab].Fxi) - (float)(Vx[Ab].Cpos);
		if(fabs(Rmov) >= 1.0) {
			B_rel = Rmov;
			Vj.flag_assi |= bmove_c;
			Vj.bid = (float) Vx[Ab].Cpos;
			Len += (B_rel * B_rel);
			i++;
		}
	}


// --- asse C ---------------------------


	if((cmd & cmove_c)!=0 && (Vx[Ac].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Ac, posC)) return Fault;

		AzzeraGiriAsse(Ac);

		Rmov = (posC * Vx[Ac].Fxi) - (float)(Vx[Ac].Cpos);
		if(fabs(Rmov) >= 1.0) {
			C_rel = Rmov;
			Vj.flag_assi |= cmove_c;
			Vj.cid = (float) Vx[Ac].Cpos;
			Len += (C_rel * C_rel);
			i++;
		}
	}
	
// --- asse V ---------------------------


	if((cmd & vmove_c)!=0 && (Vx[Av].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Av, posV)) return Fault;

		AzzeraGiriAsse(Av);

		Rmov = (posV * Vx[Av].Fxi) - (float)(Vx[Av].Cpos);
		if(fabs(Rmov) >= 1.0) {
			V_rel = Rmov;
			Vj.flag_assi |= vmove_c;
			Vj.vid = (float) Vx[Av].Cpos;
			Len += (V_rel * V_rel);
			i++;
		}
	}

// --- asse W ---------------------------


	if((cmd & wmove_c)!=0 && (Vx[Aw].Pa & pa_presenza)!=0) {
		if(Check_Limiti(Aw, posW)) return Fault;

		AzzeraGiriAsse(Aw);

		Rmov = (posW * Vx[Aw].Fxi) - (float)(Vx[Aw].Cpos);
		if(fabs(Rmov) >= 1.0) {
			W_rel = Rmov;
			Vj.flag_assi |= wmove_c;
			Vj.wid = (float) Vx[Aw].Cpos;
			Len += (W_rel * W_rel);
			i++;
		}
	}


	if(!i) return Fault;

	// lunghezza del vettore in impulsi motore
	Len = sqrtd(Len);

	if(Len < 0.001) return Fault;		// movimento nullo

	Vj.len = (int) (Len + 0.5);

	inv_lunghezza = 1.0 / Len;

	// coseni direttori assi
	if(Vj.flag_assi & xmove_c) {
		Vj.cosx = X_rel * inv_lunghezza;
		Speed_Limit(Ax, Vj.cosx);
	}

	if(Vj.flag_assi & ymove_c) {
		Vj.cosy = Y_rel * inv_lunghezza;
		Speed_Limit(Ay, Vj.cosy);
	}

	if(Vj.flag_assi & zmove_c) {
		Vj.cosz = Z_rel * inv_lunghezza;
		Speed_Limit(Az, Vj.cosz);
	}

	if(Vj.flag_assi & amove_c) {
		Vj.cosa = A_rel * inv_lunghezza;
		Speed_Limit(Aa, Vj.cosa);
	}

	if(Vj.flag_assi & bmove_c) {
		Vj.cosb = B_rel * inv_lunghezza;
		Speed_Limit(Ab, Vj.cosb);
	}

	if(Vj.flag_assi & cmove_c) {
		Vj.cosc = C_rel * inv_lunghezza;
		Speed_Limit(Ac, Vj.cosc);
	}
	
	if(Vj.flag_assi & vmove_c) {
		Vj.cosv = V_rel * inv_lunghezza;
		Speed_Limit(Av, Vj.cosv);
	}
	
	if(Vj.flag_assi & wmove_c) {
		Vj.cosw = W_rel * inv_lunghezza;
		Speed_Limit(Aw, Vj.cosw);
	}
	
	//Si assume che Speed_Limit ritorni:
	//	- in Amov l'accelerazione massima in livelli/ciclo^2
	//	- in LimVel la velocità massima in livelli/ciclo
	
	Vj.Kinterp_max = Vj.Kinterp_fin = 1.0;
	
	//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
	Vj.Acc = Amov * Fix_velocita_riferimento;
	//Accelerazione utilizzata a denominatore per il calcolo dello spazio di
	//accelerazione, mm/s^2
	Vj.Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
	
	//velocita in livelli/ciclo
	Vj.Vmt = LimVel;
	
	//Conversione velocità in mm/s rispetto asse X
	Vj.Vmt = Vj.Vmt*Fix_velocita_riferimento;
	Vj.Vim = Vj.Vfm = vin;
	
	// avvia_movimento, imposta velocità rispetto X
	Ve = vxr;
	
	if(Ve > Vj.Vmt)
		Ve = Vj.Vmt;
		
	vect_addr = (unsigned char *) &Vj;
	Start_Run();

	Check_Speed();

	do {
		if(Check_Allarmi(flag_emergenza,flag_pausa))
			return Fault;

	} while (flag_run_int);			// in esecuzione?

	ctrl_sens = 0;
	return Fault;
}



segment("pm_sdram") int Pos_assi(int cmd) {
	return Pos_assi2(cmd,chk_emergenza | 
					 chk_selettore | 
					 chk_drive | 
					 chk_encoder | 
					 chk_sensore |
					 chk_user,
					 0);
}

/*PosAssi in cui si indica un movimento relativo da far compiere agli assi*/
segment("pm_sdram") int Pos_assi_relativa(int cmd,bool verifica_limiti) {

	int		i=0;
	long double Len;
	float	Rmov, X_rel, Y_rel, Z_rel, A_rel, B_rel, C_rel, W_rel, U_rel, V_rel;

	X_rel = Y_rel = Z_rel = A_rel = B_rel = C_rel = W_rel = U_rel = V_rel = 0.0;
	LimVel = Amov = Len = 0.0;

	memset(&Vj, 0x00, sizeof(VETTORE)); // azzera vettore

	Vj.cmd = linear_jump;

// --- asse X ---------------------------

	if((cmd & xmove_c)!=0 && (Vx[Ax].Pa & pa_presenza)!=0) {						// asse X da muovere?
		if(verifica_limiti && Check_Limiti(Ax,posX+Vx[Ax].Cpos*Vx[Ax].Fix)) return Fault;

		// calcola il movimento relativo
		Rmov = (posX * Vx[Ax].Fxi);
		if(fabs(Rmov) >= 1.0) {
			X_rel = Rmov;					// se movimento non nullo
			Vj.flag_assi |= xmove_c;		// se movimento non nullo, asse da muovere
			Vj.xid = (float) Vx[Ax].Cpos;	// pos. iniziale = pos. corrente
			Len += (X_rel * X_rel);
			i++;
		}
	}


// --- asse Y ---------------------------

	if((cmd & ymove_c)!=0 && (Vx[Ay].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Ay,posY+Vx[Ay].Cpos*Vx[Ay].Fix)) return Fault;

		Rmov = (posY * Vx[Ay].Fxi);
		if(fabs(Rmov) >= 1.0) {
			Y_rel = Rmov;
			Vj.flag_assi |= ymove_c;
			Vj.yid = (float) Vx[Ay].Cpos;
			Len += (Y_rel * Y_rel);
			i++;
		}
	}


// --- asse Z ---------------------------

	if((cmd & zmove_c)!=0 && (Vx[Az].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Az, posZ+Vx[Az].Cpos*Vx[Az].Fix)) return Fault;

		Rmov = (posZ * Vx[Az].Fxi);
		if(fabs(Rmov) >= 1.0) {
			Z_rel = Rmov;
			Vj.flag_assi |= zmove_c;
			Vj.zid = (float) Vx[Az].Cpos;
			Len += (Z_rel * Z_rel);
			i++;
		}
	}


// --- asse A ---------------------------


	if((cmd & amove_c)!=0 && (Vx[Aa].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Aa, posA+Vx[Aa].Cpos*Vx[Aa].Fix)) return Fault;

		Vx[Aa].Ngiri = 0;

		Rmov = (posA * Vx[Aa].Fxi);
		if(fabs(Rmov) >= 1.0) {
			A_rel = Rmov;
			Vj.flag_assi |= amove_c;
			Vj.aid = (float) Vx[Aa].Cpos;
			Len += (A_rel * A_rel);
			i++;
		}
	}


// --- asse B ---------------------------


	if((cmd & bmove_c)!=0 && (Vx[Ab].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Ab, posB+Vx[Ab].Cpos*Vx[Ab].Fix)) return Fault;

		Vx[Ab].Ngiri = 0;

		Rmov = (posB * Vx[Ab].Fxi);
		if(fabs(Rmov) >= 1.0) {
			B_rel = Rmov;
			Vj.flag_assi |= bmove_c;
			Vj.bid = (float) Vx[Ab].Cpos;
			Len += (B_rel * B_rel);
			i++;
		}
	}


// --- asse C ---------------------------


	if((cmd & cmove_c)!=0 && (Vx[Ac].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Ac, posC+Vx[Ac].Cpos*Vx[Ac].Fix)) return Fault;

		Vx[Ac].Ngiri = 0;

		Rmov = (posC * Vx[Ac].Fxi);
		if(fabs(Rmov) >= 1.0) {
			C_rel = Rmov;
			Vj.flag_assi |= cmove_c;
			Vj.cid = (float) Vx[Ac].Cpos;
			Len += (C_rel * C_rel);
			i++;
		}
	}


// --- asse V ---------------------------


	if((cmd & vmove_c)!=0 && (Vx[Av].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Av, posV+Vx[Av].Cpos*Vx[Av].Fix)) return Fault;

		Vx[Av].Ngiri = 0;

		Rmov = (posV * Vx[Av].Fxi);
		if(fabs(Rmov) >= 1.0) {
			V_rel = Rmov;
			Vj.flag_assi |= vmove_c;
			Vj.vid = (float) Vx[Av].Cpos;
			Len += (V_rel * V_rel);
			i++;
		}
	}

// --- asse W ---------------------------


	if((cmd & wmove_c)!=0 && (Vx[Aw].Pa & pa_presenza)!=0) {
		if(verifica_limiti && Check_Limiti(Aw, posW+Vx[Aw].Cpos*Vx[Aw].Fix)) return Fault;

		Vx[Aw].Ngiri = 0;

		Rmov = (posW * Vx[Aw].Fxi);
		if(fabs(Rmov) >= 1.0) {
			W_rel = Rmov;
			Vj.flag_assi |= wmove_c;
			Vj.wid = (float) Vx[Aw].Cpos;
			Len += (W_rel * W_rel);
			i++;
		}
	}


	if(!i) return Fault;

	// lunghezza del vettore in impulsi motore
	Len = sqrtd(Len);

	if(Len < 0.001) return Fault;		// movimento nullo

	Vj.len = (int) (Len + 0.5);

	inv_lunghezza = 1.0 / Len;

	// coseni direttori assi
	if(Vj.flag_assi & xmove_c) {
		Vj.cosx = X_rel * inv_lunghezza;
		Speed_Limit(Ax, Vj.cosx);
	}

	if(Vj.flag_assi & ymove_c) {
		Vj.cosy = Y_rel * inv_lunghezza;
		Speed_Limit(Ay, Vj.cosy);
	}

	if(Vj.flag_assi & zmove_c) {
		Vj.cosz = Z_rel * inv_lunghezza;
		Speed_Limit(Az, Vj.cosz);
	}

	if(Vj.flag_assi & amove_c) {
		Vj.cosa = A_rel * inv_lunghezza;
		Speed_Limit(Aa, Vj.cosa);
	}

	if(Vj.flag_assi & bmove_c) {
		Vj.cosb = B_rel * inv_lunghezza;
		Speed_Limit(Ab, Vj.cosb);
	}

	if(Vj.flag_assi & cmove_c) {
		Vj.cosc = C_rel * inv_lunghezza;
		Speed_Limit(Ac, Vj.cosc);
	}

	if(Vj.flag_assi & vmove_c) {
		Vj.cosv = V_rel * inv_lunghezza;
		Speed_Limit(Av, Vj.cosv);
	}
	
	if(Vj.flag_assi & wmove_c) {
		Vj.cosw = W_rel * inv_lunghezza;
		Speed_Limit(Aw, Vj.cosw);
	}
	
	//Si assume che Speed_Limit ritorni:
	//	- in Amov l'accelerazione massima in livelli/ciclo^2
	//	- in LimVel la velocità massima in livelli/ciclo
	
	Vj.Kinterp_max = Vj.Kinterp_fin = 1.0;
	
	//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
	Vj.Acc = Amov * Fix_velocita_riferimento;
	//Accelerazione utilizzata a denominatore per il calcolo dello spazio di
	//accelerazione, mm/s^2
	Vj.Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
	
	//velocita in livelli/ciclo
	Vj.Vmt = LimVel;
	
	//Conversione velocità in mm/s rispetto asse X
	Vj.Vmt = Vj.Vmt*Fix_velocita_riferimento;
	Vj.Vim = Vj.Vfm = vin;
	
	// avvia_movimento, imposta velocità rispetto X
	Ve = vxr;
	
	if(Ve > Vj.Vmt)
		Ve = Vj.Vmt;
		
	vect_addr = (unsigned char *) &Vj;
	Start_Run();

	Check_Speed();

	do {
		if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_drive | 
						 chk_encoder | 
						 chk_sensore |
						 chk_user,
						 0)) return Fault;

	} while (flag_run_int);			// in esecuzione?

	ctrl_sens = 0;
	return Fault;
}


// --------------------------------------------------------------


segment("pm_sdram") int Check_Limiti(int Asse, float Valore) {

	if(!Vx[Asse].lim) return Fault;

	Valore *= Vx[Asse].Cfq;
	if((Valore < Vx[Asse].Li-0.0001) || (Valore > Vx[Asse].Ls+0.0001)) {
		*(msg_testi[msg_alm_limite_pos-1])[lng] = Vx[Asse].Sa;
		Msg_to_User(msg_alm_limite_pos, 1, 0);
		Fault=msg_alm_limite_pos;
	}
	
	return Fault;
}


/*
	Forza la posizione corrente di un asse al valore passato come parametro:
	aggiusta automaticamente la posizione encoder e il contatore impulsi corrente
*/
segment("pm_sdram") void SetPosAsse(int asse,float pos){			
	//Disabilito controllo encoder!
	int save_ace = ace;
	int save_encoders_status = encoders_status;
	ace = 0;
	

	//Se asse di rotazione calcola il numero giri associato a pos 
	if(Vx[asse].Pv == 360){
		Vx[asse].Ngiri = (int)(pos /360.0);
		pos -= Vx[asse].Ngiri*360.;
	}
			
	//Setta la posizione dell'asse
	int cpos = pos * Vx[asse].Fxi;
	int delta_livelli = cpos - Vx[asse].Cpos;
	Vx[asse].Cpos = cpos;
	
	//Aggiusta la posizione encoder sommando la variazione apportata a Cpos, in questo modo non
	//modifica eventuali errori encoder correnti
	int delta_imp_enc = delta_livelli*Vx[asse].Rem;
	Vx[asse].Epos += delta_imp_enc;

	//Aggiusta contatore impulsi
	Vx[asse].X_pt = (int)(Vx[asse].Cpos * Vx[asse].inv_Nl);
	

	//Riabilita se necessario
	ace = save_ace;
	encoders_status = save_encoders_status;	
}

segment("pm_sdram") void SincAsse(int asse,float angle){
	if(!VxAbi(asse)) return;
	
	//Solo assi di rotazione!
	if(Vx[asse].Pv != 360) return;
	
	//Disabilito controllo encoder!
	int save_ace = ace;
	int save_encoders_status = encoders_status;
	ace = 0;
	
	//Aggiusto il valore di Cpos rispetto all'angolo di sincronismo
	while(Vx[asse].Cpos*Vx[asse].Fix-angle>180)
		Vx[asse].Cpos-=Vx[asse].livelli_giro;
	while(Vx[asse].Cpos*Vx[asse].Fix-angle<-180)
		Vx[asse].Cpos+=Vx[asse].livelli_giro;
		
	//Aggiusto il valore di Epos rispetto all'angolo di sincronismo
	while(Vx[asse].Epos*Vx[asse].Fie-angle>180)
		Vx[asse].Epos-=Vx[asse].impulsi_giro_encoder;
	while(Vx[asse].Epos*Vx[asse].Fie-angle<-180)
		Vx[asse].Epos+=Vx[asse].impulsi_giro_encoder;
		
	Vx[asse].X_pt = AsmRound(Vx[asse].Cpos * Vx[asse].inv_Nl);
	
	//Azzero il numero giri
	Vx[asse].Ngiri = 0;

	//Riabilita se necessario
	ace = save_ace;
	encoders_status = save_encoders_status;	
}

// -----------------------------------------------------------------
// Sincronismo posizione asse B
// se mode = 0 prepara il vettore
// se mode = 1 esegue il vettore

segment("pm_sdram") void Sinc_Pos_A(int mode,float angle) {

	if(!VxAbi(Ab)) return;
	
	if (!mode) {
		float pos = vabs.a;
		if(pos>=360. || pos<=-360.){
			//Aggiorna la posizione con una strategia differente
			while(pos>=360.)
				pos-=360.;
			while(pos<=-360.)
				pos+=360.;
			SetPosAbs(Aa,pos);
			Vc.cmd = sinc_A;
			Vc.auxfloat = pos;
			agg_nro_vettori();
		}
	}
	else
		SincAsse(Aa,angle);
}

// -----------------------------------------------------------------
// Sincronismo posizione asse B
// se mode = 0 prepara il vettore
// se mode = 1 esegue il vettore

segment("pm_sdram") void Sinc_Pos_B(int mode,float angle) {

	if(!VxAbi(Ab)) return;
	
	if (!mode) {
		float pos = vabs.b;
		if(pos>=360. || pos<=-360.){
			//Aggiorna la posizione con una strategia differente
			while(pos>=360.)
				pos-=360.;
			while(pos<=-360.)
				pos+=360.;
			SetPosAbs(Ab,pos);
			Vc.cmd = sinc_B;
			Vc.auxfloat = pos;
			agg_nro_vettori();
		}
	}
	else
		SincAsse(Ab,angle);
}


// -----------------------------------------------------------------
// Sincronismo posizione asse C
// se mode = 0 prepara il vettore
// se mode = 1 esegue il vettore

segment("pm_sdram") void Sinc_Pos_C(int mode,float angle) {
	
	if(!VxAbi(Ac)) return;

	if (!mode) {
		float pos = vabs.c;
		if(pos>=360. || pos<=-360.){
			//Aggiorna la posizione con una strategia differente
			while(pos>=360.)
				pos-=360.;
			while(pos<=-360.)
				pos+=360.;
			SetPosAbs(Ac,pos);
			Vc.cmd = sinc_C;
			Vc.auxfloat = pos;
			agg_nro_vettori();
		}
	}
	else
		SincAsse(Ac,angle);
}

// -----------------------------------------------------------------
// Sincronismo posizione asse W
// se mode = 0 prepara il vettore
// se mode = 1 esegue il vettore

segment("pm_sdram") void Sinc_Pos_W(int mode,float angle) {

	if(!VxAbi(Aw)) return;
	
	if (!mode) {
		float pos = vabs.w;
		if(pos>=360. || pos<=-360.){
			//Aggiorna la posizione con una strategia differente
			while(pos>=360.)
				pos-=360.;
			while(pos<=-360.)
				pos+=360.;
			SetPosAbs(Aw,pos);
			Vc.cmd = sinc_W;
			Vc.auxfloat = pos;
			agg_nro_vettori();
		}
	}
	else
		SincAsse(Aw,angle);
}


// -----------------------------------------------------------------
// Sincronismo posizione asse V
// se mode = 0 prepara il vettore
// se mode = 1 esegue il vettore

segment("pm_sdram") void Sinc_Pos_V(int mode,float angle) {
	
	if(!VxAbi(Av)) return;
	
	if (!mode) {
		float pos = vabs.v;
		if(pos>=360. || pos<=-360.){
			//Aggiorna la posizione con una strategia differente
			while(pos>=360.)
				pos-=360.;
			while(pos<=-360.)
				pos+=360.;
			SetPosAbs(Av,pos);
			Vc.cmd = sinc_V;
			Vc.auxfloat = pos;
			agg_nro_vettori();
		}
	}
	else
		SincAsse(Av,angle);
}


// --------------------------------------------------------------

segment("pm_sdram") int Multi_Incisione(void) {
	//Aggiorna e invia contatori: effettua l'operazione comunque anche se multi non attivo!
	
	if(opt & opt_abil_timer_produzione){
		if((atp & ATP_NO_FINE_CICLO)==0 && ((atp & ATP_ENABLE_AUTOMATION)==0 || dati_produzione_inviati == false)){
			//Se timer abilitati e non cumulativi, aggiorna e invia contatori, quindi li azzera
			OnPieceCompleted();	 //Fine file - Multi
		}
		
		OnCycleCompleted(false); //Fine file - Multi
	}
	
	if(!cma) return 0;			// non richiesta

	cmi++;						// agg. nro incisioni

	if(nmi) {					// esiste un limite?
		if(cmi >= nmi) {
			Msg_to_User(msg_fine_multi,1,0);	// multi completata
			return 0;
		}
	}

	if(flag_fifo_iso & iso_recycled) {
		Msg_to_User(msg_dati_incompleti,1,0);	// fifo iso ricircolata
		return 0;
	}

	if(!(rdp & 0x01)) return 1;	// niente pausa!

	// se pos. di pausa nulle, nessun movimento assi
	if(pxp==0.0 && pyp==0.0 && pzp==0.0) goto ll01;

	posX = pxp;						// pos. di pausa
	posY = pyp;
	posZ = pzp;
	
	if(rdp & 0x02) {				// pos. di pausa relativa?
		posX = xpi+pxp;
		posY = ypi+pyp;
		posZ = zpi-pzp;
	}

	if(Pos_assi(zmove_c)) return 0;
	if(Pos_assi(xmove_c|ymove_c)) return 0;

ll01:
	status |= stato_pausa;
	Gestione_Led(led_pausa, 1);		// accensione led pausa.

	do {
		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return 0;
	} while (request != rq_pause);

	status &= clear_stato_pausa;
	Gestione_Led(led_pausa, 0);		// spegne led pausa.
	return 1;
}


// --------------------------------------------------------------

segment("pm_sdram") int Ripetizioni_XY(void) {
	float dx,dy;

	if(!(rpa & 0x01)) return 0;// non richieste

	if(nrx) {					// ripetizioni in X?
		E_nrx++;
		if(E_nrx == nrx) E_nrx = 0;
		else goto rip20;
	}

	if(nry) {					// ripetizioni in Y?
		E_nry++;
		if(E_nry == nry) E_nry = 0;
		else goto rip20;
	}

	if(nrz) {					// ripetizioni in Z?
		E_nrz++;
		if(E_nrz == nrz) E_nrz = 0;
		else goto rip20;
	}

	return 0;

rip20:

	dx = rdx * E_nrx;
	dy = rdy * E_nry;
	
	if(Flag_Rotazione) RotateXY(&dx,&dy);

	L_xpi = xpi + dx;
	L_ypi = ypi + dy;
	
	E_xpi = L_xpi + E_xpo;
	E_ypi = L_ypi + E_ypo;
	
	if(flag_fifo_iso & iso_recycled) {
		Msg_to_User(msg_dati_incompleti,1,0);	// fifo iso ricircolata
		return 0;
	}

	if(qzs != 0.0) {		
		posZ = qzs;		// z a quota di sicurezza
		if(Pos_assi(zmove_c)) return (Fault);
	}
	
	//NB: se arriva qui allora le ripetizioni sono abilitate!
	if(opt & opt_abil_timer_produzione){
		if((atp & ATP_NO_RIPETIZIONI)==0  && ((atp & ATP_ENABLE_AUTOMATION)==0 || dati_produzione_inviati == false)){
			//Se timer abilitati e non cumulativi, aggiorna e invia contatori, quindi li azzera
			OnPieceCompleted();	//Ripetizioni
		}
		
		OnCycleCompleted(false); //Ripetizioni
	}
	
	cmi++;				// agg. nro incisioni
	return 1;
}


// ----------------------------------------------------

segment("pm_sdram") void Check_Ripetizioni_XY(void) {
	
	float	dx, dy;
	
	if((rpa & 0x01) && (npr > 1)) {
		
		if(!nrx) nrx = 1;
		
		E_nry = (npr-1) / nrx;
		E_nrx = (npr-1) - E_nry * nrx;
		
		dx = rdx * E_nrx;
		dy = rdy * E_nry;	
			
		if(Flag_Rotazione) RotateXY(&dx,&dy);

		E_xpi = L_xpi = xpi + dx;		
		E_ypi = L_ypi = ypi + dy;			
	}
}


segment("pm_sdram") void Specchiatura(void) {

	switch(Flag_Specchiatura) {

		case 0:			// nessuna specchiatura
			return;

		case 1:			// specchiatura in X
			if(function_iso & X_funct) X_value *= -1.0;
			if(G_code == 2) {
				G_code = 3;
				if(function_iso & I_funct) I_value *= -1.0;
			}
			if(G_code == 3) {
				G_code = 2;
				if(function_iso & I_funct) I_value *= -1.0;
			}
			break;

		case 2:			// specchiatura in Y
			if(function_iso & Y_funct) Y_value *= -1.0;
			if(G_code == 2) {
				G_code = 3;
				if(function_iso & J_funct) J_value *= -1.0;
			}
			if(G_code == 3) {
				G_code = 2;
				if(function_iso & J_funct) J_value *= -1.0;
			}
			break;

		case 3:			// specchiatura in XY
			if(function_iso & X_funct) X_value *= -1.0;
			if(function_iso & Y_funct) Y_value *= -1.0;
			if(function_iso & I_funct) I_value *= -1.0;
			if(function_iso & J_funct) J_value *= -1.0;
			break;
	}
}

segment("pm_sdram") void StartRunVel(float vel_start) {
	//Setta la condizione laser dentro, verificata poi dal run
	Va = vel_start;			// Parte alla velocità specificata
	Sp = 0;					// Spazio percorso
	flag_run_int = 1;		// in esecuzione
	IntFA= (char*)&Run_int;	// interrupt function address
}

segment("pm_sdram") void Start_Run(void) {
	StartRunVel(vin);
}

segment("pm_sdram") int Pos_asse_Z(void) {

	int		Vlen;
	float	pfZ, Amov, LimVel;

	pfZ = (float)Vx[Az].Cpos  * Vx[Az].Fix;	// pos. finale = pos. corrente
	Vlen  = (int) ((sf_offset-posZ) * Vx[Az].Fxi + 0.5);
	
	memset(&Vj, 0x00, sizeof(VETTORE)); // azzera vettore

	Vj.cmd = linear_jump;
	Vj.flag_assi = zmove_c;			// asse da muovere
	Vj.zid = (float) Vx[Az].Cpos;	// pos. iniziale = pos. corrente
	Vj.len  = (int) (5.0 * Vx[Az].Fxi + 0.5);
	Vj.cosz = 1.0;

	Amov = Vx[Az].mx_Acc * Vx[Az].Fxi / (50000.*50000.);
	LimVel = Vx[Az].mx_Vel * Vx[Az].Fxi / 50000;

	Vj.Kinterp_max = Vj.Kinterp_fin = 1.0;
		//Accelerazione espressa in mm/(s*ciclo) rispetto asse X
	Vj.Acc = Amov * Fix_velocita_riferimento;
	//Accelerazione utilizzata a denominatore per il calcolo dello spazio di
	//accelerazione, mm/s^2
	Vj.Acc_inv = 1/(2* Amov * Fix_accelerazione_riferimento);
	
	//velocita in mm/s
	Vj.Vmt = LimVel*Fix_velocita_riferimento;
	Vj.Vim = Vj.Vfm = vin;
	
	// avvia_movimento
	Ve = vzi;
	vect_addr = (unsigned char *) &Vj;
	Start_Run();

	// ricerca sensore
			
	do {
		
		if(Check_Allarmi(chk_emergenza|chk_drive|chk_user,0)) {
			request = rq_emergenza;
			return(Fault);
		}
			
		if(CHK_FORCELLA_SENSORE) {
			Vj.len = Vlen;
			Vj.zid = (float) Vx[Az].Cpos;
			Sp = 0;
			dzs = Vx[Az].Cpos * Vx[Az].Fix;
			break;
		}
	} while (flag_run_int);			// in esecuzione?

	Send_Fparm(dzs,	RxTx_dzs);
	
	do {
		if(Check_Allarmi(chk_emergenza|chk_drive|chk_user,0)) {
			request = rq_emergenza;
			return(Fault);
		}
	} while (flag_run_int);
	
	// delay
	if(sf_dly) Delay_Msec(sf_dly);
	
	// ritorno alla posizione di svincolo
	if(sf_svincoloZ) {
		posZ = dzs - sf_svincoloZ;
		Pos_assi(zmove_c);
		
		SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);
		AvviaElaborazioneIso(); //Da Pos_asse_Z
		return (Fault);	
	}
		
	// ritorno alla posizione iniziale
	posZ = pfZ;
	Pos_assi(zmove_c);
	return (Fault);	
}

segment("pm_sdram") void AzzeraGiriAsse(int asse){
	//Solo assi di rotazione!
	if(Vx[asse].Pv != 360) return;
	
	//Disabilito controllo encoder!
	int save_ace = ace;
	int save_encoders_status = encoders_status;
	ace = 0;
	
	//Se Numero giri è discorde a Cpos normalizza la posizione dell'asse nel range [-360;360]
	if(Vx[asse].Ngiri>0 && Vx[asse].Cpos<0){
		 Vx[asse].Cpos+=Vx[asse].livelli_giro;
		 Vx[asse].Epos+=Vx[asse].impulsi_giro_encoder;
	}
	if(Vx[asse].Ngiri<0 && Vx[asse].Cpos>0){
		Vx[asse].Cpos-=Vx[asse].livelli_giro;
		Vx[asse].Epos-=Vx[asse].impulsi_giro_encoder;
	}
	Vx[asse].X_pt = (int)(Vx[asse].Cpos * Vx[asse].inv_Nl);
	
	//Azzero il numero giri
	Vx[asse].Ngiri = 0;

	//Riabilita se necessario
	ace = save_ace;
	encoders_status = save_encoders_status;		
}



segment("pm_sdram") void RotateXY(float *xPtr,float *yPtr){
	if(!Flag_Rotazione || !xPtr || !yPtr) return;
	
	float x = *xPtr;
	float y = *yPtr;
	
	*xPtr = Coseno * ScalaX * x - Seno * ScalaY * y;
	*yPtr = Seno * ScalaX * x + Coseno * ScalaY * y;
}


segment("pm_sdram") void Rotazione_XY(int Gcode) {

	int	i;
	float Xi, Yi;
	float ptx,pty;
	
	if(!Flag_Rotazione) return;

	switch (Gcode) {
		case 0:
		case 1:

			// è un movimento in XY?
			i = function_iso & (X_funct | Y_funct);
			if(!i) return;

			// se non esiste valore X
			if(!(function_iso & X_funct)) {
				X_value = last_X_value;
				function_iso |= X_funct;
			}

			// se non esiste valore Y
			if(!(function_iso & Y_funct)) {
				Y_value = last_Y_value;
				function_iso |= Y_funct;
			}

			ptx = X_value;
			pty = Y_value;
			
			if(Flag_Rotazione==2){
				ptx -= centro_rotazione.x;
				pty -= centro_rotazione.y;
			}
			
			RotateXY(&ptx,&pty);
			
			if(Flag_Rotazione==2){	
				ptx += centro_rotazione.x;
				pty += centro_rotazione.y;
			}

			last_X_value = X_value;
			last_Y_value = Y_value;

			X_value = ptx;
			Y_value = pty;
		break;

		case 12:
		case 13:
		case 2:
		case 3:
		
			if(ScalaX!=1 || ScalaY!=1){
				Fault = msg_scalatura_non_possible;
				break;
			}
		
		
			// inizio arco ruotato
			ptx = last_X_value;
			pty = last_Y_value;
		
			if(Flag_Rotazione==2){
				ptx -= centro_rotazione.x;
				pty -= centro_rotazione.y;
			}
			
			RotateXY(&ptx,&pty);
			
			if(Flag_Rotazione==2){	
				ptx += centro_rotazione.x;
				pty += centro_rotazione.y;
			}
		
			Xi = ptx;
			Yi = pty;

			// se non esiste valore I
			if(!(function_iso & I_funct)) {
				I_value = last_I_value;
				function_iso |= I_funct;
			}

			// se non esiste valore J
			if(!(function_iso & J_funct)) {
				J_value = last_J_value;
				function_iso |= J_funct;
			}

			ptx = last_X_value + I_value;
			pty = last_Y_value + J_value;
		
			if(Flag_Rotazione==2){
				ptx -= centro_rotazione.x;
				pty -= centro_rotazione.y;
			}
			
			RotateXY(&ptx,&pty);
			
			if(Flag_Rotazione==2){	
				ptx += centro_rotazione.x;
				pty += centro_rotazione.y;
			}
			
			I_value = ptx - Xi;
			J_value = pty - Yi;

			// se non esiste valore X
			if(!(function_iso & X_funct)) {
				X_value = last_X_value;
				function_iso |= X_funct;
			}

			// se non esiste valore Y
			if(!(function_iso & Y_funct)) {
				Y_value = last_Y_value;
				function_iso |= Y_funct;
			}

			last_X_value = X_value;
			last_Y_value = Y_value;

			// fine dell'arco ruotato
			ptx = X_value;
			pty = Y_value;
			
			if(Flag_Rotazione==2){
				ptx -= centro_rotazione.x;
				pty -= centro_rotazione.y;
			}
			
			RotateXY(&ptx,&pty);
			
			if(Flag_Rotazione==2){	
				ptx += centro_rotazione.x;
				pty += centro_rotazione.y;
			}
			
			X_value = ptx;
			Y_value = pty;
		break;
	}
}

segment("pm_sdram") void ClearFifoIso(bool notify) {
	file_path[0] = 0;
	memset(procedure_iso,0,NUM_PROCEDURE_ISO*sizeof(PROCEDURA_ISO));
	isof_pnt_in	= isof_pnt_out = iso_fifo;	// pnt fifo iso
	isof_chr_in = isof_chr_out = 0;			// cnt caratteri in fifo
	isof_blk_in_test = isof_blk_in = isof_blk_out = 0;			// cnt blocchi in fifo
	flag_fifo_iso =	0;						// no dati & no	ricircolo
	nbk=0;
	Df_min = Df_min	- 4000;
	verifica_checksum = false;
	procedure_iso_ok = true;
	ProductionTimer_Clear(&pieceTimers); //ClearFifoIso
	ProductionTimer_Clear(&cycleTimers); //ClearFifoIso
	
	if(notify){
		int i=sprintf(usb_buf,"iso fifo cleared\r\n");
		Write_stringa(usb_buf,i);
		Df_min = L_CMD_B - cnt_char_cmd;
		i=sprintf(usb_buf,"\\nby=%i\r\n",Df_min);
		Write_stringa(usb_buf,i);
	}
}

segment("pm_sdram") bool NormalizzaPosizioneAsseRotazione(int asse,float angolo){
	//Solo assi di rotazione!
	if(Vx[asse].Pv != 360) return false;
	
	//Solo se asse non limitato
	if(Vx[asse].lim != 0) return false;
	
	//Disabilito controllo encoder!
	int save_ace = ace;
	int save_encoders_status = encoders_status;
	ace = 0;
	
	//Normalizza la posizione corrente al multiplo più vicino all'angolo richiesto, entro 180°
	//in questo modo il movimento finale non sarà superiore a 180°
	float pos = Vx[asse].Cpos*Vx[asse].Fix + ((float)Vx[asse].Ngiri * Vx[asse].Pv);
	float pos1 = pos;
	int i = 0;

	//Valuta la posizione con un minimo di tolleranza
	while((angolo-pos1)>180.0+0.001){i++; pos1+=360.0;}
	while((angolo-pos1)<-180.0-0.001){i--; pos1-=360.0;}

	
	if(i!=0) Vx[asse].Ngiri += i;
	
	int test = (int)(Vx[asse].Cpos * Vx[asse].inv_Nl);
	
	//Se Numero giri è discorde a Cpos normalizza la posizione dell'asse nel range [-360;360]
	if(Vx[asse].Ngiri>0 && Vx[asse].Cpos<0){
		 Vx[asse].Cpos+=Vx[asse].livelli_giro;
		 Vx[asse].Epos+=Vx[asse].impulsi_giro_encoder;
		 Vx[asse].Ngiri--;
	}
	if(Vx[asse].Ngiri<0 && Vx[asse].Cpos>0){
		Vx[asse].Cpos-=Vx[asse].livelli_giro;
		Vx[asse].Epos-=Vx[asse].impulsi_giro_encoder;
		Vx[asse].Ngiri++;
	}
	
	Vx[asse].X_pt = AsmRound(Vx[asse].Cpos * Vx[asse].inv_Nl);
	
	//Riabilita se necessario
	ace = save_ace;
	encoders_status = save_encoders_status;	
	
	return true;
}


