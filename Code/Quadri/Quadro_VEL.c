// ----------------------------------------------------------------------
//			quadro velocita'											-
// ----------------------------------------------------------------------
// VEL_menu																-
// visualizza le velocità correnti e ne permette la modifica con il		-
// volantino															-
// su cmd [^] cambia la velocità selezionata							-
// ----------------------------------------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#include "Bolina.h"
#include "Define.h"
#include "Structure.h"
#include "Prototype.h"
#include "Extern.h"

void VEL_view_update(void);

segment("pm_sdram") void VEL_menu(void) {
	static int last_vcf=-1;
	static float last_Va=-1;
	static int time_update = 0;
	
	int	i;
	char	buffer[16];

	if (!menu_fase) {
		menu_fase++;
		ntacche_old = ntacche;	// azzera conteggio volantino
		menu_sel_row = 1;

	l001:
		time_update = time_counter;
		last_Va = Va;
		last_vcf = vcf;
		clear_lcd();
		VEL_view_update();
		return;
	}

	if((time_counter-time_update)>100*msec && (last_Va != Va || last_vcf != vcf)) goto l001;

	if(data_entry) {

		switch(data_entry) {

			case UP_key:			// cambia selezione
				menu_sel_row++;
				if(menu_sel_row==4) menu_sel_row=1;
				VEL_view_update();
				data_entry = 0;
				break;
		}
	}


	Volantino(2500);
	
	Step_from_Host();

	if(tacca) {
		tacca = 0;
		switch (menu_sel_row) {
			case 1:
				if (status != stato_gohome) {			// modifica della percentuale solo se non in stato di gohome.
					if (flag_move & 0x02) {
						if (Percent > 0) {
							if (Percent > 5) Percent-=5;
							else Percent-=1;
						}
					}
					else {
				    	if (Percent < 200) {
							if (Percent > 4) Percent+=5;
							else Percent+=1;
						}
					}
				}
				else Percent=100;

				VEL_view_update();
				break;

			case 2:
				if (flag_move & 0x02) {
					if (vxi <= 3.0) vxi-=0.1;
					else vxi-=1.0;
					if (vxi < 0.0) vxi = 0.0;
				}
				else {
			    	if (vxi < 3.0) vxi+=0.1;
					else vxi+=1.0;
					if (vxi > vlx) vxi = vlx;
				}

				VEL_view_update();
				break;

			case 3:
				if (flag_move & 0x02) {
					vcf-=500;
					if (vcf < 0) vcf = 0;
				}
				else {
					vcf+=500;
					if (vcf > vmf) vcf = vmf;
				}
				i=sprintf(buffer,"%i ",vcf);
				write_string_lcd(2,10,buffer,i);
				Set_Spindle_Speed();
			break;
		}
	}
}

// -------------------------------------------------

segment("pm_sdram") void VEL_view_update(void) {

	int		i, m, riga, colonna;
	char	buffer[16];

	i=sprintf(buffer,"%i%% ",Percent);	// percentuale
	write_string_lcd(1,3,buffer,i);

	if(opt & opt_vis)
		//mm/s
		i=sprintf(buffer,"%.1f ", vxi);
	else {
		//mm/min
		m = (int) (vxi * 60);				// converti in mm/min
		i=sprintf(buffer,"%i ",m);
	}
	write_string_lcd(1,10,buffer,i);		// velocità corrente

	if(opt & opt_vis){
		//mm/s
		i=sprintf(buffer,"%.1f ",Va);
	}
	else {
		//mm/min
		m = (int) (Va * 60);
		i=sprintf(buffer,"%i ",m);
	}
	write_string_lcd(2,3,buffer,i);			// velocità %

	i=sprintf(buffer,"%5i ",vcf);			// velocità fresa
	write_string_lcd(2,10,buffer,i);

	switch(menu_sel_row) {
		case 1:
			riga = 1; colonna = 3;
			break;
		case 2:
			riga = 1; colonna = 10;
			break;
		case 3:
			riga = 2; colonna = 10;
			break;
	}

	load_cursor_lcd(riga, colonna);			// accende il cursore
}
