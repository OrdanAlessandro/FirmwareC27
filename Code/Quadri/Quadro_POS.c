// ----------------------------------------------------------------------
//	POS_menu														-
//  visualizza la posizione corrente e con offset dell'asse selezionato -
//  su cmd [^] gestisce il cambio asse se jog non è attivo				-
//  se View_status=0, inizializza le variabili e il display			   	-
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

segment("pm_sdram") void POS_menu(void) {

	int		i;
	float 	Pc, Po;
	extern int Sr;
	char	s[2], buffer[50];

	if (!menu_fase) {
		menu_fase++;
	l001:
		clear_lcd();
		for (i=0; i<HMA; i++) Vx2[i].updatePos = true;	// annulla old pos
	}
	
	//Aggiorna il display quando cambia almeno la terza cifra decimale della posizione
	float opos = Vx2[AXES_view].Opos * Vx[AXES_view].Fix;
	float cpos = Vx[AXES_view].Cpos * Vx[AXES_view].Fix;

	if (Vx2[AXES_view].updatePos || fabs(opos - cpos) > 0.0005) {
		Vx2[AXES_view].updatePos = false;
		
		Vx2[AXES_view].Opos = Vx[AXES_view].Cpos;
		Pc = Po = Vx[AXES_view].Cpos * Vx[AXES_view].Fix + ((float)Vx[AXES_view].Ngiri * Vx[AXES_view].Pv);
		
		switch(AXES_view) {
			case Ax:
				if (status & stato_run)
					Po = Pc - X_xpi;
				else if (status & stato_test)
					Po = Pc - xpi - JogGetOffsetX();
				else
					Po = Pc - xpi;
				break;
				
			case Ay:
				if (status & stato_run)
					Po = Pc - X_ypi;
				else if (status & stato_test)
					Po = Pc - ypi - JogGetOffsetY();
				else
					Po = Pc - ypi;
				break;

			case Az:
				if (status & stato_run) Po = X_zpi - Pc;
				else if(status & stato_test){
					if(jog_preset!=0)
						Po = jog_preset - zam - Pc;
					else if (cgm == TGM_ATC)
						Po = Mag_Utensili[ntc].preset - zam - Pc;
					else if(cgm == TGM_MULTI || cgm == TGM_MULTI_PNEU)
						Po = MMandrino[ntc-1].preset - zam - Pc;
					else if(cgm == TGM_MONO)
						Po = zpi - Pc - zam;
				}
				else {
					if (cgm == TGM_ATC) 	Po = Mag_Utensili[ntc].preset - zam - Pc;
					if ((cgm == TGM_MULTI) || (cgm == TGM_MULTI_PNEU))	Po = MMandrino[ntc-1].preset - zam - Pc;
					if (cgm == TGM_MONO) 	Po = zpi - Pc - zam;
				}				
				break;

			case Aa:
				if (status & stato_run) Po = Pc - X_api;
				else Po = Pc - api;
				break;
				
			case Ab:
				if (status & stato_run) Po = Pc - X_bpi;
				else Po = Pc - bpi;
				break;
				
			case Ac:
				if (status & stato_run) Po = Pc - X_cpi;
				else Po = Pc - cpi;
				break;
				
			case Av:
				if (status & stato_run) Po = Pc - X_vpi;
				else Po = Pc;
				break;
				
			case Aw:
				if (status & stato_run) Po = Pc - X_wpi;
				else Po = Pc;
				break;
		}
		
		s[0] = Vx[AXES_view].Sa;
		s[1] = 0x00;
		snprintf(buffer,17,"%sc %.3f            ", s, Pc);
		copy_string_lcd(1,1,buffer);
		snprintf(buffer,17,"%so %.3f            ", s, Po);
		copy_string_lcd(2,1,buffer);
	}
	
	if (!data_entry) return;

	switch(data_entry) {

		case UP_key:			// se richiesta di cambio asse

			if (status & stato_test) return;	// se jog attivo, gli lascio la gestione della richiesta
			data_entry = 0;
			
	l002:	AXES_view++;
			if (AXES_view == HMA) AXES_view = 0;
			if (!Vx[AXES_view].Pa) goto l002;
			goto l001;
	}
}


