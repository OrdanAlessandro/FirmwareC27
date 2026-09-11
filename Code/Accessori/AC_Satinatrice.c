//-------------------------------------------
//-											-
//-				AC_satinatrice.c			-
//-											-
//-------------------------------------------
segment("dm_sdram")	int		ics;


segment("pm_sdram") void Sat_Motore_On(void) {
	icf = (int) (kfresa * (float)vcf / (float)vmf);
	ANALOGICA_SPINDLE(icf);
	Delay(400);

	SAT_MOTORE_ON;
	stato_Satinatrice = 1;
}


segment("pm_sdram") void Sat_Motore_Off(void) {
	if(stato_Satinatrice){
		icf = 0;
		ANALOGICA_SPINDLE(icf);
		Delay(400);
	}
	SAT_MOTORE_OFF;
	stato_Satinatrice = 0;
}



segment("pm_sdram") void Satinatrice_Arresto(void) {
	if(DEFINED_SAT_MOTORE)
		Sat_Motore_Off();
	else
		sat_ivr = 0;		// ferma asse B
		
	stato_Satinatrice = 0;
}


segment("pm_sdram") void Satinatrice_Avvio(void) {

	if(DEFINED_SAT_MOTORE)
		Sat_Motore_On();
	else{
		if(vcf>5000) vcf = 5000.0;
		sat_ivr = (int) (kfresa * (float)vcf / 5000.0);
		sat_ic = 1;
	}
	
	stato_Satinatrice = 1;
}


segment("pm_sdram") int Satinatrice_Sensore(void) {

	int time = time_counter + 5*sec;

	do {
		if(Check_Allarmi(chk_emergenza | 
						 chk_selettore | 
						 chk_pressione | 
						 chk_user,
						 0)) return Fault;

		if (CHK_SATINATRICE_UP) return 0;

	}while (time_counter < time);

	Fault = msg_alm_pneu_satinatrice;
	return (Fault);
}


segment("pm_sdram") void Satinatrice_ON_OFF(void) {
	if(stato_Satinatrice) Satinatrice_Arresto();
	else Satinatrice_Avvio();
}


segment("pm_sdram") int Satinatrice_Off(void) {
	SATINATRICE_UP;
	Satinatrice_Arresto();
	return (Satinatrice_Sensore());
}


segment("pm_sdram") int Satinatrice_On(void) {
	SATINATRICE_DW;
	Satinatrice_Avvio();
	return 0;
}


