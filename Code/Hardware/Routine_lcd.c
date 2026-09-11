//***************************************************************************
//**	routine_lcd.c
//**
//**	contiene le funzioni per la gestione del display lcd
//**
//****************************************************************************
//
//	Init_lcd			inizializza
//	clear_lcd			pulizia del display
//	copy_string_lcd		scrive sul display una stringa di caratteri null terminata
//					alla posizione indicata da riga e colonna
//	write_string_lcd		scrive sul display una stringa di n caratteri alla posizione
//					indicata da riga e colonna
//	load_cursor_lcd		porta il cursore del display alla posizione indicata da
//						riga e colonna


#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Bolina.h"

#include "Define.h"
#include "Prototype.h"
#include "Structure.h"
#include "Extern.h"


// --------------------------------------------------------------------------------

segment("pm_sdram") void Write_Video(void) {

	if (!scrivi_lcd) {
		if (!nroriga_lcd) {
			nroriga_lcd++;
			if (Lcd_flg_row1) {
				Lcd_flg_row1=0;
				Host_flg_row1=1;
				memcpy (dati_lcd+2, Lcd_row1, 16);
				memset(cmd_lcd+2, 0x7d, 16);
				dati_lcd[0]= 0x0c;
				cmd_lcd[0]= 0xbd;
				dati_lcd[1]= 0x80;
				cmd_lcd[1]= 0xbd;
				index_lcd = 0;
				cnt_lcd = 16+2;
				scrivi_lcd = 1;
				return;
			}
		}
		nroriga_lcd=0;
		if (Lcd_flg_row2) {
			Lcd_flg_row2=0;
			Host_flg_row2=1;
			memcpy (dati_lcd+2, Lcd_row2, 16);
			memset(cmd_lcd+2, 0x7d, 16);
			dati_lcd[0]= 0x0c;
			cmd_lcd[0]= 0xbd;
			dati_lcd[1]= 0xc0;
			cmd_lcd[1]= 0xbd;
			index_lcd = 0;
			cnt_lcd = 16+2;
			scrivi_lcd = 1;
			return;
		}

		if (Lcd_flg_cursor) {
			Lcd_flg_cursor = 0;
			dati_lcd[0]=0x0f;
			cmd_lcd[0]=0xbd;
			dati_lcd[1]=Lcd_col_cursor-1 + 0x80;
			if (Lcd_row_cursor==2) dati_lcd[1]+= 0x40;
			cmd_lcd[1]=0xbd;
			index_lcd = 0;
			cnt_lcd = 2;
			scrivi_lcd = 1;
		}
	}
}


//-------------------------------------------------------------------------

segment("pm_sdram") void Init_lcd(void) {

	int		i, m;

//	0011**** 0x30	function set
//	0011**** 0x30	function set
//	0011**** 0x30	function set
//	0011NF** 0x38	function set N=1 2 linee display F=0 5x8 font
//	00001000 0x08	display off
//	00000001 0x01	display clear
//	000001IS 0x06	entry mode set I=1 increment S=0 shift
//	00001DCB 0x0f	D=1 display on C=1 cursor on B=1 blinking
//	00000010 0x02	return home

 	char dato[]={ 0x30, 0x30, 0x30, 0x38, 0x08, 0x01, 0x06, 0x0c, 0x02 };
	char cmd[]= { 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd };
	int	 dly[]= {  300,  300,  300,  300,  300,  300,  300,  300,  300 };

	m = 9;

	//Suppongo sia per attendere siano terminate eventuali comunicazioni
	timer_init = time_counter;
	while (abs(time_counter-timer_init) < 30000) {
		Comunica_FSB();
	}

	for (i=0;i<m;i++) {
		dati_lcd[0]=dato[i];
		cmd_lcd[0]=cmd[i];
		index_lcd = 0;
		cnt_lcd = 1;
		scrivi_lcd = 1;

		do {
			Comunica_FSB();
		} while (scrivi_lcd);

		timer_init = time_counter;
		while (abs(time_counter-timer_init) < dly[i]) {
			Comunica_FSB();
		}
	}

	clear_lcd();

	// questa variabile serve in Comunica_FSB() per gestire in sicurezza
	// il bit di accensione display LCD.
	init_mask = 0;

}

segment("pm_sdram") void Reset_lcd(void) {
	if (!scrivi_lcd) {
		int		i, m = 9;
	 	char dato[]={ 0x30, 0x30, 0x30, 0x38, 0x08, 0x01, 0x06, 0x0c, 0x02 };
		char cmd[]= { 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd, 0xbd };
		int	 dly[]= {  300,  300,  300,  300,  300,  300,  300,  300,  300 };

		for (i=0;i<m;i++) {
			dati_lcd[0]=dato[i];
			cmd_lcd[0]=cmd[i];
			index_lcd = 0;
			cnt_lcd = 1;
			scrivi_lcd = 1;

			do {
				Comunica_FSB();
			} while (scrivi_lcd);

			timer_init = time_counter;
			while (abs(time_counter-timer_init) < dly[i]) {
				Comunica_FSB();
			}
		}
		nroriga_lcd=0;
		Lcd_flg_row1=1;
		Lcd_flg_row2=1;
	}
}


//-------------------------------------------------------------------------

segment("pm_sdram") void write_string_lcd(int row, int column, char *buf, int nchar) {

	int	cursor, i;
	
	if(row<1) row=1;
	if(row>2) row=2;
	if(column<1) column=1;
	if(column>16) column=16;

	cursor = (row-1) * 16 + (column-1);
	if (cursor < 16) Lcd_flg_row1 = 1;

	for (i=0;i<nchar;i++) {
		if(cursor>=32) break;
		Lcd_row1[cursor] = buf[i];
		cursor++;
	}

	if (cursor > 15) Lcd_flg_row2 = 1;
}

//-------------------------------------------------------------------------

segment("pm_sdram") void copy_string_lcd(int row, int column, char *buf) {

	int	cursor, m;

	m =0;

	cursor = (row-1)*16 + (column-1);

	if (cursor < 16) Lcd_flg_row1 = Host_flg_row1 = 1;

	while (cursor<32 && buf[m]) {
		Lcd_row1[cursor] = buf[m];
		cursor++;
		m++;
	} 

	if (cursor > 15) Lcd_flg_row2 = Host_flg_row2 = 1;

}

//-------------------------------------------------------------------------

segment("pm_sdram") void clear_lcd(void) {

	memset(Lcd_row1,' ',16);
	memset(Lcd_row2,' ',16);
	Lcd_flg_row1 = Lcd_flg_row2 = 1;
	Lcd_flg_cursor = 0;
	Lcd_row_cursor = 0;
	Lcd_col_cursor = 0;
}

//-------------------------------------------------------------------------

segment("pm_sdram") void load_cursor_lcd(int row, int column) {

	int		i;

	Lcd_row_cursor = row;
	Lcd_col_cursor = column;
	Lcd_flg_cursor = 1;
	
	if (opt_term) {
		i=sprintf(usb_buf, "\\hrc=%i,%i\r\n", row, column);
		Write_stringa(usb_buf,i);
	}
}


//-------------------------------------------------------------------------

segment("pm_sdram") void Msg_to_User( int nro_msg, int tipo_vista, int dato) {

	msg_numero = nro_msg;
	msg_vista = tipo_vista;
	msg_dato = dato;
	msg_richiesta = 1;
	data_entry = 0;
}


//-------------------------------------------------------------------------

segment("pm_sdram") void Lcd_to_Host(void) {
	
	int		i;
	char	buffer[20];

	if (Host_flg_row1) {
		Host_flg_row1 = 0;
		memcpy (buffer, Lcd_row1, 16);
		buffer[16] = 0;
		i=sprintf(usb_buf, "\\hr1=%s\r\n", buffer);
		Write_stringa(usb_buf,i);
	}
	
	if (Host_flg_row2) {
		Host_flg_row2 = 0;
		memcpy (buffer, Lcd_row2, 16);
		buffer[16] = 0;
		i=sprintf(usb_buf, "\\hr2=%s\r\n", buffer);
		Write_stringa(usb_buf,i);	
	}
	
	if ((status & stato_test) && (menu_corrente == POS_view)) opt_term |= 0x80;
	else opt_term &= 0x7f;
}


segment("pm_sdram") void Step_from_Host(void) {

	if (opt_term) {
		if (flag_host) {
			flag_move = flag_host & 0xfe;
			flag_host = 0;
			tacca = 1;
		}
	}
}


