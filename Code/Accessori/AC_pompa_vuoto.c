
segment("pm_sdram") void ToggleAperturaCanali(int circuiti){
	
	//Se richiesto per canale 1 effettua il toggle direttamente
	if(circuiti & flv_abil_ch1) fcv^=fcv_canale1_aperto; //xor

	if((flv & flv_doppio_canale) && (circuiti & flv_abil_ch2)){
		//Doppio canale e secondo canale abilitato: effettua xor o copia lo stato del primo canale	
		if(circuiti & flv_abil_ch1){
			//Copia lo stato del primo canale, prima resetta, quindi setta in base al canale 1
			fcv &= ~fcv_canale2_aperto;
			fcv |= (fcv & fcv_canale1_aperto)?fcv_canale2_aperto:0;
		}
		else{
			//Canale 1 non abilitato ==> toggle del canale 2	
			fcv^=fcv_canale2_aperto;
		}
	}
	
	//Verifica se deve attivare il ritardo al ripristino vuoto
	if((circuiti & flv_abil_ch1) && (fcv & fcv_canale1_aperto) || 
	(circuiti & flv_abil_ch2) && (fcv & fcv_canale2_aperto)) SetTimeout(time_Vacuum,3 * sec);
}

//Apre i canali selezionati impostandoli a tipo vuoto
segment("pm_sdram") void RipristinoCanaliVuoto(int circuiti){
	if(circuiti & flv_abil_ch1){
		fcv|=fcv_canale1_aperto;
		flv &= ~flv_pressione_ch1;
	}
	if((flv & flv_doppio_canale) && (circuiti & flv_abil_ch2)){
		fcv|=fcv_canale2_aperto;
		flv &= ~flv_pressione_ch2;
	}
	SetTimeout(time_Vacuum,3 * sec);
}

//Apre i canali abilitati senza cambiarne la tipologia
segment("pm_sdram") void RipristinoCanali(){
	//Apre i canali abilitati
	if(flv & flv_abil_ch1)
		fcv|=fcv_canale1_aperto;
	if((flv & flv_doppio_canale) && (flv & flv_abil_ch2))
		fcv|=fcv_canale2_aperto;

	SetTimeout(time_Vacuum,3 * sec);
}
