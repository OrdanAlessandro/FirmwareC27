//-------------------------------------------------------
//	MODBUS
//-------------------------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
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

#define TIMEOUT_MODBUS (500*msec)
#define MODBUS_WRITE 1
#define MODBUS_READ 2

void Codifica_Tx(void);
unsigned int CRC16(int *puchMsg, unsigned short usDataLen);
void  Write_PlcAsync(int Device, int Opcode, int Port, int Data);

segment ("seg_dmda1") int MB_tx[20];
segment ("seg_dmda1") int MB_rx[20];


segment("pm_sdram") void Plc_Connect(void) {
	old_plc_timeout_error = plc_timeout_error = plc_ingressi = 0;
	plc_uscite = rpl;
	plc_ingressi_old = plc_ingressi_host = plc_uscite_old = plc_uscite_host = -1;
	Setup_UART(66000000.0,19200.0);
}


//Tempo avvio ultima comunicazione asicrona: 0==> nessuna attesa in corso
segment ("dm_sdram") int time_modbus = 0;
//Tipo di comunicazione asincrona
segment ("dm_sdram") int tipo_com = 0;
//Dimensione risposta attesa 
segment ("dm_sdram") int async_rx_len = 0;


segment("pm_sdram") bool Plc_CheckCRC(int len){
	int i;
	int	CRCHi, CRCLo, CRC;
	unsigned int dCRC;
	
	//Limito il trasferimento ai dati che mi aspetto di ricevere
	for (i=0; i<cnt_Rx && i<len; i++) {
	    MB_rx[i] = RX_Modbus_buffer[RX_Modbus_pnt];
	    RX_Modbus_pnt++;
		if (RX_Modbus_pnt>=MODBUS_BUFFER_SIZE) RX_Modbus_pnt=0;
	} 

	CRCHi = MB_rx[len-1];		// compone il CRC ricevuto
	CRCLo = MB_rx[len-2];
	CRCHi = CRCHi << 8;
	CRC = CRCHi + CRCLo;
    dCRC = CRC16(MB_rx, len-2);		// calcolo CRC frame ricevuto
	if(dCRC!=CRC)
		//Errore CRC
		return false;
		
	return true;
}

segment("pm_sdram") bool Plc_ElabAnswer(void){
	
	if(!Plc_CheckCRC(async_rx_len)) return false;		
	
	if(tipo_com == MODBUS_WRITE){
		//Aggiorna lo stato delle uscite corrente
		plc_uscite_old = plc_uscite;
		//Aggiorna lo stato su skipper
		if(plc_uscite_host != plc_uscite) {
			plc_uscite_host = plc_uscite;
			Send_Uplc(plc_uscite);
		}
	}
	else if(tipo_com == MODBUS_READ)
		//Elabora il dato letto
		plc_ingressi = (MB_rx[3]<<8) + MB_rx[4];
		
	return true;
}
					

segment("pm_sdram") bool Plc_WaitAnswer(void){
	if(time_modbus==0) return true;
	
	bool successo = true;
	
	//Comunicazione attiva	
	//Ricezione completata?
	while(cnt_Rx < async_rx_len){
		Polling();
		if(time_counter-time_modbus>TIMEOUT_MODBUS)
			break;
	}
	flg_Rx = 0;
	if(time_counter-time_modbus>TIMEOUT_MODBUS){
		//Timeout
		plc_timeout_error++;
		successo = false;
	}
	else{
		//Comunicazione completata
		plc_timeout_error = 0;
		
		successo = Plc_ElabAnswer();
		if(successo)
			plc_crc_error = 0;
		else
			plc_crc_error++;
	}
	
	time_modbus = 0;
	
	return successo;
}


segment("pm_sdram") void Plc_Handler(bool attesa_risposta) {

	if(!nio) return;
	
	static int numero_pacchetti_read = 0;
	static bool esecuzione = false;
	if(esecuzione) return;
	esecuzione=true;
	
	if(attesa_risposta){
		//Comunicazione SINCRONA
		int i;
		
		//Attende termine evetuale comunicazione asincrona attiva
		Plc_WaitAnswer();

		//Scrittura delle uscita alla variazione del registro
		if (plc_uscite_old != plc_uscite) {
			
			i = Write_Plc(1, 6, 16,	plc_uscite);	// write uscite plc
			if (i==1)
				plc_timeout_error++;
			else if(i==2)
				plc_crc_error++;
			else{
				plc_uscite_old = plc_uscite;
				plc_timeout_error = plc_crc_error = 0;
			}
		}
		else {
			i = Write_Plc(1, 3, 20,	1);				// read ingressi plc

			if (i==1)
				plc_timeout_error++;
			else if(i==2)
				plc_crc_error++;
			else{
				int d1 = MB_rx[3];
				int d2 = MB_rx[4];
				plc_ingressi = (d1<<8) + d2;
				plc_timeout_error = plc_crc_error = 0;
			}				
		}
	
		if (plc_uscite_host != plc_uscite) {
			plc_uscite_host = plc_uscite;
			Send_Uplc(plc_uscite);
		}
	}
	else{
		//Comunicazione asincrona	
		if(time_modbus!=0){
			//Comunicazione attiva	
			if(cnt_Rx >= async_rx_len){
				//Comunicazione completata
				plc_timeout_error = 0;
				if(Plc_ElabAnswer())
					plc_crc_error = 0;
				else
					plc_crc_error++;
				time_modbus = 0;
			}
			else if(time_counter-time_modbus>TIMEOUT_MODBUS){
				//Timeout
				plc_timeout_error++;
				time_modbus = 0;
				//Forza la riscrittura delle uscite
				plc_uscite_old = -1;
			}
		}
		else{
			//Comunicazione libera!	
			flg_Rx = 0;
			
			if (plc_uscite_old != plc_uscite || numero_pacchetti_read>10){
				//Scrittura delle uscita alla variazione del registro oppure ogni 10 pacchetti
				numero_pacchetti_read = 0;
				Write_PlcAsync(PLC_MODBUS_ADDRESS, 6, 16,plc_uscite);
				tipo_com = MODBUS_WRITE;
			}
			else{
				Write_PlcAsync(PLC_MODBUS_ADDRESS, 3, 20,1);
				//Altrimenti lettura degli ingressi
				tipo_com = MODBUS_READ;
				numero_pacchetti_read++;
			}		
		}	
	}
	
	if(plc_ingressi_host != plc_ingressi){		// variazione I/O plc
		plc_ingressi_host = plc_ingressi;
		Send_Iplc(plc_ingressi);
	}
	
	if(plc_timeout_error>10 || plc_crc_error>10){
		//Non c'è al momento una gestione globale della comunicazione modbus... andrebbe capito il funzionamento oppure importato da FDC...
		//Alarms |= Alm_comunicazione_plc
		Fault = msg_problemi_plc;
		status &= clear_stato_run;
		request = rq_pause;
		plc_crc_error=plc_timeout_error = 0;
	}
	else if(plc_timeout_error>0 && old_plc_timeout_error!=plc_timeout_error){
		if(flag_debug==1){
			int i = sprintf(usb_buf,"PLC Timeout error\r\n");
			Write_stringa(usb_buf,i);
		}
		Setup_UART(66000000.0,19200.0);
		old_plc_timeout_error = plc_timeout_error;
	}
	if(plc_crc_error>0 && plc_crc_error!=old_plc_crc_error && flag_debug==2){
		int i = sprintf(usb_buf,"PLC CRC error\r\n");
		Write_stringa(usb_buf,i);
		old_plc_crc_error=plc_crc_error	;
	}
	
	esecuzione=false;
}



segment("pm_sdram") void  Write_PlcAsync(int Device, int Opcode, int Port, int Data) {
			
	MB_tx[0] = Device & 0xff;	// device
	MB_tx[1] = Opcode & 0xff;	// opcode	
	MB_tx[2] = 0x00;			// port addr H
	MB_tx[3] = Port & 0xff;		// port addr L
	MB_tx[4] = (Data>>8) & 0xff;// port addr H
	MB_tx[5] = Data & 0xff;		// port addr L
	
	Codifica_Tx();
	
	memmove(TX_Modbus_buffer,MB_tx,8);
	
	//Inizializza buffer di ricezione
	RX_curr_add = RX_base_add = RX_Modbus_buffer;
	cnt_Rx = 0;
	flg_Rx = 0;
	RX_Modbus_pnt = 0;
	RX_Modbus_len = MODBUS_BUFFER_SIZE;
	
	cnt_Tx = 8;		// innesca la trasmissione asincrona
	time_modbus = time_counter;
	
	switch (Opcode) {
	case 3:
		async_rx_len = 7;
		break;
	
	case 6:
		async_rx_len = 8;
		break;
	}
	return;
}
	
segment("pm_sdram") int  Write_Plc(int Device, int Opcode, int Port, int Data) {
	int	rx_time, rx_len, i;
	int	CRCHi, CRCLo, CRC;
	unsigned int dCRC;
			
	MB_tx[0] = Device & 0xff;	// device
	MB_tx[1] = Opcode & 0xff;	// opcode	
	MB_tx[2] = 0x00;			// port addr H
	MB_tx[3] = Port & 0xff;		// port addr L
	MB_tx[4] = (Data>>8) & 0xff;// port addr H
	MB_tx[5] = Data & 0xff;		// port addr L
	
	Codifica_Tx();
	
	memmove(TX_Modbus_buffer,MB_tx,8);
	
	//Inizializza buffer di ricezione
	RX_curr_add = RX_base_add = RX_Modbus_buffer;
	cnt_Rx = 0;
	flg_Rx = 0;
	RX_Modbus_pnt = 0;
	RX_Modbus_len = MODBUS_BUFFER_SIZE;
	
	cnt_Tx = 8;		// innesca la trasmissione	
	rx_time = time_counter;
	
	switch (Opcode) {
		case 3:
			rx_len = 7;
			break;
		
		case 6:
			rx_len = 8;
			break;
	}
	
	do {
		Polling();						// attesa di 1 sec
		if (cnt_Rx == rx_len) break;
	} while (abs(time_counter-rx_time) < 1*sec);
	
	flg_Rx = 0;
	
	if(!cnt_Rx){
		static int stop=0;
		stop++;
		return 1;		// nessuna ricezione
	}
	
	if(!Plc_CheckCRC(rx_len)) 
		//Errore CRC
		return 2;
		
	return 0;
}


// ----------------------------------------------

segment ("pm_sdram") void Codifica_Tx(void) {

	int  i, k, m, par;
	unsigned int dCRC;

    dCRC = CRC16(MB_tx, 6);			// calcolo CRC frame.
	MB_tx[6] = dCRC & 0xFF;			// Lo CRC
	MB_tx[7] = (dCRC >> 8) & 0xFF;	// Hi CRC
	
	// codifica frame RS-232
	for (i=0; i<8; i++) {
	    k = MB_tx[i];
	    
	    par=0;
		for(m=0;m<8;m++) {
		   if(k & 1) par++;			// calcolo parità di tipo pari.
		   k=k>>1;		
		}
		
	    par = par%2;	 			// bit parità
	    par = par + 14;				// parità con bit di stop + due bit per parola da 13 bit
	    par = par << 9;				// shift a sinistra di 9 bit
	    MB_tx[i] = MB_tx[i] << 1; 	// shift a sinistra di un bit con aggiunta dello start bit
	    MB_tx[i] |= par;
	}
}

// ------------------------------------------------------------------------------
// ------- routine calcolo CRC16 per frame protocollo Modbus
// ------------------------------------------------------------------------------

segment("pm_sdram") unsigned int CRC16(int *puchMsg, unsigned short usDataLen) {

	unsigned char uchCRCHi = 0xFF;
	unsigned char uchCRCLo = 0xFF;
	int	uIndex;

	while (usDataLen--) {
		uIndex = uchCRCLo ^ *puchMsg++;
		uchCRCLo = uchCRCHi ^ auchCRCHi[uIndex];
		uchCRCHi = auchCRCLo[uIndex];
	}
	return ((uchCRCHi << 8) | uchCRCLo);
}

// -----------------------------------------------------------------------------
// MODBUS: variabili per il calcolo e decodifica cheksum

segment("dm_sdram") char	auchCRCHi[] = {0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
										   0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 
										   0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 
										   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 
										   0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 
										   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 
										   0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
										   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 
										   0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 
										   0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 
										   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 
										   0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 
										   0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 
										   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
										   0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
										   0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 
										   0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 
										   0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 
										   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 
										   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40}; 

segment("dm_sdram") char 	auchCRCLo[] = {0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 
										   0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD, 
										   0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 
										   0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 
										   0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4, 
										   0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 
										   0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 
										   0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4, 
										   0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 
										   0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 
										   0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 
										   0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26, 
										   0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 
										   0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 
										   0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 
										   0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68, 
										   0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 
										   0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5, 
										   0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 
										   0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 
										   0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C, 
										   0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 
										   0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 
										   0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C, 
										   0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 
										   0x43, 0x83, 0x41, 0x81, 0x80, 0x40};


// ------------------------------------------------------------------------



