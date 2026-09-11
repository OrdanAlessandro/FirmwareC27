
#ifndef BOLINA_H
#define BOLINA_H


/*****************************************************************************
** Bolina.h                                
**
****************************************************************************/
#define N 1024
#define M 10
#define N_CMD 1000
#define LM_BSR 75000
#define FLASH_PERIOD  0x01000           /* Period of blink rate in cycles */
#define VPD  1.51515151515151e-005
#define SEC  6.60000000000000e+007

#define fpsz_sine  0xd07c

// --- Port address CPLD SCNC1.0 --------------

#define SPD   0x0300000C    // DAC velocità spindle
#define OUT1  0x03000005                
#define OUTB  0x03000006                
#define OUTA  0x03000008
#define RES_AB  0x03000009	// reset contatore sicurezza generatore impulsi
#define INS  0x03000010     // lettura sensori fine corsa
#define INA  0x03000011     // lettura segnali di allarme
#define IAX  0x03000012		// lettura segnali ausiliari
#define SAA  0x03000013		// lettura azionamenti
#define IAV  0x03000014		// lettura pneumatica e ausiliari

// --- Port address comunicazione seriale FSB --

#define OSU  0x03000007                // write data
#define ISU  0x03000016                // read data


// --- ENCODER ---------------------------------------

#define EN_XY		0x0300001B	// encoder X, Y
#define EN_ZK		0x0300001C  // encoder Z, K
#define EN_HL		0x0300001D  // encoder H, L

#define RES_CNT  	0x0300001F	// reset contatori encoder

#define ZERO_EX    	8			// segnale di zero encoder
#define ZERO_EY    	17
#define ZERO_EZ    	8
#define ZERO_EK    	17
#define ZERO_EH    	8
#define ZERO_EL    	17


// --- Porte blocchi timer per impulsi motori -------

#define P1X  0x03000000			// Asse X
#define P1Y  0x03000001         // Asse Y
#define P1Z  0x03000002         // Asse Z
#define P1K  0x03000003         // Asse K
#define P1H  0x03000004         // Asse H


// --- descrizione segnali porta INS ----------------

#define SENS_X    0x0001        // Sensore X
#define SENS_Y    0x0002        // Sensore Y
#define SENS_Z    0x0004        // Sensore Z
#define SENS_A    0x0008        // Sensore A
#define SENS_B    0x0010        // Sensore B
#define SENSZDW  5              // Sensore preset
#define SRR		 6              // Sensore mag. utensili dentro
#define SRF		 7              // Sensore mag. utensili fuori
#define SENSL    8              // Sensore L

#define PRESETZDW 0x20
#define BITPROBE3D   SENSZDW          		// Segnale di contatto probe3D

/*SEGNALI PORTA ALLARMI (INA)*/
#define S_24S     0                     /*Alimentazione 24V sensori*/
#define S_5VS     1                     /*Alimentazione 5V sensori*/
#define ALLCOND1  2                     /*Allarme temperatura condizionamento*/
#define ALLCOND2  3                     /*Allarme presenza e flusso liquido di raffredamento*/
#define ALLINV    4                     // Allarme inverter mandrino
#define MODE      5                     // condizione del selettore modale a chiave
#define SICUREZZA 6                     // Allarme pulsante emergenza & coperture
#define OUT_FSB   7                     // Bit controllo ricezione frame seriale FSB


/*SEGNALI AUSILIARI (IAX)*/
#define PAUSEKEY 0                     // Tasto pausa
#define HOMEKEY  1                     // Tasto home
#define HOMEEXT  2                     // Home da connettore esterno
#define AUX      3                     // ausiliario
#define SPL1     4                     // ausiliario 1 mandrino
#define SPL2	 5                     // ausiliario 2 mandrino
#define ABICH1   6                     // abilitazione da tastierino
#define ABICH2   7                     // abilitazione da selettore e da tastierino

#define SENS_V	0x20

/*SEGNALI AUSILIARI (IAV)*/
#define PCU		 0                     // pressostato cambio utensile
#define LLS		 1                     // livellostato liquido spray
#define INAUX1	 2                     // ausiliario 1
#define INAUX2	 7                     // ausiliario 2
#define RPM0	 3                     // allarme velocità 0 mandrino
#define PPI	     4                     // pressostato pressione impianto
#define IA1	     5           
#define IA2		 6     


#define SENS_W	0x02
#define SENS_C	0x04


// descrizione porta OUT1
#define 	_on_off_inv		0
#define 	_spray			2
#define 	_clean			3
#define 	_clean_c		0x08
#define 	_clamp			4
#define 	_clamp_c		0x10
#define 	_press			5
#define 	_c_led_home		8			// console led home
#define 	_c_led_pausa		9			// console led pausa
#define 	_on_out_aux		0xffbf			// usata per sincronismo laser
#define 	_off_out_aux		0x40
#define 	_Pwm_out			15
#define		on_in_aux		0x8


///////////////////////////////////////////////////////////
// Porte seriale FSB
// Bit porta ISU
/*
#define ADS0     0
#define ADS1     1
#define ADS2     2
#define ADS3     3
#define Dato0    4
#define Dato1    5
#define Dato2    6
#define Dato3    7
#define Dato4    8
#define Dato5    9
#define Dato6    10
#define Dato7    11
#define Parità   12
*/

///////////////////////////////////////////////////////////

#define L_ISO   	4000000			// dimensione fifo iso
#define L_34ISO 	3900000			// limite fifo iso

#define L_CMD 		100000			// dimensione fifo cmd
#define L_CMD_B 	95000			// limite fifo cmd

///////////////////////////////////////////////////////////
// USB
/*Indirizzi USB Banco 1*/
#define USBRD	0x0107fffd				/* indirizzo lettura porta USB */
#define USBWR	0x0107fffe				/* indirizzo scrittura porta USB */
#define L_cycle 128
#define fifo_halt 1
#define n_byte_rx 10
#define n_byte_tx 10


/*Parametri limite Rd_fifo*/
#define N_BLK 64						// numero byte di un blocco
#define L_RD  5000						// dimensione fifo
#define L_RD_D 4750						// limite n° caratteri per inserimento byte
#define L_RD_R 128						// limite n° caratteri per sbloccare RX (Flag9 = 0)
#define L_RD_B 64						// limite n° caratteri per bloccare RX (Flag9 = 1)

/*macro lettura scrittura EZ_USB */
#define READ_USB	R0 = DM(USBRD);
#define WRITE_USB	DM(USBWR) = R0;

/* tabella condizioni fifo USB: */
/* Flag3 == /TXE = 0 FT245BM non disponibile in scrittura*/
/* Flag3 == /TXE = 1 FT245BM disponibile in scrittura*/
/* Flag2 == /RXF = 0 FT245BM non disponibile in lettura*/
/* Flag2 == /RXF = 1 FT245BM disponibile in lettura*/

////////////////////////////////////////////////////////////////////////////////

#endif
