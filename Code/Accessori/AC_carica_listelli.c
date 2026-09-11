// ret = 0 ok


segment("pm_sdram") int Carica_Listelli(void) {

	int		i, ret=0;

	// sportello aperto
	if(IAV_port & 0x0004) return msg_porta_aperta;

	// presenza listelli
	if(!(IAV_port & 0x0001)) return msg_list_esauriti;

	OUTB_port |= 0x0001;	// blocco dentro
	OUTB_port &= 0xfff7;	// morsa aperta
	Polling();

	int time = time_counter;

	while(1) {
		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return msg_stop_operatore;

		if(IAV_port & 0x0040) {			// se morsa aperta
			if(IAV_port & 0x0020) break;	// se blocco dentro
		}

		if(abs(time_counter-time) > (5*sec)) {
			if(!(IAV_port & 0x0040)) ret = msg_alm_morsa;
			else ret = msg_alm_blocco;
			return(ret);
		}
	}

	OUTB_port |= 0x0010;		// carico fuori
	Polling();

	time = time_counter;

	while(1) {
		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return msg_stop_operatore;

		if(!(IAX_port & 0x0010)) break;

		if(abs(time_counter-time) > (5*sec)) return msg_alm_carico;
	}

	i = IAX_port & 0x0020;	// fissa lo stato del sensore listelli

	OUTB_port &= 0xffef;	// carico dentro
	Polling();

	time = time_counter;

	while(1) {
		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return msg_stop_operatore;

		if(i != (IAX_port & 0x0020)) {	// passaggio listello?
			OUTB_port &= 0xfffe;		// blocco fuori
			break;
		}

		if(abs(time_counter-time) > (5*sec)) return msg_alm_carico;
	}

	Delay(1000);

	OUTB_port |= 0x0008;		// morsa chiusa
	Delay(500);
	OUTB_port |= 0x0010;		// carico fuori
	Delay(500);

	time = time_counter;

	while(1) {
		if(Check_Allarmi(chk_emergenza | chk_user, 0)) return msg_stop_operatore;

		ret = msg_alm_carico;
		if(!(IAX_port & 0x0010)) {					// se carico fuori
			ret = msg_alm_morsa;
			if(!(IAV_port & 0x0040)) {				// se morsa chiusa
				ret = msg_alm_blocco;
				if(!(IAV_port & 0x0020)) return 0;// se blocco fuori
			}
		}

		if(abs(time_counter-time) > (5*sec)) return(ret);
	}
}

