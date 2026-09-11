//-------------------------------------------
//-											-
//-			AC_controllo_morse				-
//-											-
//-------------------------------------------
//
// in avvio tutte le morse aperte e i carri fuori 
// da comandare dopo gohome
//
// a riparo mobile chiuso, le morse non cambiano stato
//-------------------------------------------


#define plc_addr				0x01


#define out_morsa1_dx			0x0001
#define	out_morsa2_dx			0x0002
#define	out_morsa3_dx			0x0004
#define	out_morsa4_dx			0x0008	
#define	out_morsa5_dx			0x0010	
#define out_morsa1_sx			0x0020
#define	out_morsa2_sx			0x0040
#define	out_morsa3_sx			0x0080
#define	out_morsa4_sx			0x0100	
#define	out_morsa5_sx			0x0200
#define	out_muovi_carro_dx		0x0400
#define	out_muovi_carro_sx		0x0800
#define	out_luce_fineciclo_dx	0x1000	
#define	out_luce_fineciclo_sx	0x2000
#define	out_alimentazione_carri	0x4000

#define	in_pulsante_morsa1_dx	0x0001
#define	in_pulsante_morsa2_dx	0x0002
#define	in_pulsante_morsa3_dx	0x0004
#define	in_pulsante_morsa4_dx	0x0008
#define	in_pulsante_morsa5_dx	0x0010
#define	in_pulsante_morsa1_sx	0x0020
#define	in_pulsante_morsa2_sx	0x0040
#define	in_pulsante_morsa3_sx	0x0080
#define	in_pulsante_morsa4_sx	0x0100
#define	in_pulsante_morsa5_sx	0x0200
#define	in_carro_dx_front		0x0400
#define	in_carro_dx_rear		0x0800
#define	in_carro_sx_front		0x1000
#define	in_carro_sx_rear		0x2000
#define	in_riparo_mobile_dx		0x4000
#define	in_riparo_mobile_sx		0x8000

#define stato_avvio_cm			out_muovi_carro_dx | out_muovi_carro_sx | out_alimentazione_carri
#define stato_morse_chiuse_dx	0x001f
#define stato_morse_chiuse_sx	0x03e0

#define rq_carro_dx_front		201
#define rq_carro_dx_rear		202
#define rq_luce_dx_off			203
#define rq_luce_dx_on			204
#define rq_carro_sx_front		205
#define rq_carro_sx_rear		206
#define rq_luce_sx_off			207
#define rq_luce_sx_on			208


segment("dm_sdram") int	cm_stato = 0;	// stato del dispositivo
//segment("dm_sdram") int	cm_uplc;	// uscite plc
//segment("dm_sdram") int	cm_iplc;	// ingressi plc 
segment("dm_sdram") int	cm_uplc_old;
segment("dm_sdram") int	cm_iplc_old;
segment("dm_sdram") int	cm_uplc_host;
segment("dm_sdram") int	cm_iplc_host;
segment("dm_sdram") int	cm_time_plc;
segment("dm_sdram") int	cm_timer_dx;
segment("dm_sdram") int	cm_timer_sx;
segment("dm_sdram") int	cm_plc_err;


// --------------------------------------------------------------


segment("pm_sdram") void Controllo_Morse_Init(void) {
	
	if (!(acs & Controllo_morse)) return;
	
	cm_uplc = stato_avvio_cm;			// stato iniziale delle uscite
	cm_iplc = cm_plc_err = 0;
	cm_uplc_old = cm_iplc_old = 0;
	cm_uplc_host = cm_iplc_host = -1;
	cm_time_plc = time_counter;
	cm_stato = 1;
	
	cm_stato_dx = cm_stato_sx = 0;
	plc_uscite = cm_uplc;
	
	Setup_UART(66000000.0,19200.0);
}


segment("pm_sdram") void Controllo_Morse_Avvio(void) {
	
	if (acs & Controllo_morse) {
		if (cm_stato) {
			cm_stato_dx = cm_stato_sx = 'C';
			cm_fase_dx = cm_fase_sx = 0;
		}
	}
}


segment("pm_sdram") void Controllo_Morse_Annulla(void) {
	
	if (acs & Controllo_morse) {
		if (cm_stato) {
			cm_stato_dx = cm_stato_sx = 0;
			cm_fase_dx = cm_fase_sx = 0;
		}
	}
}


// --------------------------------------------------------------


segment("pm_sdram") void Controllo_Morse_WIO(int request) {
	
	switch (request) {
		
		case rq_carro_dx_rear:
			plc_uscite &= (out_muovi_carro_dx ^ 0xffff);
			break;
			
		case rq_carro_dx_front:
			plc_uscite |= out_muovi_carro_dx;
			break;
		
		case rq_luce_dx_off:
			plc_uscite &= (out_luce_fineciclo_dx ^ 0xffff);
			break;
			
		case rq_luce_dx_on:
			plc_uscite |= out_luce_fineciclo_dx;
			break;
			
		case rq_carro_sx_rear:
			plc_uscite &= (out_muovi_carro_sx ^ 0xffff);
			break;
			
		case rq_carro_sx_front:
			plc_uscite |= out_muovi_carro_sx;
			break;
		
		case rq_luce_sx_off:
			plc_uscite &= (out_luce_fineciclo_sx ^ 0xffff);
			break;
			
		case rq_luce_sx_on:
			plc_uscite |= out_luce_fineciclo_sx;
			break;
	}	
}

			
// --------------------------------------------------------------


segment("pm_sdram") int	Controllo_Morse(void) {

	int		err, save_err, i, d1, d2;
	char	buffer[16];
	
	
	if (!(acs & Controllo_morse)) return 0;
	
	if (!cm_stato) return 0;

	
	// --- gestione PLC
		
	
	Plc_Handler(true);		// gestione PLC
	

	if (cm_uplc_host != plc_uscite) {			// variazione uscite plc
		cm_uplc_host = plc_uscite;
		Send_Uplc(cm_plc_addr, plc_uscite);

	}
	
	
	if (cm_iplc_old != plc_ingressi) {				// variazione ingressi plc
	
		i = plc_ingressi & 0x3ff;	// solo pulsanti

		// se riparo mobile dx chiuso, 
		// inibisco la variazione delle morse dx
		if (!(plc_ingressi & in_riparo_mobile_dx)) i &= 0xffe0;

		// se riparo mobile sx chiuso, 
		// inibisco la variazione delle morse sx
		if (!(plc_ingressi & in_riparo_mobile_sx)) i &= 0xfc1f;
		
		plc_uscite ^= i;							// inverto le uscite
		
		cm_iplc_old = cm_iplc_host = plc_ingressi;
		Send_Iplc(cm_plc_addr, plc_ingressi);
	}
	

	// --- gestione del controllo morse

	
	if (cm_stato_dx == 'C')	{
	
		switch (cm_fase_dx) {
				
			case 0:
				Controllo_Morse_WIO(rq_carro_dx_front);	
						
				cm_timer_dx = time_counter + 10 * sec;
				cm_fase_dx++;
				break;
				
			case 1:	
				if (cm_timer_dx < time_counter) { cm_stato_dx=0; err=msg_err_carro_dx; goto error;}	// errore
				if (plc_ingressi & in_carro_dx_front) {
					plc_uscite &= (stato_morse_chiuse_dx ^ 0xffff);
					Controllo_Morse_WIO(rq_luce_dx_on);
					cm_fase_dx++;
				}
				break;
				
			case 2:
				if ((plc_uscite & stato_morse_chiuse_dx) == stato_morse_chiuse_dx) {
					if (!(plc_ingressi & in_riparo_mobile_dx)) {
						Controllo_Morse_WIO(rq_luce_dx_off);
						Controllo_Morse_WIO(rq_carro_dx_rear);	
						cm_timer_dx = time_counter + 10 * sec;
						cm_fase_dx++;
					}
				}
				break;
				
			case 3:	
				if (cm_timer_dx < time_counter) { cm_stato_dx=0; err=msg_err_carro_dx; goto error;}	// errore
				if (plc_ingressi & in_carro_dx_rear) {
					cm_stato_dx = 'P';
				//	i=sprintf(usb_buf,"pronto a dx\r\n");
				//	Write_stringa(usb_buf,i);
				}
				break;
		}
	}
	
	if (cm_stato_sx == 'C')	{
	
		switch (cm_fase_sx) {
				
			case 0:
				Controllo_Morse_WIO(rq_carro_sx_front);	
						
				cm_timer_sx = time_counter + 10 * sec;
				cm_fase_sx++;
				break;
				
			case 1:	
				if (cm_timer_sx < time_counter) { cm_stato_sx=0; err=msg_err_carro_sx; goto error;}	// errore
				if (plc_ingressi & in_carro_sx_front) {
					plc_uscite &= (stato_morse_chiuse_sx ^ 0xffff);
					Controllo_Morse_WIO(rq_luce_sx_on);
					cm_fase_sx++;
				}
				break;
				
			case 2:
				if ((plc_uscite & stato_morse_chiuse_sx) == stato_morse_chiuse_sx) {
					if (!(plc_ingressi & in_riparo_mobile_sx)) {
						Controllo_Morse_WIO(rq_luce_sx_off);
						Controllo_Morse_WIO(rq_carro_sx_rear);	
						cm_timer_sx = time_counter + 10 * sec;
						cm_fase_sx++;
					}
				}
				break;
				
			case 3:	
				if (cm_timer_sx < time_counter) { cm_stato_sx=0; err=msg_err_carro_sx; goto error;}	// errore
				if (plc_ingressi & in_carro_sx_rear) {
					cm_stato_sx = 'P';
				//	i=sprintf(usb_buf,"pronto a sx\r\n");
				//	Write_stringa(usb_buf,i);
				}
				break;
		}
	}
	
	return 0;
	
error:

	Msg_to_User(err,1,0);
	
	save_err = err;
	
	return 0;

}
	
			
