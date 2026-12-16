//---------------------------------------------------
//-													-
//-				TASTATORE							-
//-													-
//---------------------------------------------------

segment("pm_sdram") float GetProbePreset(){
	if(probe_tool<=0) return probe_Z;
	
	switch(cgm){
	case TGM_ATC:
		if(probe_tool>nmt) goto fault;
		return Mag_Utensili[probe_tool].preset;
		
	case TGM_MONO:
		return zpi;
	
	case TGM_MULTI:
		if(probe_tool>=3) goto fault;
		if(!(MMandrino[probe_tool-1].abm & fmm_abilitazione)) goto fault;
		return MMandrino[probe_tool-1].preset;

	case TGM_MULTI_PNEU:
		if(probe_tool>=NUM_MULTI_MANDRINO) goto fault;
		if(!(MMandrino[probe_tool-1].abm & fmm_abilitazione)) goto fault;
		return MMandrino[probe_tool-1].preset;
	}
	
fault:
	Fault = msg_errore_parametri;
	return 0;
}

segment("pm_sdram") float ApplicaPianoInclinato(float x,float y){
	if(flag_piano_inclinato!=1) return 0;
	float dz = (- coeff_A * x - coeff_B * y - coeff_D) / coeff_C;
	
	
	if(flag_debug==125)
		WriteHostMessage("\\war=dzp(%.3f,%.3f)=%.3f @ line %d\r",x,y,dz,nro_riga_iso);
	
	
	return dz;
}



segment("pm_sdram") float ApplicaDataProbing(void) {
	if(probe_flg != M253_Usa_Tastatura || Vc.cmd != linear_move) return 0;
	probe_pnt++;
	return MAP[probe_pnt].zvalue;
}


segment("pm_sdram") int CageUp(bool check_sensor) {
	
	bool old_status = CHK_CAGE_UP;
	
	CAGE_UP;

	if(check_sensor && !Fault){
	
		if(!DEFINED_CHK_CAGE_UP)
		{
			if(!old_status)
				Delay_Msec(500);
		}
		else
		{
			int time_start = time_counter;
	
			//Attende pneumatismo alzato
			while(!CHK_CAGE_UP){
				if(Check_Allarmi(chk_emergenza | 
							 chk_selettore | 
							 chk_pressione | 
							 chk_user,
							 0)) break;
					 
				if(time_counter-time_start>5000*msec){
					Fault = msg_allarme_pneumatica_probe;
					break;
				}
			}
		}
	}
	
	return Fault;
	
}
	


segment("pm_sdram") int CageDw(bool check_sensor) {
	
	CAGE_DW;

	if(check_sensor){
		
		int time_start = time_counter;
	
		//Attende eventuale pneumatismo alzato
		if(!Fault && DEFINED_CHK_CAGE_DW){
			while(!CHK_CAGE_DW){
				if(Check_Allarmi(chk_emergenza | 
							 chk_selettore | 
							 chk_pressione | 
							 chk_user,
							 0)) break;
						 
				if(time_counter-time_start>5000*msec){
					Fault = msg_allarme_pneumatica_probe;
					break;
				}
			}
		}
	}
	
	return Fault;
	
}



// eof

