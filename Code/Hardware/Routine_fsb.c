// ------------------------------------------------------
// -	routine_fsb.c									-
// -													-
// -	contiene le funzioni usate per la gestione FSB	-
// -													-
// ------------------------------------------------------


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
#include "Reference.h"


extern void Componi_FSB(void);

segment("dm_sdram") int nro_tacche_tmp1;
segment("dm_sdram") int nro_tacche_tmp2;

// ----------------------------------------------
// - routine inizializzazione vettori PORTE_FSB -
// ----------------------------------------------

segment("pm_sdram") void Init_seq_porte() {

	int i;
	//tabella strutture porte FSB per sezione I/O
	for(i = 0; i < FSB_end; i++) {
		if (i==0){
			seq_porte[i].n_disp = 5;
			seq_porte[i].n_porta =0;
			seq_porte[i].R_w = 0;
			seq_porte[i].FSB_dato = 0;
		}
		if (i==1){
			seq_porte[i].n_disp = 5;
			seq_porte[i].n_porta = 1;
			seq_porte[i].R_w = 0;
			seq_porte[i].FSB_dato = 0;
		}
		if (i==2){
			seq_porte[i].n_disp = 5;
			seq_porte[i].n_porta = 5;
			seq_porte[i].R_w = 0;
			seq_porte[i].FSB_dato = 0;
		}
		if (i==3){
			seq_porte[i].n_disp = 5;
			seq_porte[i].n_porta = 6;
			seq_porte[i].R_w = 1;
			seq_porte[i].FSB_dato = 0;
		}
		if (i==4){
			seq_porte[i].n_disp = 5;
			seq_porte[i].n_porta = 7;
			seq_porte[i].R_w = 1;
			seq_porte[i].FSB_dato = 0xaa;
		}

		addr_FSB = (unsigned char *)&(seq_porte[i]);
		Componi_FSB();				// aggiorna il campo Addr_cmd
	}
}


// ----------------------------------------------
// Gestisce le fasi di comunicazione FSB

segment("pm_sdram") void Comunica_FSB(void) {

	if (addr_tmp==(unsigned char *)&(K_stato_tmp[0])) {
		if ((K_stato_tmp[0] == K_stato_tmp[3]) && (K_stato_tmp[1] == K_stato_tmp[4])) {
				kb_stato = (~((K_stato_tmp[4] * 256) + K_stato_tmp[3])) & 0xFFFF;
		}
	}

	// Aggiornamento numero tacche volantino
	nro_tacche_tmp2 = nro_tacche_tmp1;
	nro_tacche_tmp1 = seq_porte[speed_jog].FSB_dato & 0x7f;
	if (nro_tacche_tmp1 == nro_tacche_tmp2) ntacche = seq_porte[speed_jog].FSB_dato & 0x7f;

	if (init_mask==3) seq_porte[out_led].FSB_dato = kb_led;
	if (!init_mask) {
		seq_porte[out_led].FSB_dato = kb_led & 31;
		init_mask = 1;
	}
	else {
		seq_porte[out_led].FSB_dato = kb_led | 64;
		init_mask = 0;
	}
}


// ----------------------------------------------
// inizializza variabili per la routine Comunica_FSB

segment("pm_sdram") void Init_FSB(void) {

	index_FSB = (unsigned char *)&(Sequenza_porte);
	flag_FSB = 1;
	addr_FSB = (unsigned char *)&(seq_porte[0]);
	addr_tmp = (unsigned char *)&(K_stato_tmp[0]);
	scrivi_lcd = 0;
	Comunica_FSB();
}


// ----------------------------------------------

segment("pm_sdram") void Gestione_Led( int led, int stato) {

	if(stato) kb_led |= led;
	else kb_led &= ~led;

	switch (led) {
		case led_home:
			if (!stato) LED_START_OFF;
			else LED_START_ON;
		break;

		case led_pausa:
			if (!stato) LED_PAUSA_OFF;
			else LED_PAUSA_ON;
		break;
	}
}


// eof


