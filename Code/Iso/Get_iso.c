//--------------------------------------------------------------------------
//	Get_iso.c
//--------------------------------------------------------------------------

#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "Bolina.h"
#include "RxTx.h"
#include "Reference.h"
#include "..\Utility\V3.h"
#include "..\Utility\V9.h"
#include "..\Utility\Arc3.h"
#include "..\Utility\Circle3.h"
#include "RxTx.h"

extern char** msg_testi[];

#include "Elab_iso.c"
#include "Exec_iso.c"
#include "Int_lineare_iso.c"
#include "Int_circolare_iso.c"
#include "Int_elicoidale_iso.c"
#include "Analisi_iso.c"
#include "Rtn_iso.c"
#include "M200.c"
#include "PosAssi.c"
#include "Limiti.c"

segment("dm_sdram") int Flag_carica_mappatura = 0;
segment("dm_sdram") int indice_mappatura = 0;
segment("dm_sdram") bool elaborazione_programma_iso = false;
segment("dm_sdram") bool elaborazione_sezione_setup_iso = false;
segment("dm_sdram") bool esegui_sezione_setup_iso = false;

void Genera_Vettori(void);


#define BUF_SIZE 20

//--------------------------------------------------------------------------

segment("pm_sdram") void Init_Pnt_Fifo_Iso(void) {

	isof_pnt_out = iso_fifo;		// pnt di estrazione da	fifo iso
	isof_chr_out = 0;				// cnt caratteri in fifo
	isof_blk_out = 0;				// cnt blocchi in fifo
	nbe =							// n.ro	blocchi	eseguiti
	stop_elab_iso =	0;				// sospende elab. vettori
}

segment("pm_sdram") int Init_Pnt_Fifo_Procedure_Iso(int indice_procedura) {
	if(indice_procedura<0 || indice_procedura>=NUM_PROCEDURE_ISO || procedure_iso[indice_procedura].ptr_iso==0){
		Fault = msg_procedura_non_definita;
		return Fault;	
	}
	isof_pnt_out = procedure_iso[indice_procedura].ptr_iso;		// pnt di estrazione da	fifo iso
	isof_chr_out = 0;				// cnt caratteri in fifo
	isof_blk_out = procedure_iso[indice_procedura].start_line;	// cnt blocchi in fifo
	nro_riga_iso = nbe = procedure_iso[indice_procedura].start_line;			// n.ro	blocchi	eseguiti
	AvviaElaborazioneIso(); //Da Init_Pnt_Fifo_Procedure_Iso
	return Fault;
}

//Funzione di reset variabili elaborazione dati, richiamata solamente a inizio RUN
segment("pm_sdram") void Clear_Var_Eldata(void) {
	//Annulla gruppo mandrino corrente i elaborazione e in esecuzione
	X_gmc = E_gmc = E_acs = -1;
	X_nct = X_nuc = E_nuc = -1;
	X_probe_flg = 0;
	
	//Esegue al primo ciclo la sezione setup
	esegui_sezione_setup_iso = true;
}

//Funzione di inizializzazione richimata solamente a inizio RUN e in caso di multilavorazione (non in caso di ripetizioni)
segment("pm_sdram") void Init_Var_Eldata(void) {

	int	i;
	errore_fuori_mappatura = false;
	
	E_acs = X_acs;		// accessorio corrente
	E_ngm = -1;			// nuovo gruppo mandrino
	E_gmc = X_gmc;		// gruppo mandrino corrente
	E_nuc =	X_nuc;		// numero utensile corrente
	E_ntc = ntc;	 	// numero torretta corrente
	E_sdc = sdc;		// stato del cono
	E_nud = nud;		// numero utensile diamantatrice
	E_neb = neb;		// stato nebulizzatori
	
	//Annulla utensile in uso per accessori che non prevedono il cambio utensile
	E_nus = 0;			// numero utensile satinatrice
	
	//Annulla offset e preset
	E_preset = 0;
	E_xpo =	0;
	E_ypo = 0;
	
	E_xpi =	L_xpi =	xpi;// posizioni iniziali
	E_ypi =	L_ypi =	ypi;
	E_zpi =	zpi;
	E_api =	api;
	E_bpi =	bpi;
	E_cpi =	cpi;
	E_wpi =	0.0;
	E_vpi =	0.0;

	// ripetizioni
	E_nrx = E_nry = E_nrz = 0;

	Check_Ripetizioni_XY();

	flag_map = probe_flg = 0;	// mappatura

	flag_piano_inclinato = 0;	// piano x3 punti


	Piano_lavoro = 17;	// piano di lavoro XY
	Unita_misura = 0;	// 0 = in millimetri, 1 = inch
	valori_relativi	= false;// false = assoluti, true = relativi
	IJK_assoluti = false;
	massima_discesa_cage = cage_zlimite;
	
	sf_svincoloZ = 0.0;
	dati_produzione_inviati = false;
}

//Fuzione di inizializzazione richiamata a inizio RUN, miltilavorazione e ripetizioni
segment("pm_sdram") void Init_Data_Vettori(void) {
	elaborazione_programma_iso = false;
	elaborazione_sezione_setup_iso = false;
	
	riga_corrente = NULL;
	velocita_probe_3d = 0;
	sollevamento_z_probe =0;
	massima_discesa_z_probe = 0;
	flag_alm_iso = 0;					//flag verifica allarmi abilitata da ISO
	upa_iso = upa;
	flag_run = 0;						// opzioni stato di run
	fine_elab_iso = 0;					// interrompe elaborazione iso
	flag_run_int = 0;					// opzioni interrupt di	run
	vct_in_prec = vct_tot	= vct_in = vct_out = 0;		// pnt inserimento ed estrazione
	nro_riga_iso = 0;					// nro della riga iso corrente
	last_G_code = 0;					// linear_jump
	flag_seq = 0;
	Flag_Specchiatura = Flag_Caa = 0;
	Flag_carica_mappatura = indice_mappatura = 0;
	flag_arresto_sequenza = 0;
	vettore_inizio_arresto = NULL;
	flag_M95 = 0;		//Disabilita sincronismo automatico assi
	flag_velocita_interpolate = (aar == 0x03);	//inizializza con impostazione FW
	flag_seq = 0;
	flag_seq_elab = 0;
	E_offset_X = 0;
	E_offset_Y = 0;
	velocita_probe_lineare = 0;
	cage_fifo_in = cage_fifo_out = 0;
	delayed_goto_counter = 0;
	memset(&Vc, 0x00, sizeof(VETTORE));
	
	shift_z_lettura_calibro = 0;
	
	//Resetta eventuale condizione di verifica tastatura fallita
	Alarms &= ~Alm_check_tastatura;

	// indirizzo di	inizio fifo vettori (usato in run.asm)
	vect_start_addr	= (unsigned char *)SqV;

	//Inizializza la posizione assoluta corrente
	SetPosAbs(Ax,(float)Vx[Ax].Cpos * Vx[Ax].Fix);
	SetPosAbs(Ay,(float)Vx[Ay].Cpos * Vx[Ay].Fix);
	SetPosAbs(Az,(float)Vx[Az].Cpos * Vx[Az].Fix);
	SetPosAbs(Aa,(float)Vx[Aa].Cpos * Vx[Aa].Fix + ((float)Vx[Aa].Ngiri * Vx[Aa].Pv));
	SetPosAbs(Ab,(float)Vx[Ab].Cpos * Vx[Ab].Fix + ((float)Vx[Ab].Ngiri * Vx[Ab].Pv));
	SetPosAbs(Ac,(float)Vx[Ac].Cpos * Vx[Ac].Fix + ((float)Vx[Ac].Ngiri * Vx[Ac].Pv));
	SetPosAbs(Av,(float)Vx[Av].Cpos * Vx[Av].Fix + ((float)Vx[Av].Ngiri * Vx[Av].Pv));
	SetPosAbs(Aw,(float)Vx[Aw].Cpos * Vx[Aw].Fix + ((float)Vx[Aw].Ngiri * Vx[Aw].Pv));
	
	//Inizializza la posizione iso corrente
	viso.x = vabs.x - E_xpi;
	viso.y = vabs.y - E_ypi;
	viso.z = E_zpi - vabs.z;
	viso.a = vabs.a - E_api;
	viso.b = vabs.b - E_bpi;
	viso.c = vabs.c - E_cpi;
	viso.v = vabs.v - E_vpi;
	viso.w = vabs.w - E_wpi;
	viso.flag = 0;
	
	Epi_Update();
	
	E_matrice_posizioni = matrice_posizioni;
	
	//Esito operazione di alcuni comandi ISO
	X_executionStatus = 0;
	
	//Abilita controllo collisioni in esecuzione ISO di default (poi controlla anche abilitazione globale)
	E_enableaAdditionalLimitsCheck = true;
	X_enableaAdditionalLimitsCheck = true;
	
	//Disabilita funzioni di acquisizione
	calDataFunctionId = 0;
	calDataFunction = 0;
	
	//Azzera e disabilita trasformazioni
	Matrix_Clear(&isoTrans1);
}


// --------------------------------------------------------------


segment("pm_sdram") int Check_Req_Allineamento(void) {

	int	i;

	// rotazione
	flagAllineaLastre &= ~FLG_ALLINEA_LASTRE_DISABLE_LOAD;	//da Req_Allineamento
	flagAllineaLastre &= ~FLG_ALLINEA_LASTRE_ENABLED; 	//da Req_Allineamento

	Angolo_Rotazione = 0.0;
	Flag_Rotazione = 0;
	ScalaX = ScalaY = 1;

	if(!aal) return 0;

	if(aal>=1 && aal<=3) {

		i = aal-1;
		if(Lastra[i].flag & flg_lastra_eseguito) {
			xpi = Lastra[i].xcforo1;
			ypi = Lastra[i].ycforo1;
			if(!fal) zam =	Lastra[i].hvalue + cha;

			Angolo_Rotazione = Lastra[i].angolo;
			Coseno = Lastra[i].coseno;
			Seno = Lastra[i].seno;
			
			ScalaX = 1;
			ScalaY = 1;
			if(Lastra[i].flag & flg_lastra_scala){
				//Calcola fattore di scala Y in base al rapporto tra le distanze dei centri (terica e misurata)
				float distanza_teorica = sqrt(Lastra[i].dxc2*Lastra[i].dxc2 + Lastra[i].dyc2*Lastra[i].dyc2);
				float distanza_misurata = sqrt((Lastra[i].xcforo1-Lastra[i].xcforo2)*(Lastra[i].xcforo1-Lastra[i].xcforo2) + (Lastra[i].ycforo1-Lastra[i].ycforo2)*(Lastra[i].ycforo1-Lastra[i].ycforo2));
				ScalaY = distanza_misurata/distanza_teorica;
			}
			
			flagAllineaLastre |= FLG_ALLINEA_LASTRE_DISABLE_LOAD; //da Req_Allineamento
			flagAllineaLastre |= FLG_ALLINEA_LASTRE_ENABLED; //da Req_Allineamento
			Flag_Rotazione = 1; //Da Req_Allineamento
			
			return 0;
		}
	}

	Send_Iparm(-1, RxTx_bch);	// sospende eventuale batch

	return(Fault = msg_err_dati_lastra);
}


segment("pm_sdram") void Insert_Vector(int cmd) {
	Vc.cmd = cmd;
	agg_nro_vettori();
}

segment("dm_sdram") float	xabs;
segment("dm_sdram") float	yabs;
segment("dm_sdram") float	zabs;

// --------------------------------------------------------------
//	elabora_dati_iso
// --------------------------------------------------------------
segment("pm_sdram") void elabora_dati_iso(void)	{
	int i;
	char *save_isof_pnt_out;
	char comando[11];
	
	
	// vi e' spazio	in fifo	vettori?
	if(vct_tot > limite_max_vettori)
		return;

	if(stop_elab_iso)
		return;

	// vi sono blocchi in fifo iso?
	if(isof_blk_out == isof_blk_in) return;
	
	if(fine_elab_iso) return;

// --- processo	della stringa iso --------------------------

	nro_riga_iso++;						// agg.	nro riga iso
	
	riga_corrente = isof_pnt_out;

	function_iso = 0;					// clear flag
	function_iso_value = 0;			//Flag delle variabili iso presenti e con valore valido
	
	//Azzera movimenti relativi
	if(!IJK_assoluti)
		I_value = J_value = K_value = 0;
		
	 while(1) {
	 	
	 	if(elaborazione_sezione_setup_iso){
	 		//Sto interpretando codice interno alla sezione di setup, va eseguito solo al primo ciclo!
	 		if(!esegui_sezione_setup_iso){
	 			switch(*isof_pnt_out) {
	 				
	 			case 0x0d:
					RemoveIsoChar();
					isof_blk_out++;
					return;
					
				case '#':
					i=0;
					RemoveIsoChar();
					if(StrIsoEqualNoCase("ENDSETUP")){
						elaborazione_sezione_setup_iso = false;
						esegui_sezione_setup_iso = false;
					}
					//Procede fino a fine riga
					SkipIsoLine(true);
					isof_blk_out++;
					return;
					
				default:
					RemoveIsoChar();
					continue;	
	 			}
	 		}
	 	}
	 	
		if(elaborazione_programma_iso){
	 		//Caricamento stringhe in buffer programma M200: copia i caratteri sul buffer
					
			switch(*isof_pnt_out) {
			case 0x0d:
				//Fine riga, inserisce una virgola nel buffer
				RemoveIsoChar();
				
				isof_blk_out++;
				if(M200Iso.numero_byte>0 && M200Iso.buffer[M200Iso.numero_byte-1]!=','){
					if(M200Iso.numero_byte+1>=SIZE_COMANDI_SOTTOPROGRAMMA-1){
						SetFault(msg_alm_riga_iso,nro_riga_iso);
						WriteHostMessage("\\war=#PRG out of maximum size\r");
						return;
					}
				
					//Non inserisce mai comandi vuoti!!
					M200Iso.buffer[M200Iso.numero_byte]=',';
					M200Iso.numero_byte++;
				}
				else{
					if(M200Iso.numero_byte+3>=SIZE_COMANDI_SOTTOPROGRAMMA-1){
						SetFault(msg_alm_riga_iso,nro_riga_iso);
						WriteHostMessage("\\war=#PRG out of maximum size\r");
						return;
					}
					//Al posto dei comandi vuoti inserisce commenti, per rispettare il numero di blocchi!
					M200Iso.buffer[M200Iso.numero_byte++]='(';
					M200Iso.buffer[M200Iso.numero_byte++]=')';
					M200Iso.buffer[M200Iso.numero_byte++]=',';
				}				
				return;
			case 'M':{
				//Ricerca eventuale M02 dovuto e errore di chiusura del sottoprogramma
				save_isof_pnt_out = isof_pnt_out;

				float value=0;
				acq_valore_float(&value);
				
				if(value==2){
					SetFault(msg_alm_riga_iso,nro_riga_iso);
					WriteHostMessage("\\war=Missing #END command\r");
					return;
				}
					
				//Ripristino i puntatori al buffer circolare
				isof_pnt_out = save_isof_pnt_out;
				goto copy_to_program;
			}
			
			case '#':{
				//comando speciale
				save_isof_pnt_out = isof_pnt_out;
		
				RemoveIsoChar();
				
				i=0;
			
				//scansiona i 10 caratteri successivi, se il quarto è '?' o '=' ==> passa alla gestione comandi, altrimenti elabora
				while(*isof_pnt_out != 0x0d && i<10){
				
					comando[i] = *isof_pnt_out;
					i++;
				
					RemoveIsoChar();
				}
			
				comando[i] = 0;
			
				//Ripristino i puntatori al buffer circolare
				isof_pnt_out = save_isof_pnt_out;
				
				if(StrEqualNoCase(comando,"END")){
					//Fine procedura M200
					goto fine_elab_m200;
				}
				//Non era un comando di fine elaborazione ==> passa alla gestione default
				goto copy_to_program;
			}
			case ' ':
			case '\t':
				if(M200Iso.numero_byte==0 || M200Iso.buffer[M200Iso.numero_byte-1]==','){
					//Spazi all'inizio del comando non sono presi in considerazione!
					RemoveIsoChar();
					break;
				}
				//Altrimenti passa al default
			
			default:
			copy_to_program:
				M200Iso.buffer[M200Iso.numero_byte]=*isof_pnt_out;
				M200Iso.numero_byte++;
				if(M200Iso.numero_byte>=SIZE_COMANDI_SOTTOPROGRAMMA-1){
					SetFault(msg_alm_riga_iso,nro_riga_iso);
					WriteHostMessage("\\war=#PRG out of maximum size\r");
					return;
				}
				RemoveIsoChar();
				break;
			}
	 	}
		else{
			switch(*isof_pnt_out) {

				case 'G':
					if(function_iso & G_funct) {
						if(acq_valore_float(&G_value_f2))
							function_iso_value|=other_G_funct;
					
						if(G_value_f2==90)
							valori_relativi = false;	// valori assoluti
						else if(G_value_f2==91)
							valori_relativi = true;		// valori relativi
						else if(G_value_f2==90.1)
							IJK_assoluti = true;		// IJK assoluti
						else if(G_value_f2==91.1)
							IJK_assoluti = false;		// IJK relativi
						else{
							other_G_code = (int)G_value_f2;	//Altro comando ISO
							function_iso |= other_G_funct;
						}
					}
					else {
						if(acq_valore_float(&G_value_f)) function_iso_value|=G_funct;
						G_code = (int)(G_value_f);
						function_iso |=	G_funct;
					}
				break;

				case 'X':
					if(acq_valore_float(&X_value)) function_iso_value|=X_funct;
					function_iso |=	X_funct;
				    break;

				case 'Y':
					if(acq_valore_float(&Y_value)){
						function_iso_value|=Y_funct;
						if(!(G_code == 52 || G_code == 59) && !valori_relativi)
							Y_value += dyi;
					}
					function_iso |=	Y_funct;
					break;

				case 'Z':
					if(acq_valore_float(&Z_value)) function_iso_value|=Z_funct;
					function_iso |=	Z_funct;
				break;

				case 'A':
					if((function_iso & M_funct)==0 || M_value==95){
						if(sABC & sABC_A2B)
							goto change2B;
						if(sABC & sABC_A2C)
							goto change2C;
					}
				change2A:
				
					if(acq_valore_float(&A_value)) function_iso_value|=A_funct;
					function_iso |=	A_funct;
				    break;

				case 'B':
					if((function_iso & M_funct)==0 || M_value==95){
						if(sABC & sABC_B2A)
							goto change2A;
						if(sABC & sABC_B2C)
							goto change2C;
					}
				change2B:
					if(acq_valore_float(&B_value)) function_iso_value|=B_funct;
					function_iso |=	B_funct;
					break;

				case 'C':
					if((function_iso & M_funct)==0 || M_value==95){
						if(sABC & sABC_C2A)
							goto change2A;
						if(sABC & sABC_C2B)
							goto change2B;
					}	
				change2C:
					if(acq_valore_float(&C_value)) function_iso_value|=C_funct;
					function_iso |=	C_funct;
					break;
				
				case 'V':
				
				change2V:
					if(acq_valore_float(&V_value)) function_iso_value|=V_funct;
					function_iso |= V_funct;
					break;
					
				case 'W':	
					if((function_iso & M_funct)==0 || M_value==95){
						if(sABC & sABC_W2V)
							goto change2V;
					}
				change2W:				
					if(acq_valore_float(&W_value)) function_iso_value|=W_funct;
					function_iso |=	W_funct;
					break;
				
				case 'U':
					if((function_iso & M_funct)==0 || M_value==95){
						if(sABC & sABC_U2V)
							goto change2V;
							
						if(sABC & sABC_U2W)
							goto change2W;	
					}		

					if(acq_valore_float(&U_value)) function_iso_value|=U_funct;
					function_iso |=	U_funct;
					break;
				
				case 'D':
					if(acq_valore_float(&D_value)) function_iso_value|=D_funct;
					function_iso |=	D_funct;
					break;
					
				case 'E':
					if(acq_valore_float(&E_value)) function_iso_value|=E_funct;
					function_iso |=	E_funct;
			    	break;

				case 'O':
					if(acq_valore_float(&O_value)) function_iso_value|=O_funct;
					function_iso |=	O_funct;
				    break;
			    

				case 'I':
					if(acq_valore_float(&I_value)) function_iso_value|=I_funct;
					function_iso |=	I_funct;
				    break;

				case 'J':
					if(acq_valore_float(&J_value)) function_iso_value|=J_funct;
					function_iso |=	J_funct;
				    break;

				case 'K':
					if(acq_valore_float(&K_value)) function_iso_value|=K_funct;
					function_iso |=	K_funct;
				    break;

				case 'H':
					if(acq_valore_float(&H_value)) function_iso_value|=H_funct;
					function_iso |= H_funct;
					break;

	 			case 'F':
					if(acq_valore_float(&F_value)) function_iso_value|=F_funct;
					function_iso |= F_funct;
					break;

				case 'S':
					if(acq_valore_float(&S_value)) function_iso_value|=S_funct;
					function_iso |= S_funct;
					break;

				case 'T':
					if(acq_valore_float(&T_value_f)) function_iso_value|=T_funct;
					T_value = (int)T_value_f;
					function_iso |= T_funct;
					break;

				case 'M':
					if(acq_valore_float(&M_value_f)) function_iso_value|=M_funct;
					M_value = (int)M_value_f;
					M_value_x1000 = (int)(M_value_f*1000 + 0.5);
					function_iso |= M_funct;
					break;

				case 'P':
					if(acq_valore_float(&P_value)) function_iso_value|=P_funct;
					function_iso |= P_funct;
					break;

				case 'R':
					if(acq_valore_float(&R_value)) function_iso_value|=R_funct;
					function_iso |= R_funct;
					break;

				case 'Q':
					if(acq_valore_float(&Q_value)) function_iso_value|=Q_funct;
					function_iso |= Q_funct;
					break;

				
				case 'L':
					if(acq_valore_float(&L_value)) function_iso_value|=L_funct;
					function_iso |= L_funct;
					break;
						
				case 'N':
					if(acq_valore_float(&N_value)) function_iso_value|=N_funct;
					function_iso |= N_funct;
					break;
				
				case 0x0d:
					isof_pnt_out++;
					if(isof_pnt_out == isof_end) isof_pnt_out = iso_fifo;
					isof_blk_out++;

					Genera_Vettori();	// genera i vettori di esecuzione
					return;

				case '(':
					//Il commento lo salta fino alla fine della riga, anche se chiuso prima!!
					SkipIsoLine(false);
					break;

				case '#':{
					//comando speciale
					save_isof_pnt_out = isof_pnt_out;
					
					i=0;
					RemoveIsoChar();
			
					//scansiona i 10 caratteri successivi, se il quarto è '?' o '=' ==> passa alla gestione comandi, altrimenti elabora
					while(*isof_pnt_out != 0x0d && i<10){
				
						comando[i] = *isof_pnt_out;
						i++;
				
						RemoveIsoChar();
					}
			
					comando[i] = 0;
			
					//Ripristino i puntatori al buffer circolare
					isof_pnt_out = save_isof_pnt_out;
			
					if(i>=4 && (comando[3]=='?' || comando[3]=='=')){
						//Prova ad elaborarlo come stringa comando ISO
						VETTORE_CMD_USB *vcmd = (VETTORE_CMD_USB *)&Vc;

						int size = sizeof(vcmd->cmd_string);
						char *str_out = vcmd->cmd_string;
						//Trasferisce paro paro il comando
						do {
							if(size<=1){
								//Lughezza comando eccessiva!
								SetFault(msg_alm_riga_iso,nro_riga_iso);
								return;	
							}
					
							*str_out = *isof_pnt_out;
							str_out++;
							size--;
					
							RemoveIsoChar();
						
						} while	(*isof_pnt_out != 0x0d);
						//Termina la striga
						*str_out = 0;
						//Sostituisce # con
				
						(vcmd->cmd_string)[0] = '\\';
			
						Insert_Vector(cmd_iso_usb);
				
						RemoveIsoChar();
					
						isof_blk_out++;
						return;
					}
					if(StrEqualNoCase(comando,"SETUP")){
						elaborazione_sezione_setup_iso = true;
						//Procede fino a fine riga
						SkipIsoLine(true);
						isof_blk_out++;
						return;
					}
					else if(StrEqualNoCase(comando,"ENDSETUP")){
						elaborazione_sezione_setup_iso = false;
						esegui_sezione_setup_iso = false;
						//Procede fino a fine riga
						SkipIsoLine(true);
						isof_blk_out++;
						return;
					}
					else if(StrEqualNoCase(comando,"PRG")){
						//Inizializzazione procedura M200	
						elaborazione_programma_iso = true;
						M200Iso.numero_byte = 0;
						M200Iso.checksum = nro_riga_iso;
						M200Iso.numero_sottoprogramma = M_ISO_M200-9000;
						memset(M200Iso.buffer,0,SIZE_COMANDI_SOTTOPROGRAMMA);
						//Procede fino a fine riga
						SkipIsoLine(true);
						isof_blk_out++;
						return;
					}
					else if(StrEqualNoCase(comando,"END")){
					fine_elab_m200:
			
						if(!elaborazione_programma_iso){
							SetFault(msg_alm_riga_iso,nro_riga_iso);
							WriteHostMessage("\\war=Missing #PRG command\r");
							return;
						}
			
						//Fine procedura M200, inserisce M99
						if(M200Iso.numero_byte+4>=SIZE_COMANDI_SOTTOPROGRAMMA-1){
							SetFault(msg_alm_riga_iso,nro_riga_iso);
							WriteHostMessage("\\war=#PRG out of maximum size\r");
							return;
						}
						M200Iso.buffer[M200Iso.numero_byte++]='M';
						M200Iso.buffer[M200Iso.numero_byte++]='9';
						M200Iso.buffer[M200Iso.numero_byte++]='9';
						M200Iso.buffer[M200Iso.numero_byte++]=',';

						elaborazione_programma_iso = false;
			
						int save_nro_riga_iso=nro_riga_iso;
						nro_riga_iso=M200Iso.checksum;
						Insert_Vector(cmd_iso_m200);
						nro_riga_iso = save_nro_riga_iso;
					
						StopElaborazioneIso();
				
						//Procede fino a fine riga
						SkipIsoLine(true);
						isof_blk_out++;
						return;
					}
					//Altri possibili comandi...
			
					//se non interpretato genera errore!
					SetFault(msg_alm_riga_iso,nro_riga_iso);
					return;}
				
				default:
					isof_pnt_out++;
					if(isof_pnt_out == isof_end) isof_pnt_out = iso_fifo;
					break;
			}
		}
	}
}



segment("pm_sdram") void Genera_Vettori(void) {

	int i;
	bool cmd_M200 = ((function_iso & M_funct)!=0 && 200<= M_value && M_value<=204);
	
	// se la riga è	vuota, inserisco un vettore nullo
	if(!function_iso) Insert_Vector(null_vect);
	
	
	//Se sono in caricamento mappatura filtro il dato
	if(Flag_carica_mappatura && ((function_iso & G_funct)==0) && ((function_iso & XYZABC_funct)!=0)){
		
		if(indice_mappatura>=MAX_MAP_PUNTI){
			Fault = msg_punti_mappatura;
			status &= clear_stato_run;
			request	= rq_pause;
			return;
		}
		
		MAP[indice_mappatura].flag = 0;
		MAP[indice_mappatura].xpos = X_value;
		MAP[indice_mappatura].ypos = Y_value;
		MAP[indice_mappatura].zvalue = Z_value;
		
		indice_mappatura++;	
		
		Map_Lastra.cnt=indice_mappatura;
		
		function_iso &=	~(X_funct|Y_funct|Z_funct);
		return;
	}
	
	//Se lo stato delle procedure ISO non è corretto termina subito
	if(!procedure_iso_ok){
		Fault = msg_procedura_non_definita;
		request = rq_stop_run;
		return;
	}


	// se nel blocco iso NON esiste	la funzione G ma esiste	almeno una funzione XY o Z,
	// viene inserita la funzione G	con codice uguale a quello dell'ultimo G eseguito
	// Verifica che non ci sia un codice M3503 Z, che è relativo alla messa a fuoco laser

	// per evitare problemi ogni qualvolta si aggiunge un comando M che usa XYZABC... come
	// parametro, se la riga contiene M ma non G ==> non forzo funzione G
	if(!(function_iso & G_funct) && (!(function_iso & M_funct))){// || (M_value!=3503 && M_value!=3000))) {
		i = function_iso & XYZABCVW_funct;
		if(i) {
			function_iso |=	G_funct;
			G_code = last_G_code;
		}
	}


// --- F FEED RATE


	if((function_iso & F_funct) && !cmd_M200 && !(function_iso & G_funct) && !((function_iso & M_funct) && (M_value == 254 || M_value == 264))){
		function_iso &=	F_funct_clear;
		if(velocita_probe_lineare==0)
			Vc.auxfloat = F_value /	60.0;
		else
			Vc.auxfloat = velocita_probe_lineare /	60.0;

		Insert_Vector(F_feed_rate);
	}


// --- S SPINDLE


	if((function_iso & S_funct) && !cmd_M200 && (!(function_iso & G_funct)) && (!(function_iso & M_funct) || 
		(M_value!=1000 &&
		M_value!=3000 && 
		M_value!=22 && 
		M_value!=20))) {
		
		function_iso &=	S_funct_clear;
		Vc.auxfloat = S_value;
		Insert_Vector(S_spindle_speed);
	}


// --- T TOOL

	//Verifica che non sia una G12 dove T sta per numeri giri (Turns)	
	//o M1000 dove T sta per "test"			
	if((function_iso & T_funct) && !cmd_M200 && !(
			(function_iso & G_funct) && (G_code==12 || G_code==13 || G_code==32 || G_code==33) ||
			(function_iso & M_funct) && (M_value==1000) ||
			(function_iso & M_funct) && (M_value==180)
		)	
	){
		
		function_iso &=	T_funct_clear;

		E_ngm = 0;

		switch (T_value) {
			case 0:
			case 1:
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				E_ngm = UC_SPINDLE;
				if(cgm == TGM_MULTI) E_ngm = UC_MSPINDLE;
				if(cgm == TGM_MULTI_PNEU) E_ngm = UC_MPNEUSPINDLE;
				break;

			case 20:
			case 21:
				if(acs & Satinatrice) E_ngm = UC_SATINATRICE;
				break;

			case 22:
			case 23:
				if(acs & Guillocher) E_ngm = UC_GUILLOCHER;
				break;
				
			case 40:
			case 41:
			case 42:
			case 43:
			case 44:{
				int tool = T_value-40;
				if(!(custom_tool[tool].flag & flag_ct_enabled)) break;
				E_ngm = UC_CUSTOM_TOOL;
				break;}
				
			case 96:
			case 97:
			case 98:
				if(cgd == GD_DIACU) E_ngm = UC_DIACU;
				break;

			case 99:
				if(cgd == GD_DIASTD_A) E_ngm = UC_DIASTD_A;
				else if(cgd == GD_DIASTD_B) E_ngm = UC_DIASTD_B;
				else if(cgd == GD_DIALAMA) E_ngm = UC_DIALAMA;
				else if(cgd == GD_DIASTD_C) E_ngm = UC_DIASTD_C;
				break;
		}

		if(!E_ngm) {
			Fault = msg_nro_torretta_errato;
			request = rq_stop_run;
		}

		Vc.auxint = T_value;
		Insert_Vector(T_turret);
	}


// --- M FUNZIONI MISCELLANEE


	if(function_iso & M_funct) {
		function_iso &=	M_funct_clear;
		switch(M_value)	{


			case 0:			// M00 PAUSA
				if(function_iso & D_funct) function_iso &= D_funct_clear;
				else D_value = 0;
				Vc.auxint = (int)D_value;
				Insert_Vector(M00_pause);
				break;


			case 2:			// M02 FINE	PROGRAMMA
				flag_run =1;
				Insert_Vector(M02_program_end);
				//if(M_value_f==2.1)
				//fine_elab_iso = 1;
				break;


			case 3:			// M03 GRUPPO MANDRINO ON
				if(probe_flg) break;	// niente vettore se sono in tastatura

				if(E_ngm == -1)	goto get_error;
				Vc.auxint = E_ngm;
				Insert_Vector(M03_avvio_fresa_cw);
				break;
				

			case 4:			// M04 GRUPPO MANDRINO ON
				if(probe_flg) break;	// niente vettore se sono in tastatura
				if(E_ngm == -1)	goto get_error;
				Vc.auxint = E_ngm;
				if((cgm == TGM_MULTI) || (cgm == TGM_MULTI_PNEU)) Insert_Vector(M04_avvio_fresa_ccw);
				else Insert_Vector(M03_avvio_fresa_cw);
				break;
				
				
			case 5:			// M05 GRUPPO MANDRINO OFF
				ArrestoGruppoMandrino(); 
				E_gmc = -1;
				break;


			case 6:			// M06 CAMBIO UTENSILE
				
			
				//Non inserisce cambio utensile se in tastatura!
				if(probe_flg) break;
				
				
				if(cgd) Sinc_Pos_C(0,0);		// ev. sincronismo diamantatrice

				if(T_value != E_nuc || E_gmc != E_ngm) {		// se è	cambiato l'utensile
					if(Cambio_Gruppo_Mandrino()) {
						request	= rq_stop_run;
					}
				}
				
				//Imposta sempre il preset in funzione del gruppo mandrino corrente
				Imposta_Gruppo_Mandrino();
					
				//Aggiorna centro rotazione dopo aver impostato il preset
				Aggiorna_Centro_Rotazione();
					
				//Aggiorna X_zpi a seguito del cambio utensile
				Epi_Update();
					
				E_nuc =	T_value;
				E_gmc = E_ngm;			// aggiorna gruppo mandrino corrente
				
				//Annullo eventuale variabile preset utensile
				function_iso &= L_funct_clear;
				break;


			case 7:			// M07 NEBULA 1 ON
				if(probe_flg) break;		// niente vettore se sono in tastatura
				Vc.auxint = FLAG_SPRAY_LIQUIDO_AUTO;; //Accessorio corrente
				if(M_value_f==7.1) 		Vc.auxint=FLAG_SPRAY1_LIQUIDO;
				else if(M_value_f==7.2) Vc.auxint=FLAG_SPRAY2_LIQUIDO;
				else if(M_value_f==7.3) Vc.auxint=FLAG_SPRAY3_LIQUIDO;
				else if(M_value_f==7.4) Vc.auxint=FLAG_SPRAY4_LIQUIDO;
				Vc.auxint|=FLAG_SPRAY_SEMPRE_ATTIVI;
				Insert_Vector(M07_cooling1_on);
				break;

			case 8:			// M08 NEBULA 2 ON
				if(probe_flg) break;		// niente vettore se sono in tastatura
				Vc.auxint = FLAG_SPRAY_ARIA_AUTO;	//Accessorio corrente
				if(M_value_f==8.1) 		Vc.auxint=FLAG_SPRAY1_ARIA;
				else if(M_value_f==8.2) Vc.auxint=FLAG_SPRAY2_ARIA;
				else if(M_value_f==8.3) Vc.auxint=FLAG_SPRAY3_ARIA;
				else if(M_value_f==8.4) Vc.auxint=FLAG_SPRAY4_ARIA;
				Vc.auxint|=FLAG_SPRAY_SEMPRE_ATTIVI;
				Insert_Vector(M08_cooling2_on);
				break;

			case 9:			// M09 NEBULA 1 OFF
				Vc.auxint = FLAG_SPRAY_LIQUIDO_AUTO;	//Accessorio corrente
				if(M_value_f==9.1) 	 Vc.auxint=FLAG_SPRAY1_LIQUIDO;
				else if(M_value_f==9.2) Vc.auxint=FLAG_SPRAY2_LIQUIDO;
				else if(M_value_f==9.3) Vc.auxint=FLAG_SPRAY3_LIQUIDO;
				else if(M_value_f==9.4) Vc.auxint=FLAG_SPRAY4_LIQUIDO;
				Insert_Vector(M09_cooling1_off);
				break;


			case 10:		// M10 NEBULA 2 OFF
				Vc.auxint = FLAG_SPRAY_ARIA_AUTO;	//Accessorio corrente
				if(M_value_f==10.1) 		Vc.auxint=FLAG_SPRAY1_ARIA;
				else if(M_value_f==10.2) Vc.auxint=FLAG_SPRAY2_ARIA;
				else if(M_value_f==10.3) Vc.auxint=FLAG_SPRAY3_ARIA;
				else if(M_value_f==10.4) Vc.auxint=FLAG_SPRAY4_ARIA;
				Insert_Vector(M10_cooling2_off);
				break;
				
			case 13:
				if(probe_flg) break;
				
				//Carica un preset o lo reimposta
				if(function_iso & L_funct){
					E_preset = L_value;
					E_zpi = E_preset - zam;
					function_iso &= L_funct_clear;
				}
				else
					//Reimposta il preset	
					Reimposta_Preset_Utensile();
				
				break;
				
			case 14:
				//Carica il preset del tastatore
				if(M_value_f==14)
					E_preset = GetProbePreset();
				else if(M_value_f==14.1)
					E_preset = cage_Z;
				E_zpi = E_preset - zam;
				Epi_Update();
				break;
				
				
			case 15:
				//Seleziona il tastatore come dispositivo corrente: preset + offset
				//Carica il preset del tastatore
				if(M_value_f==15){
					E_preset = GetProbePreset();
					//Offset
					E_offset_X = probe_X;
					E_offset_Y = probe_Y;
				}
				else if(M_value_f==15.1){
					E_preset = cage_Z;
					//Offset
					E_offset_X = cage_X;
					E_offset_Y = cage_Y;
				}
				E_zpi = E_preset - zam;
				Epi_Update();
				break;
				
			//Diasincro, non supportata!
			case 20:
			case 21:
			case 22:
			case 23:
				goto get_error;
				
			case 30:
				if(M_value_f==30) //M30 disabilita velocità interpolate
					flag_velocita_interpolate = 0;
				else if(M_value_f==30.1){ //M30.1 disabilita check limiti aggiuntivi
					E_enableaAdditionalLimitsCheck = false;
					Insert_Vector(M30_1);
				}
				break;
				
			
			case 31:
				if(M_value_f==31)//M31 abilita velocità interpolate	
					flag_velocita_interpolate = 1;
				else if(M_value_f==31.1){ //M31.1 abilita check limiti aggiuntivi
					E_enableaAdditionalLimitsCheck = true;
					Insert_Vector(M31_1);
				}
				break;
				
			case 60:		// M60 OFF
				Insert_Vector(M60);
				break;


			case 61:		// M61 ON
				Insert_Vector(M61);
				break;

			case 62:		// M62
				Insert_Vector(M62);
				break;

			case 63:		// M63
				Insert_Vector(M63);
				break;

			case 64:		// M64
				Insert_Vector(M64);
				break;

			case 65:		// M65
				Insert_Vector(M65);
				break;

			case 70:		// M70 OFF
				Insert_Vector(M70);
				break;

			case 71:		// M71 ON
				Insert_Vector(M71);
				break;

			case 80:		// M80 OFF
				Insert_Vector(M80);
				break;

			case 81:		// M81 ON
				Insert_Vector(M81);
				break;

			case 90:		// M90 ATTESA INPUT ESTERNO	da 1 a 0
				Insert_Vector(M90_in_on_auxiliary);
				break;


			case 91:		// M91 ATTESA INPUT ESTERNO	da 0 a 1
				Insert_Vector(M91_in_off_auxiliary);
				break;

			case 95:
				if(M_value_f==95){
					// sincronismo asse B,C,W modificato ulteriormente
					if(function_iso & A_funct)
						Sinc_Pos_A(0,0);
					if(function_iso & B_funct)
						Sinc_Pos_B(0,0);
					if(function_iso & C_funct)
						Sinc_Pos_C(0,0);
					if(function_iso & W_funct)
						Sinc_Pos_W(0,0);
					if(function_iso & V_funct)
						Sinc_Pos_V(0,0);
					
				}
				else if(M_value_f==95.1)
					// Abilita sincroniscmo automatico asse A,B,C,V,W,U
					flag_M95 |= (function_iso & (A_funct|B_funct|C_funct|V_funct|W_funct));
			
				else if(M_value_f==95.2)
					// Disattiva sincroniscmo automatico asse A,B,C,V,W,U
					flag_M95 &= ~(function_iso & (A_funct|B_funct|C_funct|V_funct|W_funct));
			
				
				function_iso &= ~(A_funct|B_funct|C_funct|V_funct|W_funct);
				
				
				break;
				
			case 100://Gruppo dei comandi di trasformazione affine isoTrans1
				switch(M_value_x1000){
				case 100001:
					//M100.001 Disabilita e clear trasformazioni
					Matrix_Clear(&isoTrans1);
					Matrix_Enable(&isoTrans1,false);	
					break;
				case 100002:
					//M100.002 Disabilita trasformazioni senza clear
					Matrix_Enable(&isoTrans1,false);	
					break;
				case 100003:
					//M100.003 Abilita trasformazioni
					Matrix_Enable(&isoTrans1,true);	
					break;
					
				case 100101:{
					//M100.101 Traslazione XYZ su matrice
					double tX=0,tY=0,tZ=0;
					if(function_iso & X_funct)
						tX=X_value;
					if(function_iso & Y_funct)
						tY=Y_value;
					if(function_iso & Z_funct)
						tZ=Z_value;
						
					Matrix_Translate(&isoTrans1,tX,tY,tZ);
					Matrix_Enable(&isoTrans1,true);	
					break;}	
				case 100102:{
					//M100.102 Rotazione sul piano XY attorno al centro opzionale specificato da XY
					double cX=0,cY=0,angle_deg=0;
					V3 axis = V3_Create(0,0,1);
					
					if(function_iso & X_funct)
						cX=X_value;
					if(function_iso & Y_funct)
						cY=Y_value;
					if(function_iso & A_funct)
						angle_deg=A_value;
						
					Matrix_Translate(&isoTrans1,-cX,-cY,0);
					Matrix_Rotate(&isoTrans1,angle_deg,axis);
					Matrix_Translate(&isoTrans1,cX,cY,0);
					Matrix_Enable(&isoTrans1,true);	
					break;}	
				}
				break;
				
			case 120:
				//Invalida valori di tastatura indicizzati con P
				if(!(function_iso & P_funct)) goto get_error;
				if(P_value<0 || P_value>=MAX_TST_PUNTI){
					Fault = msg_punti_mappatura;
					goto set_error;
				}
				i = (int) P_value;
				TST[i].flag = 0;
				function_iso = 0;
				break;
				
			case 121:{
				//Allineamento da due punti di tastatura
				//PARAMETRI:
				//P indice TST primo punto (origine o posizione per correzione origine)
				//Q indice TST secondo punto (valutazione angolo o correzione angolo)
				//R flag opzionale, se specificato effettua offset origine relativa
				
				if((function_iso & P_funct)==0 || (function_iso & Q_funct)==0)
					goto get_error;
				if(P_value<0 || P_value>=MAX_TST_PUNTI || Q_value<0 || Q_value>=MAX_TST_PUNTI){
					Fault = msg_punti_mappatura;
					goto set_error;
				}
				int i1 = (int)P_value;
				int i2 = (int)Q_value;
				

				if((TST[i1].flag & FLG_TST_ESEGUITA)==0 || (TST[i2].flag & FLG_TST_ESEGUITA)==0){
					Msg_to_User(msg_posizione_non_definita,PERMANENT_VIEW,nro_riga_iso);
					goto set_error;
				}
				
				switch(M_value_x1000){
				case 121000:
				case 121100:{ //M121/121.1 PQ[AR] allineamento da due punti di tastatura
					//Codice originale per 121.1, nata storicamente dopo M121 per consentire correzione calcolata
					//a partire dalle quote relative dei fori. Teoricamente dalle modifiche effettuate il 13/01/2026
					//è compatibile con il comando M121 che diventano formalmente identici. Il codice originale
					//della M121 che lavorava con sole coordinate ASSOLUTE è stato commentato più in basso
					
					
					double delta_x = 0;
					double delta_y = 0;
					
					if(function_iso & R_funct){
						//Correzione relativa
						
						delta_x = TST[i1].pt_rel.x - TST[i1].pt_pos_iso.x;
						delta_y = TST[i1].pt_rel.y - TST[i1].pt_pos_iso.y;
						
						L_xpi += delta_x;
						L_ypi += delta_y;
					}
					else{
						//Setta posizione assoluta sul primo punto
						L_xpi = TST[i1].pt_prb.x;
						L_ypi = TST[i1].pt_prb.y;
					}
				
					E_xpi =	L_xpi +	E_xpo;
					E_ypi =	L_ypi +	E_ypo;

					//Angolo di rotazione determinato dalla differenza tra angolo misurato e teorico
					V2 v1 = {0};
					V2 v2 = {0};
					
					v1.x = TST[i2].pt_pos_iso.x-TST[i1].pt_pos_iso.x;
					v1.y = TST[i2].pt_pos_iso.y-TST[i1].pt_pos_iso.y;
						
					v2.x = TST[i2].pt_rel.x-TST[i1].pt_rel.x;
					v2.y = TST[i2].pt_rel.y-TST[i1].pt_rel.y;
				
					double a1 = atan2(v1.y,v1.x); if(a1<0) a1+=2*PI; //NB a1 == 0 per posizioni Yumi in cui pt_pos_iso è sempre == 0
					double a2 = atan2(v2.y,v2.x); if(a2<0) a2+=2*PI;
					Angolo_Rotazione = a2-a1;
					
					
					//Aggiunta il 04/03/2024
					//per consentire offset di 90° su rototraslazione provenienti da Yumi come \smp, in cui la posizione pt_pos_iso è sempre == 0
					if(function_iso & A_funct){
						Angolo_Rotazione+=Deg2Rad(A_value);
					}
					
					Coseno = cos(Angolo_Rotazione);
					Seno = sin(Angolo_Rotazione);
					
					centro_rotazione.x = 0;
					centro_rotazione.y = 0;
			
					ScalaX = 1;
					ScalaY = 1;
				
					if(function_iso & R_funct){
						//Se richiesto allineamento relativo imposta come centro di rotazione ISO la posizione ISO (teorica) del primo foro

						centro_rotazione.x = TST[i1].pt_pos_iso.x;
						centro_rotazione.y = TST[i1].pt_pos_iso.y;
						centro_rotazione.z = TST[i1].pt_pos_iso.z;
					}
					
					if(flag_debug){
						int j=snprintf(usb_buf,SIZEOF_USB_BUF,"\\M121.1: dx=%.3f dy=%.3f da=%.3f\r",
							delta_x,
							delta_y,
							Angolo_Rotazione*180.0/PI);
			
						Write_stringa(usb_buf,j);
					}
					//Rotazione attorno a centro specificato
					Flag_Rotazione = 2; //Allineamento da due punti di tastatura M121.1
					Epi_Update();
					break;}
					
				case 121200:{//M121.2 P<> Q<> X<> Y<> [A<>] rotazione da due punti di tastatura
					//Rotazione da due punti di tastatura
					//PQ = punti tastati
					//XY = centro di rotazione
					//A  = opzionale, angolo atteso, in assenza di questo l'angolo atteso è determinato dai punti di tastatura attesi (se presenti)
					
					
					//Segmento tra i due punti di tastatura/visione
					double dx = 0;
					double dy = 0;
					
					int ix=0;
					int iy=1;
					int iz=2;
				
					int sx = 1;
					int sy = 1;
					int sz = 1;
			
				
					//Utilizza parametri opzionali IJK per mappare in maniera non standard le coordinate dei punti
					//salvati sulla correzione da apportare, + o - valori in [1=x,2=y,3=z]
					//	I ==> rappresenta l'indice per il valore di X, J per Y, K per Z
					if(function_iso & I_funct){
						//Reindirizza coordinata sorgente per X
						ix = fabs(I_value)-1;
						sx = Sgn(I_value);
					}
					if(function_iso & J_funct){
						//Reindirizza coordinata sorgente per Y
						iy = fabs(J_value)-1;
						sy = Sgn(J_value);
					}
					if(function_iso & K_funct){
						//Reindirizza coordinata sorgente per Z
						iz = fabs(K_value)-1;
						sz = Sgn(K_value);
					}
				
					
					if(ix<0||ix>2||iy<0||iy>2||iz<0||iz>2)
						//Indice errato!
						goto get_error;
				
										
					#define PTR(a) (&a.x)
					
					dx = PTR(TST[i2].pt_rel)[ix]-PTR(TST[i1].pt_rel)[ix];
					dy = PTR(TST[i2].pt_rel)[iy]-PTR(TST[i1].pt_rel)[iy];
					
					
					V3 center = {0,0,0};
					V3 axis = {0,0,1};
					double expectedAngle = 0;
					
					//Angolo di rotazione
					double measuredAngle = atan2(dy,dx);					
					
										
					if(function_iso & X_funct) center.x = X_value;
					if(function_iso & Y_funct) center.y = Y_value;
					
					if(function_iso & A_funct) 
						//Angolo atteso specificato da parametro A
						expectedAngle = Deg2Rad(A_value);
					else{
						//Angolo atteso derivato dai due punti di tastatura/visione
						#define GetFlag(a) (((a)==0)?FLG_TST_POS_ISO_X:(((a)==1)?FLG_TST_POS_ISO_Y:FLG_TST_POS_ISO_Z))
							
						int flg = GetFlag(ix)|GetFlag(iy);
							
						if((TST[i1].flag & flg)!=flg || (TST[i2].flag & flg)!=flg){
							Msg_to_User(msg_posizione_non_definita,PERMANENT_VIEW,nro_riga_iso);
							goto set_error;
						}
						dx = PTR(TST[i2].pt_pos_iso)[ix]-PTR(TST[i1].pt_pos_iso)[ix];
						dy = PTR(TST[i2].pt_pos_iso)[iy]-PTR(TST[i1].pt_pos_iso)[iy];
	
						expectedAngle = atan2(dy,dx);	
					}
					double angle_deg = Rad2Deg(measuredAngle-expectedAngle);
						
					if(angle_deg!=0){
						Matrix_Translate(&isoTrans1,-center.x,-center.y,0);
						Matrix_Rotate(&isoTrans1,angle_deg,axis);
						Matrix_Translate(&isoTrans1,center.x,center.y,0);
						Matrix_Enable(&isoTrans1,true);	
					}
					
					if(flag_debug){
						int j=snprintf(usb_buf,SIZEOF_USB_BUF,"\\war=M121.2: expAng=%.3f mesAng=%.3f rotAng=%.3f\r",
							Rad2Deg(expectedAngle),
							Rad2Deg(measuredAngle),
							angle_deg);
			
						Write_stringa(usb_buf,j);
					}
					break;}
					
				case 121300:{ //M121.3
					//Rototraslazione da due punti di tastatura
					//PQ = punti tastati
					//XY = centro di rotazione
					//A  = opzionale, angolo atteso, in assenza di questo l'angolo atteso è determinato dai punti di tastatura attesi (se presenti)
					
					//Segmento tra i due punti di tastatura
					double dx = 0;
					double dy = 0;
					
					//Uniforma i tipi di dato per tastatura
					V3 pt_msr_iso1 = { 0 }, pt_exp_iso1 = { 0 };
					V3 pt_msr_iso2 = { 0 }, pt_exp_iso2 = { 0 };
					
					//Solo per visione valuta una rotazione di 180° se entrambe le feature risultano ruotate di 180°
					bool rotation180 = false;
					
					pt_msr_iso1.x = TST[i1].pt_rel.x; pt_msr_iso1.y = TST[i1].pt_rel.y;
					pt_msr_iso2.x = TST[i2].pt_rel.x; pt_msr_iso2.y = TST[i2].pt_rel.y;
					pt_exp_iso1.x = TST[i1].pt_pos_iso.x; pt_exp_iso1.y = TST[i1].pt_pos_iso.y;
					pt_exp_iso2.x = TST[i2].pt_pos_iso.x; pt_exp_iso2.y = TST[i2].pt_pos_iso.y;

					V3 delta = V3_CreateDifference(&pt_msr_iso2, &pt_msr_iso1);

					//Angolo di rotazione misurato
					double measuredAngle = V3_GetAngle(&delta);
					double expectedAngle = 0;
					V3 measuredCenter = { 0 };
					V3 expectedCenter = { 0 };
					V3 axis = { 0,0,1. };

					if (function_iso & (X_funct | Y_funct))
						//Centro di rotazione espresso direttamente nel comando
						V3_Create2(&expectedCenter, X_value, Y_value, 0);
					else
						//Centro di rotazione fissato nel punto medio tra i due punti attesi
						V3_Mean(&pt_exp_iso2,&pt_exp_iso2,&expectedCenter);

					//Calcola punto medio misurato
					V3_Mean(&pt_msr_iso2, &pt_msr_iso1, &measuredCenter);

					if (function_iso & A_funct)
						//Angolo atteso specificato direttamente da parametro A
						expectedAngle = Deg2Rad(A_value);
					else {
						//Angolo atteso derivato da angolo tra i due punti attesi
						delta = V3_CreateDifference(&pt_exp_iso2, &pt_exp_iso1);
						expectedAngle = V3_GetAngle(&delta);
					}
					double angle_deg = Rad2Deg(measuredAngle - expectedAngle);
					
					//Applica la extra rotazione di 180° se richiesto
					if(rotation180)
						angle_deg += M_PI;
					
					//Calcola rotazione attorno al centro
					if (angle_deg != 0) {
						Matrix_Translate(&isoTrans1, -expectedCenter.x, -expectedCenter.y, 0);
						Matrix_Rotate(&isoTrans1, angle_deg, axis);
						Matrix_Translate(&isoTrans1, expectedCenter.x, expectedCenter.y, 0);
						Matrix_Enable(&isoTrans1, true);
					}

					//Calcola traslazione dell'origine come differenza tra il centro misurato e il centro atteso
					V3 correction_recall;
					correction_recall.x = measuredCenter.x - expectedCenter.x;
					correction_recall.y = measuredCenter.y - expectedCenter.y;

					if (correction_recall.x) {
						L_xpi += correction_recall.x;
						E_xpi = L_xpi + E_xpo;
					}
					if (correction_recall.y) {
						L_ypi += correction_recall.y;
						E_ypi = L_ypi + E_ypo;
					}

					if (flag_debug) {
						int j = snprintf(usb_buf, SIZEOF_USB_BUF, "\\war=M121.3: R=%.3f° CorrXYZ=(%.3f;%.3f;%.3f)\r",
							angle_deg,
							correction_recall.x,
							correction_recall.y,
							correction_recall.z);

						Write_stringa(usb_buf, j);
					}

					if (correction_recall.x != 0 || correction_recall.y != 0)
						Epi_Update(); //M121.3

					break;}
					
				default:
					goto get_error;
				}

				break;}
			
				case 123:{	
				// aggiornamento pos. iniziali XYZ[+H] da tastatura in struttura TST: se indicato anche Z valuta la
				// presenza di H che viene sommato al valore di Z.
				// Valori IJK facoltativi in [-3,-2,-1,1,2,3] consentono di rimappare le coordinate della tastatura, caricando ad esempio
				// il valore di Z su Y, ecc.
				// Valori ABC opzionali vengono moltiplicati rispettivamente ai valori XYZ come ultima operazione prima della modifica dell'origine
									
				//Se non viene specificato alcun asse ==> li considera tutti
				bool all_axes = (function_iso & (X_funct|Y_funct|Z_funct))==0;
				bool modalita_due_punti = false;
				int ip2 = 0;
				V3 correzione = {0};
					
				if(!(function_iso & P_funct)) goto get_error;
				if(P_value<0 || P_value>=MAX_TST_PUNTI){
					Fault = msg_punti_mappatura;
					goto set_error;
				}
				
				
				//Verifica la presenza del secondo punto, opzionale
				if(function_iso & Q_funct){
					modalita_due_punti=true;
					if(Q_value<0 || Q_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
				}
				
				
				i = (int) P_value;
				if((TST[i].flag & FLG_TST_ESEGUITA)==0 && M_value_f!=123.2){ //Consente tastatura non eseguita con M123.2
					Msg_to_User(msg_posizione_non_definita,PERMANENT_VIEW,nro_riga_iso);
					goto set_error;
				}
				
				if(modalita_due_punti){
					ip2 = (int) Q_value;
					if((TST[ip2].flag & FLG_TST_ESEGUITA)==0 && M_value_f!=123.2){ //Consente tastatura non eseguita con M123.2
						Msg_to_User(msg_posizione_non_definita,PERMANENT_VIEW,nro_riga_iso);
						goto set_error;
					}
				}
				
				
				int ix=0;
				int iy=1;
				int iz=2;
				
				int sx = 1;
				int sy = 1;
				int sz = 1;
				
				float fx = 1;
				float fy = 1;
				float fz = 1;
				
				switch(M_value_x1000){
				case 123000:
					//Non usano modificatori
					break;
				default:
					//Utilizza parametri opzionali IJK per mappare in maniera non standard le coordinate dei punti
					//salvati sulla correzione da apportare, + o - valori in [1=x,2=y,3=z]
					//	I ==> rappresenta l'indice per il valore di X, J per Y, K per Z
					if(function_iso & I_funct){
						//Reindirizza coordinata sorgente per X
						ix = fabs(I_value)-1;
						sx = Sgn(I_value);
					}
					if(function_iso & J_funct){
						//Reindirizza coordinata sorgente per Y
						iy = fabs(J_value)-1;
						sy = Sgn(J_value);
					}
					if(function_iso & K_funct){
						//Reindirizza coordinata sorgente per Z
						iz = fabs(K_value)-1;
						sz = Sgn(K_value);
					}
					
					
					//Fattori moltiplicativi opzionali
					if(function_iso_value & A_funct)
						fx = A_value;
					if(function_iso_value & B_funct)
						fy = B_value;
					if(function_iso_value & C_funct)
						fz = C_value;
					break;
				}
					
				if(ix<0||ix>2||iy<0||iy>2||iz<0||iz>2)
					//Indice errato!
					goto get_error;
				
										
				float *pt_prb = &(TST[i].pt_prb.x);
				float *pt_rel = &(TST[i].pt_rel.x);
				float *pt_pos_iso = &(TST[i].pt_pos_iso.x);
				
				switch(M_value_x1000){
				case 123000:{
					//M123: imposta valori assoluti o relativi se valori XYZ specificati!					
					
					V3 pt_rif = {0};
					//Acquisisce il dato di riferimento, se definito

					if(modalita_due_punti){
					
						float *pt2_prb = &(TST[ip2].pt_prb.x);
						float *pt2_rel = &(TST[ip2].pt_rel.x);
						float *pt2_pos_iso = &(TST[ip2].pt_pos_iso.x);
					
						if((function_iso & X_funct)!=0 || all_axes){
							if(function_iso_value & X_funct)
								pt_rif.x = pt2_rel[ix];
							else
								pt_rif.x = pt2_prb[ix];
						}
						if((function_iso & Y_funct)!=0 || all_axes){
							if(function_iso_value & Y_funct)
								pt_rif.y = pt2_rel[iy];
							else
								pt_rif.y = pt2_prb[iy];
						}
						if((function_iso & Z_funct)!=0 || all_axes){
							if(function_iso_value & Z_funct)
								pt_rif.z = pt2_rel[iz];
							else
								pt_rif.z = pt2_prb[iz];
						}
					}
				
					//Calcola la correzione
					if((function_iso & X_funct)!=0 || all_axes){
						if(function_iso_value & X_funct)
							correzione.x = (sx*(pt_rel[ix]-pt_rif.x)-X_value)*fx;
						else
							correzione.x = sx*(pt_prb[ix]-pt_rif.x)*fx;
					}
					if((function_iso & Y_funct)!=0 || all_axes){
						if(function_iso_value & Y_funct)
							correzione.y = (sy*(pt_rel[iy]-pt_rif.y)-Y_value)*fy;
						else
							correzione.y = sy*(pt_prb[iy]-pt_rif.y)*fy;
					}
					if((function_iso & Z_funct)!=0 || all_axes){
						if(function_iso_value & Z_funct)
							correzione.z = (sz*(pt_rel[iz]-pt_rif.z)-Z_value)*fz;
						else
							correzione.z = sz*(pt_prb[iz]-pt_rif.z)*fz;
					}

					//Altrimenti la correzione va applicata all'origine
					if((function_iso & X_funct)!=0 || all_axes){
						if(modalita_due_punti ||(function_iso_value & X_funct))
							L_xpi += correzione.x;
						else
							L_xpi = correzione.x;
							
						E_xpi =	L_xpi +	E_xpo;
					}
					if((function_iso & Y_funct)!=0 || all_axes){
						if(modalita_due_punti || (function_iso_value & Y_funct))
							L_ypi += correzione.y;
						else
							L_ypi = correzione.y;
							
						E_ypi =	L_ypi +	E_ypo;
					}
					if((function_iso & Z_funct)!=0 || all_axes) {
						if(modalita_due_punti || (function_iso_value & Z_funct))
							zam += correzione.z;
						else
							zam = correzione.z;
							
						if(function_iso & H_funct)
							zam += H_value;
						E_zpi = E_preset - zam;
					}
					Epi_Update(); 
					break;}
				case 123100:{
					//M123.1: imposta valori relativi. Somma all'origine corrente il dato ottenuto dal punto di tastatura.
					//NB: 	funzione nata per consentire la modifica della posizione di lavorazioni a partire da misure effettuare dalla visione YUMI!
					//		viene impostato da commander attraverso \smp un pseudo punto di tastatura, richiamato con M123.1 come offset.
					//		Il valore di pt_pos_iso viene impostato a 0 da \smp in modo da utilizzare il dato pt_rel specificato dallo stesso comando,
					//		Nel caso invece di punto proveniente da tastatura G12x XYZ IJK, la differenza con pt_pos_iso (settati dai parametri IJK del comando 
					//		G12x) consente di effettuare una correzione relativa senza dover specificare le coordinate teoriche sul comando M132.1!
			
					
					V3 pt_rif = {0};
					//Acquisisce il dato di riferimento, se definito

					if(modalita_due_punti){
						float *pt2_rel = &(TST[ip2].pt_rel.x);
						float *pt2_pos_iso = &(TST[ip2].pt_pos_iso.x);
					
						if((function_iso & X_funct)!=0 || all_axes)
							pt_rif.x = sx*pt2_rel[ix]-pt2_pos_iso[ix];
						if((function_iso & Y_funct)!=0 || all_axes)
							pt_rif.y = sy*pt2_rel[iy]-pt2_pos_iso[iy];
						if((function_iso & Z_funct)!=0 || all_axes)
							pt_rif.z = sz*pt2_rel[iz]-pt2_pos_iso[iz];
						
					}
										
					if((function_iso & X_funct)!=0 || all_axes)
						correzione.x = (sx*pt_rel[ix]-pt_pos_iso[ix] - pt_rif.x)*fx;
					if((function_iso & Y_funct)!=0 || all_axes)
						correzione.y = (sy*pt_rel[iy]-pt_pos_iso[iy] - pt_rif.y)*fy;
					if((function_iso & Z_funct)!=0 || all_axes)
						correzione.z = (sz*pt_rel[iz]-pt_pos_iso[iz] - pt_rif.z)*fz;
						
					
					//La correzione va applicata all'origine
					if((function_iso & X_funct)!=0 || all_axes){
						L_xpi += correzione.x;
						E_xpi =	L_xpi +	E_xpo;
					}
					if((function_iso & Y_funct)!=0 || all_axes){
						L_ypi +=  correzione.y;
						E_ypi =	L_ypi +	E_ypo;
					}
					if((function_iso & Z_funct)!=0 || all_axes) {
						zam += correzione.z;
						if(function_iso & H_funct)
							zam += H_value;
						E_zpi = E_preset - zam;
					}
					Epi_Update();
					break;
				}
				case 123200:{
					//M123.2: verifca valori tastati con i valori specificati e la tolleranza indicata dal parametro D
					if(!(function_iso & D_funct)) goto get_error;
					float tolerance = D_value;
					
					if(TST[i].flag & FLG_TST_ESEGUITA){

						VETTORE_MEASURE_POINTS *v = (VETTORE_MEASURE_POINTS*)&Vc;
						v->axis_flag = function_iso & (X_funct|Y_funct|Z_funct|R_funct);
						
						v->measured_pt1.x = sx*pt_rel[ix];
						v->measured_pt1.y = sy*pt_rel[iy];
						v->measured_pt1.z = sz*pt_rel[iz];
						
						v->expected_pt1.x = (function_iso & X_funct)?X_value:0;
						v->expected_pt1.y = (function_iso & Y_funct)?Y_value:0;
						v->expected_pt1.z = (function_iso & Z_funct)?Z_value:0;
						
						//Dove implementato passa il raggio
						v->expected_radius = R_value;
						v->measured_radius = TST[i].radius;
						
						v->tolerance = tolerance;
						v->fault_type = FLT_FAULT; //Fault di default
						v->probe_id1 = i;
						
						v->user_type = 0;
						if(function_iso_value & T_funct)
							v->user_type = T_value;
							
						if(function_iso_value & W_funct)
							v->fault_type = W_value;
						
						Insert_Vector(M123_2);
						
					}
					else if(flag_debug)
						WriteHostMessage("\\war=M123.2 inspection skipped: probing data not valid\r");
					
					break;
				}			
				case 123300:{
					//M123.3: imposta correzione relativa dell'origine a partire dalla trasformazizone lineare delle coordinate di un punto di tastatura
					//NB: 	funzione nata per consentire la modifica della posizione di lavorazioni a partire da misure effettuare dalla visione TRS 10X!
					//		viene impostato da commander attraverso \smp un pseudo punto di tastatura, richiamato con M123.3 XY ABCDEF. ABCD... specificano
					//		la matrice di trasformazione da applicare alla tastatura
			

					//Definisce la matrice
					double m00 = 1, m01 = 0, m02 = 0;
					double m10 = 0, m11 = 1, m12 = 0;
					double m20 = 0, m21 = 0, m22 = 1;
					
					//Legge i valori della matrice dalla riga iso
					if(function_iso & A_funct) m00 = A_value; if(function_iso & B_funct) m01 = B_value; if(function_iso & C_funct) m02 = C_value;
					if(function_iso & D_funct) m10 = D_value; if(function_iso & E_funct) m11 = E_value; if(function_iso & F_funct) m12 = F_value;
					if(function_iso & I_funct) m20 = I_value; if(function_iso & J_funct) m21 = J_value; if(function_iso & K_funct) m22 = K_value;
					
					
					//Moltiplica la matrice per la correzione derivante dalla tastatura
					V3 corr = {0};
					
					corr.x = m00 * (TST[i].pt_rel.x-TST[i].pt_pos_iso.x) + m01 * (TST[i].pt_rel.y-TST[i].pt_pos_iso.y) + m02 * (TST[i].pt_rel.z-TST[i].pt_pos_iso.z);
					corr.y = m10 * (TST[i].pt_rel.x-TST[i].pt_pos_iso.x) + m11 * (TST[i].pt_rel.y-TST[i].pt_pos_iso.y) + m12 * (TST[i].pt_rel.z-TST[i].pt_pos_iso.z);
					corr.z = m20 * (TST[i].pt_rel.x-TST[i].pt_pos_iso.x) + m21 * (TST[i].pt_rel.y-TST[i].pt_pos_iso.y) + m22 * (TST[i].pt_rel.z-TST[i].pt_pos_iso.z);
					
					if(function_iso & X_funct){
						L_xpi += corr.x;
						E_xpi =	L_xpi +	E_xpo;
					}
					if(function_iso & Y_funct){
						L_ypi +=  corr.y;
						E_ypi =	L_ypi +	E_ypo;
					}
					if(function_iso & Z_funct){
						zam += corr.z;
						if(function_iso & H_funct)
							zam += H_value;
						E_zpi = E_preset - zam;
					}


					Epi_Update();
					break;
				}	
				case 123400:{
					//M123.4 XYP: funzione di convenienza creata per la macchine TRS 10 assi, applica correzione XY derivante da offset acquisiti da visione
					//opportunamente rototraslati rispetto agli assi di rotazione BW o CU, in base alla posizione corrente di A (identifica la morsa interna
					//automaticamente
					goto get_error;
				}
				case 123500:{
					//M123.5 Traslazione su calcolo centro cilindro/foro da 3 punti di tastatura
					//M123.5 PQR [XY]
					//PQR: indici dei tre punti di tastatura
					//XY: etitchette o valori opzionali per la traslazione. Se usati come etichette effettua traslazione considerando la 
					//	  differenza tra il centro misurato e il centro teorico definito dai 3 punti attesi; se usati come valori, specificano
					//	  la posizione del centro atteso e vengono sottratti alla posizione misurata
					
					
					int i1 = (int) P_value;
					int i2 = (int) Q_value;
					int i3 = (int) R_value;
					
					if((TST[i1].flag & FLG_TST_ESEGUITA)==0 ||
						(TST[i2].flag & FLG_TST_ESEGUITA)==0 ||
						(TST[i3].flag & FLG_TST_ESEGUITA)==0){
							
						Msg_to_User(msg_posizione_non_definita,PERMANENT_VIEW,nro_riga_iso);
						goto set_error;
					}
				
					
					V3 expectedCenter = V3_Create(X_value,Y_value, 0);
					Circle3 circle;
					
					//Acquisisce il dato di riferimento, se definito

					if((function_iso_value & (X_funct|Y_funct)) == 0){
						//Valori di riferimento acquisiti da centro della circonferenza teorica
						if(!Circle3_Create3Point2(
							&circle,
							TST[i1].pt_pos_iso.x,
							TST[i1].pt_pos_iso.y,
							0,
							TST[i2].pt_pos_iso.x,
							TST[i2].pt_pos_iso.y,
							0,
							TST[i3].pt_pos_iso.x,
							TST[i3].pt_pos_iso.y,
							0))
							goto get_error;
							
							
						
						expectedCenter = circle.centro;
					}
					
					if(!Circle3_Create3Point2(
						&circle,
						TST[i1].pt_rel.x,
						TST[i1].pt_rel.y,
						0,
						TST[i2].pt_rel.x,
						TST[i2].pt_rel.y,
						0,
						TST[i3].pt_rel.x,
						TST[i3].pt_rel.y,
						0))
						goto get_error;

					V3 measuredCenter = circle.centro;
					
					V3 traslation = V3_CreateDifference(&measuredCenter,&expectedCenter);
						
					//In questo caso sx e fx fanno esattamente la stessa cosa... li mantengo
					//entrambi per tenere la stessa convenzione				
					if((function_iso & X_funct)!=0 || all_axes)
						correzione.x = sx*fx*(&traslation.x)[ix];
					if((function_iso & Y_funct)!=0 || all_axes)
						correzione.y = sx*fx*(&traslation.x)[iy];
					if((function_iso & Z_funct)!=0 || all_axes)
						correzione.z = sx*fx*(&traslation.x)[iz];
						
					
					//La correzione va applicata all'origine
					if((function_iso & X_funct)!=0 || all_axes){
						L_xpi += correzione.x;
						E_xpi =	L_xpi +	E_xpo;
					}
					if((function_iso & Y_funct)!=0 || all_axes){
						L_ypi +=  correzione.y;
						E_ypi =	L_ypi +	E_ypo;
					}
					if((function_iso & Z_funct)!=0 || all_axes) {
						zam += correzione.z;
						if(function_iso & H_funct)
							zam += H_value;
						E_zpi = E_preset - zam;
					}
					Epi_Update();
					break;
	
				}
				default:
					if(!(cka & cka_iso)){
						SetFault(msg_cmd_iso_sconosciuto,nro_riga_iso);
						goto set_error;
					}
					function_iso = 0;
					break;
				}
				break;}
				
			case 124:{
				// aggiornamento pos. iniziali XY da media di due tastature in struttura TST
				if(!(function_iso & P_funct) || !(function_iso & Q_funct)) goto get_error;
				if(P_value<0 || P_value>=MAX_TST_PUNTI || Q_value<0 || Q_value>=MAX_TST_PUNTI){
					Fault = msg_punti_mappatura;
					goto set_error;
				}
				int i = (int) P_value;
				int j = (int) Q_value;
				
				if(((TST[i].flag & FLG_TST_ESEGUITA)==0 || (TST[j].flag & FLG_TST_ESEGUITA)==0) && M_value_f!=124.2){
					SetFault(msg_posizione_non_definita,nro_riga_iso);
					goto set_error;
				}
				
				int ix=0;
				int iy=1;
				int iz=2;
				
				
				//Utilizza parametri opzionali IJK per mappare in maniera non standard le coordinate dei punti
				//salvati sulla correzione da apportare, + o - valori in [1=x,2=y,3=z]
				//	I ==> rappresenta l'indice per il valore di X, J per Y, K per Z
				if(function_iso & I_funct){
					//Reindirizza coordinata sorgente per X
					ix = fabs(I_value)-1;
				}
				if(function_iso & J_funct){
					//Reindirizza coordinata sorgente per Y
					iy = fabs(J_value)-1;

				}
				if(function_iso & K_funct){
					//Reindirizza coordinata sorgente per Z
					iz = fabs(K_value)-1;
				}
					
				if(ix<0||ix>2||iy<0||iy>2||iz<0||iz>2)
					//Indice errato!
					goto get_error;
				
				float fx = 1;
				float fy = 1;
				float fz = 1;
				
				float *pt_prb1 = &(TST[i].pt_prb.x);
				float *pt_rel1 = &(TST[i].pt_rel.x);

				
				float *pt_prb2 = &(TST[j].pt_prb.x);
				float *pt_rel2 = &(TST[j].pt_rel.x);
				
				//Fattori moltiplicativi opzionali
				if(function_iso_value & A_funct)
					fx = A_value;
				if(function_iso_value & B_funct)
					fy = B_value;
				if(function_iso_value & C_funct)
					fz = C_value;
					
				if(M_value_f==124){
					// aggiornamento pos. iniziali XY da media di due tastature in struttura TST
					if(function_iso & X_funct){
						if(function_iso_value & X_funct)
							L_xpi += ((pt_rel1[ix]+pt_rel2[ix])/2-X_value)*fx;
						else
							L_xpi = ((pt_prb1[ix]+pt_prb2[ix])/2)*fx;
							
						E_xpi =	L_xpi +	E_xpo;
					}		 
					if(function_iso & Y_funct){
						if(function_iso_value & Y_funct)
							L_ypi += ((pt_rel1[iy]+pt_rel2[iy])/2-Y_value)*fy;
						else
							L_ypi = ((pt_prb1[iy]+pt_prb2[iy])/2)*fy;
							
						E_ypi =	L_ypi +	E_ypo; 		
					}
					if(function_iso & Z_funct){
						if(function_iso_value & Z_funct)
							zam += ((pt_rel1[iz]+pt_rel2[iz])/2-Z_value)*fz;
						else
							zam = ((pt_prb1[iz]+pt_prb2[iz])/2)*fz;
							
						if(function_iso & H_funct)
							zam += H_value;
							
						E_zpi = E_preset - zam;
					}
					Epi_Update();	//M124	
				}
				else if(M_value_f==124.1){ //Verifica angolo da tastatura
					
					//M124.1: confonta l'angolo tra i punti tastati con il valore specificato L e la tolleranza indicata dal parametro D
					
					if(!(function_iso & D_funct)) goto get_error;
					if(!(function_iso & L_funct)) goto get_error;
					
					
					if((TST[i].flag & FLG_TST_ESEGUITA)!=0 && (TST[j].flag & FLG_TST_ESEGUITA)!=0){

						VETTORE_MEASURE_POINTS *v = (VETTORE_MEASURE_POINTS*)&Vc;
						
						//Indicare il piano di analisi dell'angolo: XY, XZ o YZ. Non indicare equivale a indicare XY
						v->axis_flag = (function_iso & (X_funct|Y_funct|Z_funct));
						
						if(v->axis_flag == 0) v->axis_flag = X_funct|Y_funct;

						if(v->axis_flag == X_funct || v->axis_flag == Y_funct || v->axis_flag == Z_funct || v->axis_flag == (X_funct|Y_funct|Z_funct))
							goto get_error;
													
						v->measured_pt1.x = fx*pt_prb1[ix];
						v->measured_pt1.y = fy*pt_prb1[iy];
						v->measured_pt1.z = fz*pt_prb1[iz];
						
						v->measured_pt2.x = fx*pt_prb2[ix];
						v->measured_pt2.y = fy*pt_prb2[iy];
						v->measured_pt2.z = fz*pt_prb2[iz];
						
						//Di default considera l'angolo del vettore nel piano XY
						double dx = 0;
						double dy = 0;
						double sign = 1;
					
						if(v->axis_flag == (X_funct|Y_funct)){
							//Angolo nel piano XY
							dx = v->measured_pt2.x - v->measured_pt1.x;
							dy = v->measured_pt2.y - v->measured_pt1.y;
							if(X_value<0 || Y_value<0) sign = -1;
						}
						else if(v->axis_flag == (X_funct|Z_funct)){
							//Angolo nel piano XZ
							dx = v->measured_pt2.x - v->measured_pt1.x;
							dy = v->measured_pt2.z - v->measured_pt1.z;
							if(X_value<0 || Z_value<0) sign = -1;
						}
						else{
							//Angolo nel piano YZ
							dx = v->measured_pt2.y - v->measured_pt1.y;
							dy = v->measured_pt2.z - v->measured_pt1.z;
							if(Y_value<0 || Z_value<0) sign = -1;
						}
						
						v->measured_angle = sign * Rad2Deg(atan2(dy,dx));
						v->expected_angle = fabs(L_value);
						v->tolerance = fabs(D_value);
						
						v->fault_type = FLT_FAULT; //Fault di default
						v->probe_id1 = i;
						v->probe_id2 = j;
						
						v->user_type = 0;
						if(function_iso_value & T_funct)
							v->user_type = T_value;
						
						if(function_iso_value & W_funct)
							v->fault_type = W_value;
						
						Insert_Vector(M124_1);
					}
					else if(flag_debug)
						WriteHostMessage("\\war=M124.1 inspection skipped: probing data not valid\r");
					
				}
				else if(M_value_f==124.2){
					//M124.2: confonta la distanza tra due punti tastati con il valore specificato L e la tolleranza indicata dal parametro D
					
					if(!(function_iso & D_funct)) goto get_error;
					if(!(function_iso & L_funct)) goto get_error;
					
					
					if((TST[i].flag & FLG_TST_ESEGUITA)!=0 && (TST[j].flag & FLG_TST_ESEGUITA)!=0){

						VETTORE_MEASURE_POINTS *v = (VETTORE_MEASURE_POINTS*)&Vc;
						
						//Non indicare XYZ equivale a indicarli tutti
						v->axis_flag = (function_iso & (X_funct|Y_funct|Z_funct));
						if(v->axis_flag == 0) v->axis_flag = X_funct|Y_funct|Z_funct;
						
						v->measured_pt1.x = fx*pt_prb1[ix];
						v->measured_pt1.y = fy*pt_prb1[iy];
						v->measured_pt1.z = fz*pt_prb1[iz];
						
						v->measured_pt2.x = fx*pt_prb2[ix];
						v->measured_pt2.y = fy*pt_prb2[iy];
						v->measured_pt2.z = fz*pt_prb2[iz];
						
						v->expected_pt1.x = (function_iso & X_funct)?X_value:0;
						v->expected_pt1.y = (function_iso & Y_funct)?Y_value:0;
						v->expected_pt1.z = (function_iso & Z_funct)?Z_value:0;
						
						v->expected_distance = fabs(L_value);
						v->tolerance = fabs(D_value);
						
						v->fault_type = FLT_FAULT; //Fault di default
						v->probe_id1 = i;
						v->probe_id2 = j;
						
						v->user_type = 0;
						if(function_iso_value & T_funct)
							v->user_type = T_value;
						
						if(function_iso_value & W_funct)
							v->fault_type = W_value;
						
						Insert_Vector(M124_2);
					}
					else if(flag_debug)
						WriteHostMessage("\\war=M124.2 inspection skipped: probing data not valid\r");
				}
				else if(!(cka & cka_iso)){
					SetFault(msg_cmd_iso_sconosciuto,nro_riga_iso);
					goto set_error;
				}
				
				
				function_iso = 0;
				break;}
				
			case 125:{	//Piano inclinato per 2 o 3 punti della struttura TST
			
				/*Calcolo piano inclinato per due punti allineati a X o Y, oppure tre punti non allineati. I punti sono ricavati dalla struttura TST.
				  Per poter calcolare correttamente il piano inclinato i punti di TST devono essere salvati con posizioni XY in coordinate macchina (assolute) e
				  posizione Z relativa al piano 0.
				  Il piano viene quindi elaborato come correzione rispetto la ZAM ==> il valore della ZAM durante la tastatura non ha influenza sul valore Z dei
				  punti. Analogamente variare la ZAM prima della chiamata a M125 no ha effetto in quanto compensata dalla variazione della quota del piano.
				  L'unico modo per variare la quota di correzione è applicare variazione alla ZAM DOPO il richiamo del piano inclinato!
				*/
				if(!(function_iso & P_funct) || !(function_iso & Q_funct)) goto get_error;
				
				if(P_value<0 || P_value>=MAX_TST_PUNTI || Q_value<0 || Q_value>=MAX_TST_PUNTI || (function_iso & R_funct) && (R_value<0 || R_value>=MAX_TST_PUNTI)){
					Fault = msg_punti_mappatura;
					goto set_error;
				}
				
				int a = (int) P_value;
				int b = (int) Q_value;
				int c = (int) R_value;
				
				if((TST[a].flag & FLG_TST_ESEGUITA)==0 || (TST[b].flag & FLG_TST_ESEGUITA)==0 || ((function_iso & R_funct)!=0  && (TST[c].flag & FLG_TST_ESEGUITA)==0)){
					SetFault(msg_posizione_non_definita,nro_riga_iso);
					goto set_error;
				}
				
			
				float xa = TST[a].pt_prb.x;
				float xb = TST[b].pt_prb.x;
				float xc = 0;
				
				float ya = TST[a].pt_prb.y;
				float yb = TST[b].pt_prb.y;
				float yc = 0;
				
				float za = TST[a].pt_prb.z - zam;
				float zb = TST[b].pt_prb.z - zam;
				float zc = 0;
				
			
				//Determina i coefficienti del piano: determina la normale al piano tramite il
				//prodotto vettoriale dei vettori ABxAC, quindi applica al punto A per determinare
				//la costante D
				
				if((function_iso & R_funct)==0){
					//Piano per due punti: definisce il terzo punto C come estremo di un segmento AC ortogonale ad AB e di pari lunghezza, avente la stessa z di A
					//Se Vc = C-A = Ort(B-A) = (-(B.y-A.y);B.x-A.x) ) (A.y-B.y;B.x-A.x) ==> A+Vc = (A.x+A.y-B.y;A.y+B.x-A.x)
					xc = xa+ya-yb; 	//A.x + Vc.x
					yc = ya+xb-xa;	//A.y + Vc.y
					zc = za;

				}
				else{
					//Piano per tre punti
					xc = TST[c].pt_prb.x;
					yc = TST[c].pt_prb.y;
					zc = TST[c].pt_prb.z - zam;
				}
				
				if(function_iso_value & Z_funct){
					za -= Z_value;
					zb -= Z_value;
					zc -= Z_value;
				}
				
				
				if(function_iso_value & (X_funct|Y_funct)){
					//Viene specificata una nuova posizione del punto P. 
					//Questo consente di richiamare il piano rispetto ad un punto differente
					//dal quale è stato misurato (vedi caso F35 dove la tastature e lavorazione sono
					//fatte ad angoli AB differenti per questioni di tallonamento)
					double deltaX = 0;
					double deltaY = 0;
					if(function_iso_value & X_funct) deltaX = (L_xpi + X_value)-xa;
					if(function_iso_value & Y_funct) deltaY = (L_ypi + Y_value)-ya;
						
					xa+=deltaX;
					xb+=deltaX;
					xc+=deltaX;
					
					ya+=deltaY;
					yb+=deltaY;
					yc+=deltaY;
				}
				
				if(function_iso_value & (A_funct|B_funct)){
					//Viene specificata una nuova posizione del punto P. 
					//Questo consente di richiamare il piano rispetto ad un punto differente
					//dal quale è stato misurato (vedi caso F35 dove la tastature e lavorazione sono
					//fatte ad angoli AB differenti per questioni di tallonamento)
					double fx = 1;
					double fy = 1;

					//Fattori moltiplicativi opzionali
					if(function_iso_value & A_funct)
						fx = A_value;
					if(function_iso_value & B_funct)
						fy = B_value;

					xa = ((xa-L_xpi)*fx)+L_xpi;
					xb = ((xb-L_xpi)*fx)+L_xpi;
					xc = ((xc-L_xpi)*fx)+L_xpi;
					
					ya = ((ya-L_ypi)*fy)+L_ypi;
					yb = ((yb-L_ypi)*fy)+L_ypi;
					yc = ((yc-L_ypi)*fy)+L_ypi;
				}
				
				
				coeff_A = (yb-ya)*(zc-za)-(yc-ya)*(zb-za);
				coeff_B = (xc-xa)*(zb-za)-(xb-xa)*(zc-za);
				coeff_C = (xb-xa)*(yc-ya)-(xc-xa)*(yb-ya);
				coeff_D = -xa*coeff_A-ya*coeff_B-za*coeff_C;
				
				flag_piano_inclinato = 1;
				function_iso = 0;			
				break;}
				
			case 126:
				flag_piano_inclinato = 0;
				function_iso = 0;
				break;
				
			case 127:
				//Annulla ZAM
				zam = 0;
				E_zpi = E_preset-zam;
				function_iso = 0;
				Epi_Update();
				break;
				
			case 180:
				//Controllo integrità utensile
				if(!(function_iso & D_funct) || ((cnt_req_controllo_integrita+1) % (int)D_value)==0){
					
					VETTORE_M180 *v = (VETTORE_M180*)&Vc;
					
					v->function_iso = function_iso;
					v->torretta = T_value;
					
					//Al controllo integrità cambierà utensile
					if(function_iso & T_funct)
						E_nuc = T_value;
						
					//Predispone controllo integrità utensile	
					Insert_Vector(M180_controllo_integrita);
					
					SetPosAbs(Ax,xsp);
					SetPosAbs(Ay,ysp);
					SetPosAbs(Az,0);				
				}
				break;
				
			case 181:
				cnt_req_controllo_integrita++;
				break;
				
			case 199:		//Segnalazione a software in esecuzione
				Vc.auxint = 0;
				if(function_iso & D_funct) Vc.auxint=(int)D_value;
				Insert_Vector(M199);
				break;
				
			// Gruppo sottoprogrammi M200 oppure M200.x
			case 200: 
			case 201:
			case 202:
			case 203:
			case 204:{
				i = M_value-200;
				if(M_value==200) i+= (int)((M_value_f-200)*10+0.5);
				
				if(i<0||i>9)i=0;
				
				VETTORE_M200 *v200 = (VETTORE_M200 *)&Vc;

				v200->stop_elab_iso = false;
				v200->data.function = function_iso;
				v200->data.X_value = X_value;
				v200->data.Y_value = Y_value;
				v200->data.Z_value = Z_value;
				v200->data.A_value = A_value;
				v200->data.B_value = B_value;
				v200->data.C_value = C_value;
				v200->data.V_value = V_value;
				v200->data.W_value = W_value;
				v200->data.U_value = U_value;
				v200->data.S_value = S_value;
				v200->data.F_value = F_value;
				v200->data.M_value = M_value_f;
				v200->data.T_value = T_value_f;
				v200->data.I_value = I_value;
				v200->data.J_value = J_value;
				v200->data.K_value = K_value;
				v200->data.D_value = D_value;
				v200->data.H_value = H_value;
				v200->data.P_value = P_value;
				v200->data.R_value = R_value;
				v200->data.Q_value = Q_value;
				v200->data.L_value = L_value;
				
				//Usa S per bloccare elab iso, ma solo per programmi non bloccanti
				if((function_iso & S_funct) && !(function_iso & R_funct)){
					StopElaborazioneIso();
					v200->stop_elab_iso = true;
				}

				Subprogram_M200_GetAbs(M_ISO_M200+i,&v200->data);
				Insert_Vector(M200+i);
				break;}	
				
				

// --- CAMBIO ANELLI -----------------------------------------------


			case 205:		// M205 CAMBIO ANELLI
				if(acs & Cambio_anelli) {
					Insert_Vector(M205_Cambio_anelli);
					Cambio_Anelli_Sequence_GetAbs(M_SCARICO_ANELLO);
					Cambio_Anelli_Sequence_GetAbs(M_DEPOSITO_ANELLO);
					Cambio_Anelli_Sequence_GetAbs(M_PRELIEVO_ANELLO);
					Cambio_Anelli_Sequence_GetAbs(M_CARICO_ANELLO);
				}
				else SetFault(msg_no_dispositivo,nro_riga_iso);
				break;


//			case 206:		// M206 GIRA TUBO AVANTI
//			case 207:		// M206 GIRA TUBO INDIETRO


			case 208:		// M208 CARICA LASTRA TRASCINAMENTO Y
				if(acs & Carica_lastra) {
					if(!(function_iso & Y_funct)) goto get_error;
					function_iso &=	Y_funct_clear;
					Vc.auxfloat = Y_value;
					Insert_Vector(M208_Carica_Lastra);
					Seq_Carica_Lastra_GetAbs(M_CARICA_LASTRA_Y);
				}
				else goto get_error;
				break;

			case 209:		// M209 CARICA LASTRA A RULLI
				if(acs & Carica_lastra) {
					if(!(function_iso & Y_funct)) goto get_error;
					function_iso &=	Y_funct_clear;
					Vc.auxfloat = Y_value;
					Insert_Vector(M209_Carica_Lastra);
					Seq_Carica_Lastra_GetAbs(M_CARICA_LASTRA_RULLI);
				}
				else goto get_error;
				break;

//			case 210:		// M210 SATINATRICE OFF


//			case 211:		// M211 SATINATRICE ON


//			case 212:		// M212 Rotazione Tavola


//			case 213:		// M213 Controllo pedale e Rotazione Tavola


//			case 214:		// M214 Apri Morsa in Tavola


//			case 216:		// M216 Chiudi Morsa in Tavola


			case 217:		// M217 ROTAZIONE TAVOLA
				Insert_Vector(M217_Rotazione_Tavola);
				break;


			case 218:		// M218 PRESET
				if(function_iso & Z_funct) {
					function_iso &=	Z_funct_clear;
					Vc.auxfloat = Z_value;
				}
				Insert_Vector(M218_preset);
				break;
				
			case 219:		// M219 PRESET CALIBRO
				Insert_Vector(M219_preset_calibro);
				SetPosAbs(Ax,pcal_x);
				SetPosAbs(Ay,pcal_y);
				SetPosAbs(Az,0);
				if(pcal_a) SetPosAbs(Aa,pcal_a);
				if(pcal_b) SetPosAbs(Ab,pcal_b);
				break;
				
			//Accensione/Spegnimento B come tornio
			case 220:
			case 221:
				goto get_error;
				
			case 222:		// M222 TASTATURA POS. 1 e 2
				Vc.auxint = 12;
				goto l223;


			case 223:		// M223 TASTATURA POS. 3 e 4
				Vc.auxint = 34;
		l223:	if(probe_flag & probe_std) {
					StopElaborazioneIso();
					Insert_Vector(M223_execha);
				}
				break;


			case 224:		// M224 ASSEGNA TASTATURA
				if(probe_flag & probe_std) {
					if(function_iso & P_funct) {
						function_iso &= P_funct_clear;
						E_zpi += zam;
						zam = daa_data[(int)P_value-1].hvalue;
						E_zpi -= zam;
						Epi_Update();
					}
				}
				break;


			case 231:		// M231 LIMITE DI TASTATURA
				if(function_iso & Z_funct) {
					function_iso &=	Z_funct_clear;
					Vc.auxfloat = Z_value;
				}
				Insert_Vector(M231_limite_tastatura);
				break;


			case 232:		// M232 TASTATURA
				if(function_iso & Z_funct) {
					function_iso &=	Z_funct_clear;
					Vc.auxfloat = Z_value;
				}
				Insert_Vector(M232_tastatura);
				break;


			case 233:		// M233 MAPPATURA
				if(function_iso & X_funct) {
					Vc.flag_assi|= xmove_c;			// asse	da muovere
					Vc.auxint = (int)X_value;
				}
				if(function_iso & Y_funct) {
					Vc.flag_assi|= ymove_c;
					Vc.auxint = (int)Y_value;
				}
				function_iso &= ~(X_funct|Y_funct);
				Insert_Vector(M233_mappatura);
				break;

			// --- gesione caricatore Yumi
			case 240:
				//Setta in run la variabile di consenso CN
				Insert_Vector(M240_consenso_cn_OFF);
				break;
			
			case 241:
				//Setta in run la variabile di consenso CN
				Insert_Vector(M241_consenso_cn_ON);
				break;

			case 250:		// M250 PROBE UP
				if(M_value_f==250)
					Insert_Vector(M250_Probe_up);
				else if(M_value_f==250.1)
					Insert_Vector(M250_Cage_up);
				else if(M_value_f==250.2)
					Insert_Vector(M250_Probe3D_up);
				break;

			case 251:{		// M251 PROBE DW
				int delay = 2000;
				if(function_iso & D_funct) delay = (int)D_value;
				Vc.auxint = delay;
			
				if(M_value_f==251)
					Insert_Vector(M251_LegacyProbe_dw);
				else if(M_value_f==251.1)
					Insert_Vector(M251_Cage_dw);
				else if(M_value_f==251.2)
					Insert_Vector(M251_Probe3D_dw);
				break;}

			case 252:		// M252 ATTIVA TASTATURA
			
				switch(M_value_x1000){
				case 252000: //M252 OBSOLETO: ATTIVA TASTATURA CON SEGNALE DI PRESET e quote salvate su tabella MAP
					if(!(probe_flag & probe_std))
					{
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;	
					}
					
					Fault_s = msg_probe_attivo;
					for (i=0; i<MAX_MAP_PUNTI; i++) MAP[i].flag = 0;
				
					probe_pnt = probe_is_down = probe_chk_down = 0;
					//Offset globale
					E_offset_X = probe_X;
					E_offset_Y = probe_Y;
					probe_flg = M252_Esegue_Tastatura;
					break;
					
				case 252100: //M252.1 //Attiva tastatura con segnale di preset e quote inviate a Skipper, esegue G0, G1 in ricerca contatto
					//fallisce su movimenti G1 XY o G2/G3

					//Controlla presenza dispositivo
					if((acs & Tastatore)==0 || (probe_flag & probe_std)==0){
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;	
					}
				
					if(probe_flag & probe_pneumatico){
						//Delay
						Vc.auxint = 500;
						Insert_Vector(M251_Probe_dw);
					}
					
					E_acs = ACS_PROBE;
				
					Insert_Vector(StartProbing_ACS_PROBE);
				
					//Carica il preset del tastatore
					E_preset = GetProbePreset();
					E_zpi = E_preset - zam;
					//Offset
					E_offset_X = probe_X;
					E_offset_Y = probe_Y;
					//Azzera eventuali offset mandino!
					E_xpo =	0;
					E_ypo =	0;
					E_xpi =	L_xpi +	E_xpo;
					E_ypi =	L_ypi +	E_ypo;
				
					Aggiorna_Centro_Rotazione();
					Epi_Update();
					
					massima_discesa_z_probe = 10;
					sollevamento_z_probe=0;
					if(function_iso & Z_funct) 
						massima_discesa_z_probe = Z_value;
					if(function_iso & K_funct) 
						sollevamento_z_probe = K_value;
					
					Fault_s = msg_probe_attivo;
					
					probe_flg = M252_1_Esegue_Tastatura;
					break;	
					
				case 252200: //M252.2 Attiva tastatura con segnale di probe (3D) e quote inviate a Skipper, esegue G0, G1 in ricerca contatto
					//fallisce su movimenti G1 XY o G2/G3
					
					//Controlla presenza dispositivo
					if((acs & Tastatore)==0 || (probe3d_flag & probe3d_flg_exist)==0){
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;	
					}
				
					//Inserisce arresto gruppo mandrino!
					Insert_Vector(M05_arresto_fresa);
					ArrestoGruppoMandrino();
					E_gmc = -1;
					
					//Se indicata una torretta e la torretta corrente non è quella indicata, la preleva
					if(probe3d_tool>0){	
						if(E_nuc != probe3d_tool){
							if(probe3d_tool > nmt){
								Fault = msg_nro_torretta_errato;
								goto set_error;
							}

							T_value = probe3d_tool;
							E_ngm = UC_SPINDLE;
							if(cgm == TGM_MULTI) E_ngm = UC_MSPINDLE;
							if(cgm == TGM_MULTI_PNEU) E_ngm = UC_MPNEUSPINDLE;
							Vc.auxint = T_value;
							Insert_Vector(T_turret);
					
							if(Cambio_Gruppo_Mandrino()) {
								request = rq_stop_run;
								goto get_error;
							}
						
							E_nuc = T_value;
							E_gmc = E_ngm;			// aggiorna gruppo mandrino corrente
						}

					}
					else if(probe3d_tool == 0){
						//Pneumatico, inserisce abbassamento
						Insert_Vector(M251_Probe3D_dw);
					}
				
					Insert_Vector(M252_2_Start_Probing);
				
					//Carica il preset del tastatore
					E_preset = probe3d_preset;
					E_zpi = E_preset - zam;
					//Offset
					E_offset_X = probe3d_offset_X;
					E_offset_Y = probe3d_offset_Y;
					//Azzera eventuali offset mandino!
					E_xpo =	0;
					E_ypo =	0;
					E_xpi =	L_xpi +	E_xpo;
					E_ypi =	L_ypi +	E_ypo;
				
					Aggiorna_Centro_Rotazione();
					Epi_Update();
					
					//Imposta velocità globale di ricerca contatto
					velocita_probe_3d = 0;
					if(function_iso & F_funct) velocita_probe_3d = F_value;
					
					massima_discesa_z_probe = 10;
					if(function_iso & Z_funct) massima_discesa_z_probe = Z_value;
					
					Fault_s = msg_probe_attivo;
					
					probe_flg = M252_2_Esegue_Tastatura;
					break;
					
				default:
					goto get_error;		
				}
				
				break;

			case 253:		// M253 USA TASTATURA
				probe_flg = M253_Usa_Tastatura;
				probe_pnt = 0;
				E_offset_X = 0;
				E_offset_Y = 0;
				break;


			case 254:		// M254 ATTIVA TASTATURA CON CALIBRO su G1: punti memorizzati in MAP, applicati automaticamente a lavorazione che usa M253
				if(!(probe_flag & probe_lineare)) SetFault(msg_no_dispositivo,nro_riga_iso);
				else {
					Fault_s = msg_probe_attivo;
					probe_flg = M254_Esegue_Tastatura;
					probe_is_down = 0;
					E_preset = cage_Z;
					E_zpi = E_preset - zam;
					//Offset globale
					E_offset_X = cage_X;
					E_offset_Y = cage_Y;
					
					//Azzera eventuali offset mandino!
					E_xpo =	0;
					E_ypo =	0;
					E_xpi =	L_xpi +	E_xpo;
					E_ypi =	L_ypi +	E_ypo;
			
					Aggiorna_Centro_Rotazione();
					Epi_Update(); //M254
					
					if(function_iso & D_funct) function_iso &= D_funct_clear;
					else D_value = 4.;
					pos_intermedia_cage = fabs(D_value);
					velocita_probe_lineare = 0;
					
					massima_discesa_cage = cage_zlimite;
					
					if(function_iso & Z_funct){
						//Su Z ricava la massima discesa probe relativa al piano 0
						function_iso &= Z_funct_clear;
						massima_discesa_cage = E_zpi-Z_value;
					}
					
					if(function_iso & F_funct){
						velocita_probe_lineare = F_value;
						Vc.auxfloat = velocita_probe_lineare / 60.0;
						Insert_Vector(F_feed_rate);
					}
					
					function_iso &= F_funct_clear;
				}
				break;

//			case 260:		// M260 sensore up sensore a forcella
//			case 261:		// M261 ricerca offset
//			case 262:		// M262 applica offset

			case 264:{		// M264 ATTIVA TASTATURA CON CALIBRO: esegue G0, non esegue G1 ma ricerca contatto e insegue finestra di lettura
				if(!(probe_flag & probe_lineare)){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;
				}
			
				Fault_s = msg_probe_attivo;
				
				probe_flg = M264_Esegue_Tastatura;
			
				E_preset = cage_Z;
				E_zpi = E_preset - zam;
				//Offset globale
				E_offset_X = cage_X;
				E_offset_Y = cage_Y;
				
				//Azzera eventuali offset mandino!
				E_xpo =	0;
				E_ypo =	0;
				E_xpi =	L_xpi +	E_xpo;
				E_ypi =	L_ypi +	E_ypo;
		
				Aggiorna_Centro_Rotazione();
				Epi_Update(); //M264
				
				probe_is_down = 0;
					
				if(function_iso & D_funct) function_iso &= D_funct_clear;
				else D_value = 4.;
				pos_intermedia_cage = fabs(D_value);
				
				massima_discesa_cage = cage_zlimite;
				shift_z_lettura_calibro = 0;
				
				if(function_iso & Z_funct){
					//Su Z ricava la massima discesa probe relativa al piano 0
					function_iso &= Z_funct_clear;
					massima_discesa_cage = E_zpi-Z_value;
				}
				if(function_iso & H_funct){
					//Su H ricava lo shift da applicare ai valori Z letti (H sottratto al valore finale)
					function_iso &= H_funct_clear;
					shift_z_lettura_calibro = H_value;
				}
					
				velocita_probe_lineare = 0;
				
				if(function_iso & F_funct){
					velocita_probe_lineare = F_value;
					Vc.auxfloat = velocita_probe_lineare / 60.0;
					Insert_Vector(F_feed_rate);
				}
				
				VETTORE_PROBING_FUNCTION *vpf = (VETTORE_PROBING_FUNCTION *)&Vc;
				vpf->measure_function_id = 0;
				
				if(function_iso & P_funct){
					if(P_value<0 || P_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
					if(!(function_iso & E_funct)){
						//Manca la definizione della funzione
						goto get_error;
					}
					
					//Attivazione della cattura di un punto di tastatura notevole
					vpf->probe_id = P_value;	//Indice tastatura dove salvare il dato
					vpf->measure_function_id = E_value;
					
					switch((int)E_value){	
					case 1:	//Min
					case 2:	//Max
						vpf->measure_function_ptr = &CalData_MinMax;
						break;
					
					case 3: //Derivative Min
					case 4: //Derivative Max
					case 5: //Absolute Derivative Max
						vpf->measure_function_ptr = &CalData_DerivativeMinMax;
						break;
						
					default:
						//Funzione non supportata
						goto get_error;
					}
		
					//Se il comando definisce una posizione teorica XYZ, la acquisisico
					if(function_iso & I_funct){
						vpf->pt_pos_iso.x = I_value;
						vpf->pt_pos_iso.flag |= X_funct;
					}
					if(function_iso & J_funct){
						vpf->pt_pos_iso.y = J_value;
						vpf->pt_pos_iso.flag |= Y_funct;
					}
					if(function_iso & K_funct){
						vpf->pt_pos_iso.z = K_value;
						vpf->pt_pos_iso.flag |= Z_funct;
					}	
				}
					
				Insert_Vector(probe_flg);
				
				function_iso &= F_funct_clear;
				break;}
				
			case 270:{
			
				//Seleziona il calibro come dispositivo corrente: preset + offset e effettua abbassamento
				if((acs & Tastatore)==0 || (probe_flag & probe_lineare)==0){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;
				}
				
				
				//Inserisce arresto gruppo mandrino!
				Insert_Vector(M05_arresto_fresa);
				ArrestoGruppoMandrino();
				E_gmc = -1;
				E_acs = ACS_CAGE;
					
				int delay = 2000;
				if(function_iso & D_funct) delay = (int)D_value;
				Vc.auxint = delay;
				Insert_Vector(M251_Cage_dw);
					
				Insert_Vector(M270_Start_Probing);
				//Carica il preset del tastatore
				E_preset = cage_Z;
				E_zpi = E_preset - zam;
				//Offset
				E_offset_X = cage_X;
				E_offset_Y = cage_Y;
				//Azzera eventuali offset mandino!
				E_xpo =	0;
				E_ypo =	0;
				E_xpi =	L_xpi +	E_xpo;
				E_ypi =	L_ypi +	E_ypo;
				
				Aggiorna_Centro_Rotazione();
				Epi_Update(); //M270
				break;}
			
			case 271:
				if((acs & Tastatore)==0 || (probe_flag & probe_lineare)==0){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;	
				}
				
			
				Insert_Vector(M250_Cage_up);	
				
				Insert_Vector(M271_End_Probing);
				
				E_offset_X = 0;
				E_offset_Y = 0;
				//Forza ricalcolo del preset alla successiva selezione di T
				E_nuc = -1;
				E_acs = -1;
				E_preset = 0;
				E_zpi = E_preset - zam;
				Epi_Update(); //M271
				break;
				

			case 272: //Seleziona il tastatore elettrico come dispositivo corrente: preset + offset e effettua abbassamento
				if((acs & Tastatore)==0 || (probe_flag & probe_std)==0){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;	
				}
						
				//Spegnimento gruppo mandrino se il gruppo mandrino corrente != spindle. Questo controllo serve
				//ad evitare lo spegnimento della rotazione sonda che viene inserita prima della selezione del tastatore!
				if(E_gmc>=0 && E_gmc != UC_SPINDLE && E_gmc != UC_MSPINDLE && E_gmc != UC_MPNEUSPINDLE){
					Insert_Vector(M05_arresto_fresa);
					ArrestoGruppoMandrino();
					E_gmc = -1;
				}
				
				if(probe_flag & probe_pneumatico){
					//Delay
					Vc.auxint = 500;
					Insert_Vector(M251_Probe_dw);
				}
					
				E_acs = ACS_PROBE;
				
				Insert_Vector(StartProbing_ACS_PROBE);
				//Carica il preset del tastatore
				E_preset = GetProbePreset();
				E_zpi = E_preset - zam;
				//Offset
				E_offset_X = probe_X;
				E_offset_Y = probe_Y;
				//Azzera eventuali offset mandino!
				E_xpo =	0;
				E_ypo =	0;
				E_xpi =	L_xpi +	E_xpo;
				E_ypi =	L_ypi +	E_ypo;
				
				Aggiorna_Centro_Rotazione();
				Epi_Update(); //M272
				break;
				

			case 273:
				if((acs & Tastatore)==0 || (probe_flag & probe_std)==0){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;	
				}
				if(probe_flag & probe_pneumatico)
					Insert_Vector(M250_Probe_up);	
				
				Insert_Vector(EndProbing_ACS_PROBE);
				
				E_acs = -1;
				E_offset_X = 0;
				E_offset_Y = 0;
				//Forza ricalcolo del preset alla successiva selezione di T
				E_nuc = -1;
				E_preset = 0;
				E_zpi = E_preset - zam;
				
				Aggiorna_Centro_Rotazione();
				Epi_Update();
				break;	
				
			case 274: //Seleziona il tastatore 3D come dispositivo corrente: preset + offset e effettua abbassamento
				if((acs & Tastatore)==0 || (probe3d_flag & probe3d_flg_exist)==0){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;	
				}
				
				//Inserisce arresto gruppo mandrino!
				Insert_Vector(M05_arresto_fresa);
				ArrestoGruppoMandrino();
				E_gmc = -1;
					
				//Se indicata una torretta e la torretta corrente non è quella indicata, la preleva
				if(probe3d_tool>0){	
					if(E_nuc != probe3d_tool){
						if(probe3d_tool > nmt){
							Fault = msg_nro_torretta_errato;
							request = rq_stop_run;
							break;	
						}

						T_value = probe3d_tool;
						E_ngm = UC_SPINDLE;
						if(cgm == TGM_MULTI) E_ngm = UC_MSPINDLE;
						if(cgm == TGM_MULTI_PNEU) E_ngm = UC_MPNEUSPINDLE;
						Vc.auxint = T_value;
						Insert_Vector(T_turret);
					
						if(Cambio_Gruppo_Mandrino()) {
							request = rq_stop_run;
							break;
						}
						
						E_nuc = T_value;
						E_gmc = E_ngm;			// aggiorna gruppo mandrino corrente
					}

				}
				else if(probe3d_tool == 0){
					//Pneumatico, inserisce abbassamento
					Insert_Vector(M251_Probe3D_dw);
				}
				
				
				E_acs = ACS_PROBE_3D;
				
				Insert_Vector(M274_Start_Probing);
				
				//Carica il preset del tastatore
				E_preset = probe3d_preset;
				E_zpi = E_preset - zam;
				//Offset
				E_offset_X = probe3d_offset_X;
				E_offset_Y = probe3d_offset_Y;
				//Azzera eventuali offset mandino!
				E_xpo =	0;
				E_ypo =	0;
				E_xpi =	L_xpi +	E_xpo;
				E_ypi =	L_ypi +	E_ypo;
				
				Aggiorna_Centro_Rotazione();
				Epi_Update();
				break;	
			
			case 275:
				if((acs & Tastatore)==0 || (probe3d_flag & probe3d_flg_exist)==0){
					SetFault(msg_no_dispositivo,nro_riga_iso);
					goto set_error;	
				}
				if(probe3d_tool == 0)
					Insert_Vector(M250_Probe3D_up);	
				
				Insert_Vector(M275_End_Probing);
				
				
				E_acs = -1;
				E_offset_X = 0;
				E_offset_Y = 0;
				//Forza ricalcolo del preset alla successiva selezione di T
				E_nuc = -1;
				E_preset = 0;
				E_zpi = E_preset - zam;
				Epi_Update();
				break;

// --------------------------------------
			case 280:	//M280 incrementa contatore cicli di 1 e invia se abilitato i timer
				Insert_Vector(M280_IncrementCyleCounter);
				break;
				
			case 299:{		// M299 ATTESA & RIPRISTINO, mappato su M200 (sottoprogramma da ISO)
				VETTORE_M200 *v200 = (VETTORE_M200 *)&Vc;
				
				v200->stop_elab_iso = false;
				v200->data.function = function_iso;
				v200->data.X_value = X_value;
				v200->data.Y_value = Y_value;
				v200->data.Z_value = Z_value;
				v200->data.A_value = A_value;
				v200->data.B_value = B_value;
				v200->data.C_value = C_value;
				v200->data.V_value = V_value;
				v200->data.W_value = W_value;
				v200->data.U_value = U_value;
				v200->data.S_value = S_value;
				v200->data.F_value = F_value;
				v200->data.M_value = M_value_f;
				v200->data.T_value = T_value_f;
				v200->data.I_value = I_value;
				v200->data.J_value = J_value;
				v200->data.K_value = K_value;
				v200->data.D_value = D_value;
				v200->data.H_value = H_value;
				v200->data.P_value = P_value;
				v200->data.R_value = R_value;
				v200->data.Q_value = Q_value;
				v200->data.L_value = L_value;
				
				Subprogram_M200_GetAbs(M_ISO_M200,&v200->data);
				Insert_Vector(M200);
				break;}


//			case 300:		// M300 RST function
//			case 302:		// M302 caricatore listelli Luxottica
//			case 311:		// M311 Carro dx in carico
//			case 312:		// M312 Carro dx in lavoro
//			case 313:		// M313 Carro sx in carico
//			case 314:		// M314 Carro sx in lavoro


			case 400:		// M400 ANNULLA ALLINEAMENTO LASTRA
				flagAllineaLastre &= ~FLG_ALLINEA_LASTRE_ENABLED; //da M400
				ScalaX = ScalaY = 1;
				Insert_Vector(M400_Allinea_Lastra);
				break;


			case 401:		// M401 ALLINEAMENTO LASTRA	1
				StopElaborazioneIso();
				Insert_Vector(M401_Allinea_Lastra);
				break;


			case 402:		// M402 ALLINEAMENTO LASTRA	2
				StopElaborazioneIso();
				Insert_Vector(M402_Allinea_Lastra);
				break;


			case 403:		// M403 ALLINEAMENTO LASTRA	3
				StopElaborazioneIso();
				Insert_Vector(M403_Allinea_Lastra);
				break;


			case 500:		// M500 ANNULLA MAPPATURA LASTRA
				Insert_Vector(M500_Mappatura_Lastra);
				break;


			case 501:		// M501 MAPPATURA LASTRA
				StopElaborazioneIso();
				Insert_Vector(M501_Mappatura_Lastra);
				break;
				
			case 502:		// M502 CARICA MAPPATURA LASTRA
				Flag_carica_mappatura = 1;
				indice_mappatura = 0;
				break;

			case 503:		// M503 MAPPATURA LASTRA CON CALIBRO
				StopElaborazioneIso();
				Insert_Vector(M503_Mappatura_Lastra);
				break;
				
				
			case 601:		// --- ALLINEAMENTO F35
			case 602:
			case 603:
			case 604:
				if(M_value == 601) {
					Vc.auxint = Ax;		// asse	X
					Vc.s_auxint = 10;	// dir avanti
				}

				if(M_value == 602) {
					Vc.auxint = Ax;		// asse	X
					Vc.s_auxint = -10;	// dir indietro
				}
				if(M_value == 603) {
					Vc.auxint = Ay;		// asse	Y
					Vc.s_auxint = 10;	// dir avanti
				}
				if(M_value == 604) {
					Vc.auxint = Ax;		// asse	Y
					Vc.s_auxint = -10;	// dir indietro
				}

				Insert_Vector(M601_contatto);
				break;
			
			case 1000:{
				if(!(function_iso & R_funct))
					goto get_error;
					
				if(R_value<0 || R_value>=NUM_SW_REGISTER)
					goto get_error;
					
				VETTORE_M1000 *v = (VETTORE_M1000*)&Vc;
					
				v->data.function = function_iso;
				v->data.I_value = I_value;
				v->data.J_value = J_value;
				v->data.R_value = R_value;
				v->data.A_value = A_value;
				v->data.B_value = B_value;
				v->data.P_value = P_value;
				v->data.D_value = 0;
				
				
				if(M_value_f == 1000.1){
					//M1000.1 [IJ|AB|IJAB] R, imposta registro software sulla base dell'esito dell'operazione precedente: 
					//IJ imposta valore per TRUE: TRUE => SET IJ, FALSE => NOP
					//AB imposta valore per FALSE: FALSE => SET AB, TRUE => NOP
					//IJAB imposta sia valore in caso di TRUE che in caso di FALSE
					Insert_Vector(M1000_1_set_sw_register);
				}

				else{
					//M1000
					if(function_iso & W_funct){
					
						if(function_iso & T_funct){
							//Wait + test + jump
							if(!((function_iso & P_funct) && (function_iso & A_funct) && (function_iso & B_funct)))
								goto get_error;
							
							//Verifica procedura ISO non valida (P<0 usato come forward_jump_target)	
							if(P_value>=NUM_PROCEDURE_ISO){
								goto get_error;
							}
							else if(P_value<0){
								//Forza blocco elaborazione ISO per consentire forward_jump
								function_iso |= S_funct;
								v->data.function |= S_funct;
							}
						
							if(function_iso & D_funct)
								v->data.D_value = (int)D_value;
							
							Insert_Vector(M1000_wait_goto_procedure);
						}
						else
							//Solo wait
							Insert_Vector(M1000_wait_sw_register);						
					}	
					else if(function_iso & X_funct){
						//Set bit in modalità mutex
						Insert_Vector(M1000_mutex_sw_register);
					}
					else if(function_iso & T_funct){
						//Solo Test + Jump
						if(!((function_iso & P_funct) && (function_iso & A_funct) && (function_iso & B_funct)))
							goto get_error;
							
						if(function_iso & D_funct)
							v->data.D_value = (int)D_value;
							
						//Verifica procedura ISO non valida (P<0 usato come forward_jump_target)	
						if(P_value>=NUM_PROCEDURE_ISO)
							goto get_error;
						else if(P_value<0){
							//Forza blocco elaborazione ISO per consentire forward_jump
							function_iso |= S_funct;
							v->data.function |= S_funct;
						}
						
						Insert_Vector(M1000_goto_procedure);	
					}
					else{
						
						if(function_iso & (A_funct|B_funct))
							//Set reset condizionato da AB: se (Rx & A) == (A & B) ==> Esegue set register
							Insert_Vector(M1000_cond_set_sw_register);
						else
							//Set reset standard
							Insert_Vector(M1000_set_sw_register);
					}
				}
					
				//Spostato qui come caso generale
				if(function_iso & S_funct)
					//Forza lo stop elaborazione ISO
					StopElaborazioneIso();
					
				break;}
				
				
//-----------------------------------------------
//	funzioni M per F25/F29
//-----------------------------------------------
				
			case 2500:
				if(csl == CSL_F25){
					//Caso F25
					Vc.cmd = M2500_iF25_carico;
					agg_nro_vettori();
					SetPosAbs(Ay,Ypc);
					SetPosAbs(Az,Zpc);
					SetPosAbs(Aa,Apc);
					SetPosAbs(Ab,Bpc);

				}
				break;

			case 2501:		// IF25 pos a sx
				if(csl == CSL_F25){
					//Caso F25
					zam = Hsx;
					A_value = Asx;
					B_value = Bsx;
					E_preset = MMandrino[T_value-1].preset;
					E_zpi = E_preset - zam;
					Epi_Update();

					function_iso = G_funct;
					G_code = 0;
					function_iso = A_funct | B_funct;
				}
				break;
				
			case 2502:		// IF25 pos a dx
				if(csl == CSL_F25){
					//Caso F25
					zam = Hdx;
					A_value = Adx;
					B_value = Bdx;
					E_preset = MMandrino[T_value-1].preset;
					E_zpi = E_preset - zam;
					Epi_Update();

					function_iso = G_funct;
					G_code = 0;
					function_iso = A_funct | B_funct;
				}
				break;

			case 2503:		// IF25 solleva mandrini pneumatici
				if(csl == CSL_F25){
					//Caso F25
					Vc.cmd = M2503_iF25_pneu_spindle;
					agg_nro_vettori();
				}	
				break;

				//Set/Reset di un bit generico A=indirizzo scheda, B=bit zero-based S=set R=reset
				//Es: M3000 S A5 B0 ==> Set bit 0 della scheda di indirizzo 5
			case 3000:
				if((function_iso & A_funct) && (function_iso & B_funct) && ((function_iso & S_funct) || (function_iso & R_funct))){
					Vc.auxint = 0;
					if(function_iso & S_funct)
						Vc.auxint = 1<<31;

					Vc.auxint |= ((abs((int)(A_value)) & 0x7fff) << 16) | (abs((int)B_value) & 0xffff);
					Insert_Vector(M3000_io_ctrl);
				}
				break;
			}

			if(Fault) {
				//sprintf((msg_testi[Fault-1])[lng]+21,"%i", nro_riga_iso);
				status &= clear_stato_run;
				request = rq_pause;
			}
		}


//-----------------------------------------------
//	funzioni G
//-----------------------------------------------


		if(function_iso & G_funct) {
			function_iso &=	G_funct_clear;

			Specchiatura();

			switch(G_code) {
				case 0:
					last_G_code = 0;
					Vc.cmd = linear_jump;
					if(Flag_Rotazione) Rotazione_XY(0);
					if(function_iso & flag_M95) SincronismoAutomatico();
					analisi_vettori();
					break;

				case 1:
					last_G_code = 1;
					Vc.cmd = linear_move;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(1);
					analisi_vettori();
					break;

				case 2:
					last_G_code = 2;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(2);
					if(analisi_vettori_interpolazione_circolare()) goto get_error;//interpolazione_circolare();
					break;

				case 3:
					last_G_code = 3;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(3);
					if(analisi_vettori_interpolazione_circolare()) goto get_error;//interpolazione_circolare();
					break;

				case 4:				// sosta
					if(function_iso & X_funct)
						Vc.auxint = (int)(X_value * 1000.);
	

					if(function_iso & P_funct) 
						Vc.auxint = (int)P_value * 1000;

					function_iso &= ~(X_funct|P_funct);
					Insert_Vector(M00_pause);
					break;
				
				//G11 AVVITATURA: movimento tipo G1 con arresto e ritorno alla posizione di partenza al raggiungimento della coppia
				//				  o al termine del movimento
				case 11:
					last_G_code = 11;
					Vc.cmd = G11_screwing_move;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(1);
					
					PushPosAbs();
					
					Vc.s_auxint = 0;
					if(function_iso & D_funct)
						//Indicata attesa massima per l'avvitatura
						Vc.s_auxint = (int)D_value;
						
					analisi_vettori();
					
					PopPosAbs();
					
					break;

				case 12:
					last_G_code = 12;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(2);
					if(InterpolazioneElicoidale()) 
						goto get_error;
					break;
					

				case 13:
					last_G_code = 13;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(3);
					if(InterpolazioneElicoidale()) 
						goto get_error;
					break;
					

				case 14:
				case 15:
					//Ex tastatura piano
					goto get_error;


// --- PIANO DI	LAVORO


				case 17:
					Piano_lavoro = 17;				// XY
					break;

				case 18:
					Piano_lavoro = 18;				// ZX
					break;

				case 19:
					Piano_lavoro = 19;				// YZ
					break;


// --- UNITA' DI MISURA


				case 20:
					Unita_misura = 1;				// inch
					break;

				case 21:
					Unita_misura = 0;				// millimetri
					break;

					
				case 32:
					//Foratura interpolata oraria
				case 33:{
					//Foratura interpolata antioraria
					Feed_Rate();
					
					if(!(function_iso & D_funct) || D_value<=0)
						//Manca diametro o valore <= 0
						goto get_error;
						
					double diametro = D_value;
					double raggio = diametro/2;
					
					//if(!(viso.flag & X_funct) || !(viso.flag & Y_funct))
					//	//Posizione iniziale non definita
					//	goto get_error;
					
						
					V9 save_viso = viso;		
					int save_function_iso = function_iso;
					
					double giri = 0;
					if(function_iso & T_funct)
						giri = T_value_f;
						
					int save_G_code = G_code;
						
					Feed_Rate();
					
					Piano_lavoro = 17;
					G_code = save_G_code==32?2:3;
					
					if(giri == 0){
						//Arco di raccordo verso il punto iniziale della circonferenza
						X_value = save_viso.x;
						Y_value = save_viso.y + raggio;
						I_value = 0;
						J_value = raggio/2;		
						function_iso = X_funct|Y_funct|I_funct|J_funct;
						if(Flag_Rotazione) Rotazione_XY(G_code);
						if(analisi_vettori_interpolazione_circolare()) goto get_error;
					}
					else{
						//Spirale verso il punto iniziale della circonferenza
						double start_angle = M_PI/2;
						double sweep = (save_G_code==32?-1:1)*2*M_PI*giri;
						double start_radius = 0;
						double end_radius = raggio;
						bool clockwise = sweep < 0;

						V3 p1 = {0};
						V3 p2 = {0};
						V3 p3 = {0};
						
						p1.x = save_viso.x + start_radius * cos(start_angle);
						p1.y = save_viso.y + start_radius * sin(start_angle);
						p1.z = 0;
						
						double r = start_radius;
						double angolo_totale = sweep;
						double angolo = 0;
						double delta_a = (clockwise ? -1 : 1) * Deg2Rad(30);
						double s = clockwise ? -1 : 1;
						Arc3 arc;
						
						while (fabs(angolo) < fabs(angolo_totale)) {
							double incremento = (clockwise ? -1 : 1) * fmin(fabs(delta_a / 2), fabs(angolo_totale - angolo) / 2);
							if (fabs(incremento) < 0.01)
								break;

							angolo += incremento;
							double raggio = start_radius + (end_radius - start_radius) * angolo / angolo_totale;

							p2.x = save_viso.x + raggio * cos(start_angle+angolo);
							p2.y = save_viso.y + raggio * sin(start_angle + angolo);


							angolo += incremento;
							if (fabs(angolo - angolo_totale) < 0.01)
								angolo = angolo_totale;

							raggio = start_radius + (end_radius - start_radius) * angolo / angolo_totale;

							p3.x = save_viso.x + raggio * cos(start_angle + angolo);
							p3.y = save_viso.y + raggio * sin(start_angle + angolo);
							
							if(end_radius<0.25 || !Arc3_Create3Point(&arc,&p1,&p2,&p3)){
								//Interpola con segmenti
								X_value = p2.x;
								Y_value = p2.y;
								function_iso = X_funct|Y_funct;
								if(Flag_Rotazione) Rotazione_XY(G_code);
								Vc.cmd = linear_move;
								analisi_vettori();
								
								X_value = p3.x;
								Y_value = p3.y;
								function_iso = X_funct|Y_funct;
								if(Flag_Rotazione) Rotazione_XY(G_code);
								Vc.cmd = linear_move;
								analisi_vettori();
							}
							else{
								//Interpola con arco
								X_value = p3.x;
								Y_value = p3.y;
								I_value = arc.centro.x - p1.x;
								J_value = arc.centro.y - p1.y;
								function_iso = X_funct|Y_funct|I_funct|J_funct;
								if(Flag_Rotazione) Rotazione_XY(G_code);
								if(analisi_vettori_interpolazione_circolare()) goto get_error;
							
							}
							
							p1 = p3;
						}
					}
					
					//Circonferenza in 2 archi di 180*
					X_value = save_viso.x;
					Y_value = save_viso.y - raggio;
					I_value = 0;
					J_value = -raggio;
					function_iso = X_funct|Y_funct|I_funct|J_funct;
					if(Flag_Rotazione) Rotazione_XY(G_code);
					if(analisi_vettori_interpolazione_circolare()) goto get_error;
					X_value = save_viso.x;
					Y_value = save_viso.y + raggio;
					I_value = 0;
					J_value = raggio;
					function_iso = X_funct|Y_funct|I_funct|J_funct;
					if(Flag_Rotazione) Rotazione_XY(G_code);
					if(analisi_vettori_interpolazione_circolare()) goto get_error;
					
		
					//Arco verso il punto iniziale
					X_value = save_viso.x;
					Y_value = save_viso.y;
					I_value = 0;
					J_value = -raggio/2;		
					function_iso = X_funct|Y_funct|I_funct|J_funct;
					if(Flag_Rotazione) Rotazione_XY(G_code);
					if(analisi_vettori_interpolazione_circolare()) goto get_error;
						
					function_iso = save_function_iso;
					G_code = save_G_code;
					break;}

// --- TRASLAZIONE ASSOLUTA RISPETTO ALLO ZERO MACCHINA


				case 52:
					last_G_code = 52;
					//Nuova gestione G52
					Vc.flag_assi = 0;
					Vc.xid = 0;
					Vc.yid = 0;
					Vc.zid = 0;
					Vc.aid = 0;
					Vc.bid = 0;
					Vc.cid = 0;
					Vc.vid = 0;
					Vc.wid = 0;
				
				
					if((function_iso & X_funct) && VxAbi(Ax)){
						function_iso &= X_funct_clear;
						Vc.xid = X_value;
						Vc.flag_assi |= xmove_c;
						Asse_Fuori_Limite(Ax,Vc.xid);
						SetPosAbs(Ax,Vc.xid);
						UpdatePosIso(X_funct);
					}
					if((function_iso & Y_funct) && VxAbi(Ay)) {
						function_iso &= Y_funct_clear;
						Vc.yid = Y_value;
						Vc.flag_assi |= ymove_c;
						Asse_Fuori_Limite(Ay,Vc.yid);
						SetPosAbs(Ay,Vc.yid);
						UpdatePosIso(Y_funct);
					}
					if((function_iso & Z_funct) && VxAbi(Az)) {
						function_iso &= Z_funct_clear;
						Vc.zid = Z_value;
						Vc.flag_assi |= zmove_c;
						Asse_Fuori_Limite(Az,Vc.zid);
						SetPosAbs(Az,Vc.zid);
						UpdatePosIso(Z_funct);
					}
					if((function_iso & A_funct) && VxAbi(Aa)) {
						function_iso &= A_funct_clear;
						Vc.aid = A_value * sgA;
						Vc.flag_assi |= amove_c;
						Asse_Fuori_Limite(Aa,Vc.aid);
						SetPosAbs(Aa,Vc.aid);
						UpdatePosIso(A_funct);
					}
					if((function_iso & B_funct) && VxAbi(Ab)) {
						function_iso &= B_funct_clear;
						Vc.bid = B_value * sgB;
						Vc.flag_assi |= bmove_c;
						Asse_Fuori_Limite(Ab,Vc.bid);
						SetPosAbs(Ab,Vc.bid);
						UpdatePosIso(B_funct);
					}
					if((function_iso & C_funct) && VxAbi(Ac)) {
						function_iso &= C_funct_clear;
						Vc.cid = C_value * sgC;
						Vc.flag_assi |= cmove_c;
						Asse_Fuori_Limite(Ac,Vc.cid);
						SetPosAbs(Ac,Vc.cid);
						UpdatePosIso(C_funct);
					}
					if((function_iso & V_funct) && VxAbi(Av)) {
						function_iso &= V_funct_clear;
						Vc.vid = V_value * sgV;
						Vc.flag_assi |= vmove_c;
						Asse_Fuori_Limite(Av,Vc.vid);
						SetPosAbs(Av,Vc.vid);
						UpdatePosIso(V_funct);
					}
					if((function_iso & W_funct) && VxAbi(Aw)) {
						function_iso &= W_funct_clear;
						Vc.wid = W_value * sgW;
						Vc.flag_assi |= wmove_c;
						Asse_Fuori_Limite(Aw,Vc.wid);
						SetPosAbs(Aw,Vc.wid);
						UpdatePosIso(W_funct);
					}
					
									
					if(function_iso & F_funct) {
						Vc.auxint = F_feed_rate;
						Vc.auxfloat = F_value / 60.0;
					}
					else if(function_iso & T_funct) {
						//Tempo di esecuzione comando in secondi
						Vc.auxint = T_time;
						Vc.auxfloat = T_value;
					}
					
					
					function_iso &= ~(F_funct|T_funct);
					
					if(Vc.flag_assi)
						Insert_Vector(G52);
					break;

				case 53:
					if(G_value_f==53){
						//Imposta origini correnti da origini macchina
						L_xpi =	xpi;
						L_ypi =	ypi;
						E_xpi =	L_xpi +	E_xpo;
						E_ypi =	L_ypi +	E_ypo;
						E_api =	api;
						E_bpi =	bpi;
						E_cpi =	cpi;
						E_vpi =	0.0;
						E_wpi =	0.0;
						E_vpi =	0.0;
					}
					else if(G_value_f==53.1){
						//Imposta origini macchina da origini correnti

						if(function_iso & X_funct) {
							xpi = L_xpi;
							Send_Fparm(xpi,	RxTx_xpi);
						}
						if(function_iso & Y_funct) {
							ypi = L_ypi;
							Send_Fparm(ypi,	RxTx_ypi);
						}
						if(function_iso & A_funct) {
							api = E_api;
							Send_Fparm(api,	RxTx_api);
						}
						if(function_iso & B_funct) {
							bpi = E_bpi;
							Send_Fparm(bpi,	RxTx_bpi);
						}
						if(function_iso & C_funct) {
							cpi = E_cpi;
							Send_Fparm(cpi,	RxTx_cpi);
						}
						
						function_iso &= ~(X_funct|Y_funct|A_funct|B_funct|C_funct);
					}
					Epi_Update(); //G53
					break;

				case 54:
					i = (int)(G_value_f*10)-540;
					goto g560;

				case 55:
					i = (int)(G_value_f*10)-550;
					i +=4;
					goto g560;

				case 56:
					i = (int)(G_value_f*10)-560;
					i +=8;

			g560:	
				{
					float delta_x = 0;
					float delta_y = 0;
					
					
					if((flagAllineaLastre & FLG_ALLINEA_LASTRE_ENABLED)){ //Su G54
						WriteHostMessage("\\war=G54 ignored - plate alignment active (line %d)\r",nro_riga_iso);
						break;
					}
		
					//Considera le ripetizioni!
					if(rpa & 0x01){
						delta_x = rdx * E_nrx;
						delta_y = rdy * E_nry;
						
						if(Flag_Rotazione) RotateXY(&delta_x,&delta_y);
			
					}
					
					if((function_iso	& (X_funct|Y_funct|Z_funct|H_funct))==0){
						//G54 standard, nessuna variabile indicata, usa tutti i campi
						L_xpi =	G54[i].xpos + delta_x;
						L_ypi =	G54[i].ypos + delta_y;
						E_xpi =	L_xpi +	E_xpo;
						E_ypi =	L_ypi +	E_ypo;

						if(G54[i].zpos	!= 0.0)	E_zpi =	G54[i].zpos;
						zam = Ram + G54[i].hpos;
						E_zpi =	E_preset - zam;
					}
					else{
						if(function_iso & X_funct){
							L_xpi =	G54[i].xpos + delta_x;
							E_xpi =	L_xpi +	E_xpo;
						}
						if(function_iso & Y_funct){
							L_ypi =	G54[i].ypos + delta_y;
							E_ypi =	L_ypi +	E_ypo;
						}
						if(function_iso & Z_funct){
							E_zpi =	G54[i].zpos;
						}
						if(function_iso & H_funct){
							zam = Ram + G54[i].hpos;
							E_zpi =	E_preset - zam;
						}
						function_iso &= ~(X_funct|Y_funct|Z_funct|H_funct);
					}	
					Epi_Update();
					break;}
					
				//G57 XYABCVWU H imposta posizione iniziale assi e H, utilizzato
				//nella batch semplificata
				case 57:
				
					if((flagAllineaLastre & FLG_ALLINEA_LASTRE_ENABLED)){ //Su G57
						WriteHostMessage("\\war=G57 ignored - plate alignment active (line %d)\r",nro_riga_iso);
						break;
					}
					
					if(function_iso & X_funct) {
						L_xpi =	X_value;
						E_xpi =	L_xpi +	E_xpo;
					}
					if(function_iso & Y_funct) {
						L_ypi =	Y_value;
						E_ypi =	L_ypi +	E_ypo;
					}
					if(function_iso & A_funct) {
						E_api =	A_value;
					}
					if(function_iso & B_funct) {
						E_bpi =	B_value;
					}
					if(function_iso & C_funct) {
						E_cpi =	C_value;
					}
					if(function_iso & V_funct) {
						E_vpi =	V_value;
					}
					if(function_iso & W_funct) {
						E_wpi =	W_value;
					}
					if(function_iso & H_funct) {
						
						if(function_iso & R_funct) {
							Ram =	R_value;
						}
				
						zam = Ram + H_value;
						E_zpi =	E_preset - zam;
					}
					
					function_iso &= ~(X_funct|Y_funct|A_funct|B_funct|C_funct|V_funct|W_funct|H_funct|R_funct);
					
					
					Epi_Update();
					break;
					
				case 58:
					if(function_iso & X_funct) 
						Flag_Specchiatura |= 0x01;
					else if(function_iso & Y_funct)
						Flag_Specchiatura |= 0x02;
					else Flag_Specchiatura = 0;
					
					function_iso &= ~(X_funct|Y_funct);
					break;


// --- TRASLAZIONE DELL'ORIGINE


				case 59:
				
					if((flagAllineaLastre & FLG_ALLINEA_LASTRE_ENABLED)){ //Su G59
						WriteHostMessage("\\war=G59 ignored - plate alignment active (line %d)\r",nro_riga_iso);
						break;
					}
					
					if(function_iso & X_funct) {
						L_xpi += X_value;
						E_xpi =	L_xpi +	E_xpo;
					}

					if(function_iso & Y_funct) {
						L_ypi += Y_value;
						E_ypi =	L_ypi +	E_ypo;
					}

					if(function_iso & H_funct) {
						zam += H_value;
						E_zpi =	E_preset - zam;
					}

					if(function_iso & A_funct) {
						E_api += A_value;
					}

					if(function_iso & B_funct) {
						E_bpi += B_value;
					}
					
					if(function_iso & C_funct) {
						E_cpi += C_value;
					}
					
					if(function_iso & V_funct) {
						E_vpi += V_value;
					}
					
					if(function_iso & W_funct) {
						E_wpi += W_value;
					}
				
					function_iso &= ~(X_funct|Y_funct|H_funct|A_funct|B_funct|C_funct|V_funct|W_funct);
					
					function_iso &=	Z_funct_clear;
					Epi_Update();
					break;


// --- ROTAZIONE NEL PIANO XY


				case 73:
					if(function_iso & D_funct) {
						function_iso &=	D_funct_clear;
						Flag_Rotazione =1;
						Angolo_Rotazione = D_value;
						Coseno = cos(Angolo_Rotazione *	PI / 180.0);
						Seno = sin(Angolo_Rotazione * PI / 180.0);
						ScalaX = 1;
						ScalaY = 1;
					}
					break;


// --- CICLO DI	FORATURA


				case 80:				// fine	ciclo
					last_G_code = 0;
					break;

				case 81:				// ciclo di foratura in	unica passata
					if(function_iso & R_funct) {
						R_foratura = R_value;	// fissa il piano di ritorno
					}
					if(function_iso & Z_funct) {
						Z_foratura = Z_value;	// fissa la profondita'	finale del foro
					}

					if(function_iso & F_funct) {
						Vc.auxfloat = F_value /	60.0;
						Insert_Vector(F_feed_rate);
					}
					
					function_iso &= ~(R_funct|Z_funct|F_funct);

					if(function_iso & XYZABC_funct) Drill_cycle_G81();

					last_G_code = 881;
					function_iso = 0;
					break;

				case 881:
					if(function_iso & XYZABC_funct) Drill_cycle_G81();
					function_iso = 0;
					break;

				case 83:				// ciclo di foratura in	più passate
					if(function_iso & R_funct) {
						R_foratura = R_value;	// fissa il piano di ritorno
					}
					if(function_iso & Q_funct) {
						Q_foratura = Q_value;	// fissa l'abbassamento	per passata
					}
					if(function_iso & Z_funct) {
						Z_foratura = Z_value;	// fissa la profondità finale del foro
					}

					if(function_iso & F_funct) {
						Vc.auxfloat = F_value /	60.0;
						Insert_Vector(F_feed_rate);
					}

					function_iso &= ~(R_funct|Q_funct|Z_funct|F_funct);
					
					if(function_iso & XYZABC_funct) Drill_cycle_G83();

					last_G_code = 883;
					function_iso = 0;
					break;

				case 883:
					if(function_iso & XYZABC_funct) Drill_cycle_G83();
					function_iso = 0;
					break;


// --- VALORI ASSOLUTI/RELATIVI


				case 90:
					if(G_value_f==90)
						valori_relativi	= false;		// assoluti
					else if(G_value_f==90.1)
						IJK_assoluti = true;
					break;

				case 91:
					if(G_value_f==91)
						valori_relativi	= true;		// relativi
					else if(G_value_f==90.1)
						IJK_assoluti = false;
					break;
					
				case 120:{
					//Ricerca contatto con tastatore a contatto elettrico salvataggio posizioni ASSOLUTE in struttura TST
					if(!(acs & Tastatore) || !(probe_flag & probe_std)){
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;
					}

					if(!(function_iso & P_funct))
						goto get_error;
						
					if(P_value<0 || P_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
						
					TST[(int)P_value].flag = 0;
					
					Vc.cmd = G120_ricerca_contatto_tastatore;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(1);
					
					PushPosAbs();
					
					//Elabora vettore come fosse G1
					analisi_vettori();
					StopElaborazioneIso();
											
					PopPosAbs();
					break;}
					
				case 121:{//G121 RICERCA FORO
					//Ricerca posizione centro foro con tastatore elettrico o 3D
					//PARAMETRI:
					//P  indice TST dove salvare la posizione acquisita
					//R	 raggio massimo di ricerca dalla posizione corrente
					//Q  opzionale avvicinamento in rapido, raggio minimo di ricerca (Q<R)
					
					if(E_acs<0 || 
						E_acs == ACS_PROBE && (!(acs & Tastatore) || !(probe_flag & probe_std)) ||
						E_acs == ACS_PROBE_3D && (!(acs & Tastatore) || !(probe3d_flag & probe3d_flg_exist)))
					{
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;
					}
					
					if(!(function_iso & P_funct))
						goto get_error;
					if(P_value<0 || P_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
					if(!(function_iso & R_funct))
						goto get_error;
					if((function_iso & Q_funct) && Q_value>R_value)
						goto get_error;
						
					TST[(int)P_value].flag = 0;
					
					//Imposto la posizione iso teorica sul punto di inizio ricerca
					TST[(int)P_value].pt_pos_iso = viso;
					
					//Se il comando definisce una posizione teorica XYZ diversa, la acquisisico
					if(function_iso & I_funct){
						TST[(int)P_value].pt_pos_iso.x = I_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_X;
					}
					if(function_iso & J_funct){
						TST[(int)P_value].pt_pos_iso.y = J_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Y;
					}
					if(function_iso & K_funct){
						TST[(int)P_value].pt_pos_iso.z = K_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Z;
					}	
					
					TST[(int)P_value].pt_pos_abs.x = L_xpi + TST[(int)P_value].pt_pos_iso.x;
					TST[(int)P_value].pt_pos_abs.y = L_ypi + TST[(int)P_value].pt_pos_iso.y;
					TST[(int)P_value].pt_pos_abs.z = E_zpi - TST[(int)P_value].pt_pos_iso.z;
					
					//Salva la posizione ISO del punto
					Vc.xid = viso.x;
					Vc.yid = viso.y;
					Insert_Vector(G121_ricerca_foro);
					StopElaborazioneIso();
					break;}
					
				case 122:{//G122 RICERCA CILINDRO
					//Ricerca posizione centro cilindro con tastatore elettrico o 3D: si assume che la posizione corrente sia al centro circa del cilindro da tastare
					//ad una quota Z di sicurezza
					//PARAMETRI:
					//P  indice TST dove salvare la posizione acquisita
					//R	 raggio di partenza di ricerca dalla posizione corrente
					//Q  raggio massima ricerca verso il punto centrale (Q<R)
					//Z  quota di discesa laterale le la tastatura
					//ABC angoli opzionali di ricerca contatto, in gradi
					

					//Generalizzate le funzioni per tastatore o tastatore 3D
					if(E_acs<0 || 
						E_acs == ACS_PROBE && (!(acs & Tastatore) || !(probe_flag & probe_std)) ||
						E_acs == ACS_PROBE_3D && (!(acs & Tastatore) || !(probe3d_flag & probe3d_flg_exist)))
					{
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;
					}
					
					if(!(function_iso & P_funct))
						goto get_error;
					if(P_value<0 || P_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
					if(!(function_iso & R_funct) || !(function_iso & Z_funct) || !(function_iso & Q_funct))
						goto get_error;
					if(Q_value>R_value)
						goto get_error;
						
					TST[(int)P_value].flag = 0;
					
					//Imposto la posizione iso teorica sul punto di inizio ricerca
					TST[(int)P_value].pt_pos_iso = viso;
					
					//Se il comando definisce una posizione teorica XYZ diversa, la acquisisico
					if(function_iso & I_funct){
						TST[(int)P_value].pt_pos_iso.x = I_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_X;
					}
					if(function_iso & J_funct){
						TST[(int)P_value].pt_pos_iso.y = J_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Y;
					}
					if(function_iso & K_funct){
						TST[(int)P_value].pt_pos_iso.z = K_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Z;
					}	
					
					TST[(int)P_value].pt_pos_abs.x = L_xpi + TST[(int)P_value].pt_pos_iso.x;
					TST[(int)P_value].pt_pos_abs.y = L_ypi + TST[(int)P_value].pt_pos_iso.y;
					TST[(int)P_value].pt_pos_abs.z = E_zpi - TST[(int)P_value].pt_pos_iso.z;
						
					//Salva la posizione ISO del punto
					Vc.xid = viso.x;
					Vc.yid = viso.y;
					
					Insert_Vector(G122_ricerca_cilindro);
					
					StopElaborazioneIso();
					break;}
					
				case 123:{
					//Ricerca contatto con tastatore 3D salvataggio posizioni in struttura TST
					if((acs & Tastatore)==0 || (probe3d_flag & probe3d_flg_exist)==0){
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;
					}
					if(!(function_iso & P_funct))
						goto get_error;
						
					if(P_value<0 || P_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
					
					TST[(int)P_value].flag = 0;
					
					//Imposto la posizione iso teorica sul punto di inizio ricerca, la cui validità dipende dal tipo di tastatura effettuata
					TST[(int)P_value].pt_pos_iso = viso;
					
					//Se il comando definisce una posizione teorica XYZ diversa, la acquisisico
					if(function_iso & I_funct){
						TST[(int)P_value].pt_pos_iso.x = I_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_X;
					}
					if(function_iso & J_funct){
						TST[(int)P_value].pt_pos_iso.y = J_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Y;
					}
					if(function_iso & K_funct){
						TST[(int)P_value].pt_pos_iso.z = K_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Z;
					}	
					
					
					TST[(int)P_value].pt_pos_abs.x = L_xpi + TST[(int)P_value].pt_pos_iso.x;
					TST[(int)P_value].pt_pos_abs.y = L_ypi + TST[(int)P_value].pt_pos_iso.y;
					TST[(int)P_value].pt_pos_abs.z = E_zpi - TST[(int)P_value].pt_pos_iso.z;
					
					Vc.cmd = G123_ricerca_contatto_probe3d;
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(1);
					PushPosAbs();
									
					//Imposta parametri propri della G123 nel VETTORE
					G123_DATA *data = (G123_DATA*)&Vc.posx_i;
					data->attesa_ripetizione_ms = 100;
					data->velocita_fine = 1;
					data->ripetizioni = 1;
					
					if(function_iso & O_funct)
						data->ripetizioni = (int)O_value;
					if(data->ripetizioni<1) data->ripetizioni = 1;	
						
					
					if(function_iso & D_funct)
						data->attesa_ripetizione_ms = D_value;
					if(function_iso & R_funct)
						data->velocita_fine = R_value;
						
	
					//Elabora vettore come fosse G1
					analisi_vettori();
					StopElaborazioneIso();
											
					PopPosAbs();
					break;}
	
				case 124:
				case 125:{
					//Ricerca contatto con calibro lineare == G120 ma con CALIBRO
					if(!(probe_flag & probe_lineare)){
						SetFault(msg_no_dispositivo,nro_riga_iso);
						goto set_error;
					}
					
					if(!(function_iso & P_funct))
						goto get_error;
					if(P_value<0 || P_value>=MAX_TST_PUNTI){
						Fault = msg_punti_mappatura;
						goto set_error;
					}
						
					//R => compressione minima cage, default a 0.5
					if(function_iso & R_funct) function_iso &= R_funct_clear;
					else R_value = 0.5;
					pos_intermedia_cage = fabs(R_value);
					
					//Tempo di attesa prima di acquisire la posizione, default 100ms
					if(function_iso & D_funct) function_iso &= D_funct_clear;
					else D_value = 100;
					delay_lettura_probe = fabs(D_value);

					//Dopo l'ultima revisione G124 e G125 differiscono solamente per l'invio o meno del dato a Skipper (e PigrecoGold per calibrazione lente)
					// come messaggio \124
					//In data 20/07/2020 sono proprio identici!
					if(G_code==124) Vc.cmd = G124_ricerca_contatto_calibro;
					else Vc.cmd = G125_ricerca_contatto_calibro;
					
					TST[(int)P_value].flag = 0;
					
					//Imposto la posizione iso teorica sul punto di inizio ricerca
					TST[(int)P_value].pt_pos_iso = viso;
					
					//Se il comando definisce una posizione teorica XYZ diversa, la acquisisico
					if(function_iso & I_funct){
						TST[(int)P_value].pt_pos_iso.x = I_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_X;
					}
					if(function_iso & J_funct){
						TST[(int)P_value].pt_pos_iso.y = J_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Y;
					}
					if(function_iso & K_funct){
						TST[(int)P_value].pt_pos_iso.z = K_value;
						TST[(int)P_value].flag |= FLG_TST_POS_ISO_Z;
					}	
					
					TST[(int)P_value].pt_pos_abs.x = L_xpi + TST[(int)P_value].pt_pos_iso.x;
					TST[(int)P_value].pt_pos_abs.y = L_ypi + TST[(int)P_value].pt_pos_iso.y;
					TST[(int)P_value].pt_pos_abs.z = E_zpi - TST[(int)P_value].pt_pos_iso.z;
					
					Feed_Rate();
					if(Flag_Rotazione) Rotazione_XY(1);

					PushPosAbs();
					
					analisi_vettori();
					StopElaborazioneIso();
						
					PopPosAbs();
					break;}
					
// --- MODIFICA	POS. INIZIALI


				case 1001:
					if(function_iso & X_funct) 
						E_xpi =	L_xpi =	xpi = X_value;
					
					if(function_iso & Y_funct) 
						E_ypi =	L_ypi =	ypi = Y_value;
					
					if(function_iso & H_funct) {
						zpi+=(zam-H_value);			// aggiorna discesa Z
						E_zpi =	zpi;
						zam = Ram + H_value;		// aggiorna spessore materiale
					}
					if(function_iso & Z_funct) 
						E_zpi =	zpi = Z_value;
					
					if(function_iso & A_funct) 
						E_api =	api = A_value;
					
					if(function_iso & B_funct) 
						E_bpi =	bpi = B_value;
					
					function_iso &= ~(X_funct|Y_funct|Z_funct|H_funct|A_funct|B_funct);
					break;
			}

		if(function_iso & other_G_funct) {
			function_iso &= other_G_funct_clear;
			G_code = other_G_code;
			function_iso |= G_funct;
		}
	} // while (function_iso);

	return;

get_error:
	SetFault(msg_alm_riga_iso,nro_riga_iso);
	
set_error:
	status &= clear_stato_run;
	request	= rq_pause;

}

// ------------------------------------------

segment("pm_sdram") void Epi_Update(void) {

	Vc.xid = E_xpi;
	Vc.yid = E_ypi;
	Vc.zid = E_zpi;
	Vc.aid = E_api;
	Vc.bid = E_bpi;
	Vc.cid = E_cpi;
	Vc.vid = E_vpi;
	Vc.wid = E_wpi;
	
	Vc.auxfloat = zam;
	Vc.auxint = T_value;
	
	Insert_Vector(update_Epi);
}


// -----------------------------------------------------------
//	acq_valore_float()
//
//	ritorna un valore float dalla conversione
//	della stringa numerica passata come puntatore;
//	la stringa viene terminata dal primo carattere non numerico
// -----------------------------------------------------------

segment("seg_pmco1") bool acq_valore_float(float *dest) {

	char	buf[BUF_SIZE];
	
	*dest = 0;

    int i =	0;

	do {
		isof_pnt_out++;				// legge la stringa numerica
		isof_chr_out++;
		if(isof_pnt_out >= isof_end){
			isof_pnt_out = iso_fifo;
		}
		buf[i] = *isof_pnt_out;
		i++;
	} while	(i<BUF_SIZE &&((*isof_pnt_out	== '.')	|| (*isof_pnt_out == '-') || ((*isof_pnt_out >=	'0') &&	(*isof_pnt_out <= '9'))));
	//Arretra di una posizione e termina la stringa
	i--;
	buf[i] = 0;

	if(i>0) *dest = atof(buf);
	return i>0;
}


segment("pm_sdram") bool acq_valore_float_ptr(float *dest,char* source) {
	char	buf[BUF_SIZE];
	*dest = 0;
    int i =	0;
	while(i<BUF_SIZE-1 && ((*source	== '.')	|| (*source == '-') || ((*source >=	'0') &&	(*source <= '9')))){
		// legge la stringa numerica
		buf[i] = *source;
		i++;
		source++;
	} 
	//Arretra di una posizione e termina la stringa
	buf[i] = 0;

	if(i>0) *dest = atof(buf);
	return i>0;
}


segment("seg_pmco1") int acq_valore_int(void) {

	char	buf[BUF_SIZE];

    int i =	0;

	do {
		isof_pnt_out++;				// legge la stringa numerica
		isof_chr_out++;
		if(isof_pnt_out == isof_end) isof_pnt_out = iso_fifo;
		buf[i] = *isof_pnt_out;
	i++;
	} while	(i<BUF_SIZE && ((*isof_pnt_out	== '.')	|| (*isof_pnt_out == '-') || ((*isof_pnt_out >=	'0') &&	(*isof_pnt_out <= '9'))));

	buf[i-1] = 0x00;		// termina la stringa

	return (atoi(buf));
}

// --------------------------------------------------

segment("pm_sdram") void Feed_Rate(void) {

	if(function_iso & F_funct) {
		function_iso &= F_funct_clear;
		Vc.auxint = F_feed_rate;
		if(velocita_probe_lineare==0)
			Vc.auxfloat = F_value / 60.0;
		else
			Vc.auxfloat = velocita_probe_lineare /	60.0;
	}
	if(function_iso & S_funct) {
		function_iso &= S_funct_clear;
		Vc.s_auxint = S_spindle_speed;
		Vc.s_auxfloat = S_value;
	}
}


// --------------------------------------------------


segment("pm_sdram") void Drill_cycle_G83(void) {

	float	Z_parziale, Z_precedente;

	if(Z_foratura < Q_foratura) Q_foratura = Z_foratura;
	Z_parziale = Q_foratura;
	Z_precedente = -R_foratura;

	Vc.cmd = linear_jump;		// rapido in pos XYAB
	analisi_vettori();

ciclo83:
	function_iso = Z_funct;		// rapido in pos Z = piano di ritorno
	Z_value = R_foratura;
	Vc.cmd = linear_jump;
	analisi_vettori();

	function_iso = Z_funct;		// rapido in pos Z = precedente passata
	Z_value = -Z_precedente;
	Vc.cmd = linear_jump;
	analisi_vettori();

	function_iso = Z_funct;		// muove in pos Z = passata corrente
	Z_value = -Z_parziale;
	Vc.cmd = linear_move;
	analisi_vettori();

	Z_precedente = Z_parziale;
	if(Z_parziale < Z_foratura) {
		Z_parziale += Q_foratura;
		if(Z_parziale > Z_foratura) Z_parziale = Z_foratura;
		goto ciclo83;
	}

	function_iso = Z_funct;		// rapido in pos Z = piano di ritorno
	Z_value = R_foratura;
	Vc.cmd = linear_jump;
	analisi_vettori();
}


// --------------------------------------------------


segment("pm_sdram") void Drill_cycle_G81(void) {

	Vc.cmd = linear_jump;		// rapido in pos XYAB
	analisi_vettori();

	function_iso = Z_funct;		// rapido in pos Z = piano di ritorno
	Z_value = R_foratura;
	Vc.cmd = linear_jump;
	analisi_vettori();

	function_iso = Z_funct;		// rapido in pos Z = 0
	Z_value = 0.0;
	Vc.cmd = linear_jump;
	analisi_vettori();

	function_iso = Z_funct;		// muove in pos Z = Q_foratura
	Z_value = -Z_foratura;
	Vc.cmd = linear_move;
	analisi_vettori();

	function_iso = Z_funct;		// rapido in pos Z = piano di ritorno
	Z_value = R_foratura;
	Vc.cmd = linear_jump;
	analisi_vettori();
}


// -----------------------------------------------------------------

// gestione multi mandrino
// ritorna 1 se numero di torretta errato
// ritorna 1 se il mandrino non è abilitato
// aggiorna gli offset XYZ
// se la pos. corrente di Z (Z_abs) è più bassa della nuova E_zpi
// si inventa un G0 Z(abs(ps1-ps2))

segment("pm_sdram") int Cambio_Ut_MM(void) {
	double preset_iso = 0;
	if(function_iso & L_funct)
		preset_iso = L_value;
		
	int m = T_value -1;
	if(m<0	|| m>3)	return (Fault = msg_nro_torretta_errato);

	if(!(MMandrino[m].abm & 0x01))	return(Fault = msg_nro_torretta_errato);

	if(preset_iso) MMandrino[m].preset = preset_iso;
	
	E_xpo =	MMandrino[m].xpos;
	E_ypo =	MMandrino[m].ypos;
	E_xpi =	L_xpi +	E_xpo;
	E_ypi =	L_ypi +	E_ypo;
	E_preset = MMandrino[m].preset;
	E_zpi =	E_preset - zam;

	if(vabs.z > E_zpi) {
		function_iso |=	G_funct;
		G_code = 0;
		function_iso |=	Z_funct;
		Z_value	= E_zpi;
		Vc.cmd = linear_jump;
		analisi_vettori();
	}

	Vc.auxint = MMandrino[m].neb;
	Insert_Vector(spray_set);
	return 0;
}


// -----------------------------------------------------------------
// se il cu e' abilitato, controlla che il cono sia inserito
// e che la torretta selezionata sia diversa da quella corrente (ntc);
// se sono uguali non crea il vettore di cambio cu.

segment("pm_sdram") int Cambio_Ut_ATC(void) {
	char	* p;
	double preset_iso = 0;
	
	
	if(function_iso & L_funct)
		preset_iso = L_value;
	

	int m = T_value;
	
	if(m == 0){
		//Deposito cono	
		if(E_sdc) {
			Insert_Vector(UCM_OFF);		// arresta gruppo mandrino
			if(E_sdc){
				Seq_Cambio_Utensile_GetAbs(M_DEPOSITO_UT, E_ntc, T_value);
				SetPosAbs(Az,0);
			}
			E_sdc = 0;
			E_ntc = T_value = -1;
			Insert_Vector(M06_deposit_tool);
		}
		
		E_xpo =	E_ypo =	0.0;
		E_xpi =	L_xpi +	E_xpo;
		E_ypi =	L_ypi +	E_ypo;
		E_preset = 0;
		E_zpi =	0;
		return 0;
	}
	
	if(m<1 || m>nmt) return (Fault = msg_nro_torretta_errato);

	// controllo integrità lastra
	if(ciu) {
		if(!cld) {
			if(Lastre[ciu]){
				request = rq_stop_run;
				return 0;
			}
		}
	}

	// controllo integrità utensile
	
	if(Mag_Utensili[m].integro) {
		int i=0;
		while(1<=m && m<=nmt && i<nmt && Mag_Utensili[m].integro && Mag_Utensili[m].gemello){
			m = Mag_Utensili[m].gemello;
			i++;
		}
	
		if(1<=m && m<=nmt &&!Mag_Utensili[m].integro) {
			T_value_f = T_value = m;
			Vc.auxint = T_value;
			Insert_Vector(T_turret);
		}
		else {
			sprintf((msg_testi[msg_check_tool-1])[lng],"T%.2d", T_value);
			p = (msg_testi[msg_check_tool-1])[lng];
			p+=3;
			*p = 0x20;
			Fault = msg_check_tool;
			Send_Iparm(-1, RxTx_bch);
			if(ciu) Lastre[ciu] = 1;
			request = rq_stop_run;
		}
	}

	if(!E_sdc || (E_ntc != T_value)) {

		Insert_Vector(UCM_OFF);		// arresta gruppo mandrino

		if(E_sdc)
			Seq_Cambio_Utensile_GetAbs(M_CAMBIO_UT, E_ntc, T_value);
		else	
			Seq_Cambio_Utensile_GetAbs(M_PRELIEVO_UT, E_ntc, T_value);
			
		E_sdc = 1;
		E_ntc = T_value;
		
		Insert_Vector(M06_change_tool);
	}
	else {
		if(E_nuc >= 96) {

			Insert_Vector(UCM_OFF);	// arresta gruppo mandrino

			if(vabs.z != 0.0) {
				function_iso |= G_funct;
				G_code = 0;
				function_iso |= Z_funct;
				Z_value = 0.0;
				last_G_code = 52;
				Vc.cmd = linear_jump;
				analisi_vettori();
			}
		}
	}

	if(preset_iso) Mag_Utensili[m].preset=preset_iso;
	
	E_xpo =	E_ypo =	0.0;
	E_xpi =	L_xpi +	E_xpo;
	E_ypi =	L_ypi +	E_ypo;
	E_preset = Mag_Utensili[m].preset;
	E_zpi =	E_preset - zam;
	return 0;
}


segment("pm_sdram") int Cambio_Ut_MonoMandrino(void) {
	double preset_iso = 0;
	if(function_iso & L_funct)
		preset_iso = L_value;

	E_xpo = E_ypo = 0.0;
	E_xpi = L_xpi + E_xpo;
	E_ypi = L_ypi + E_ypo;
	if(preset_iso)
		E_preset = preset_iso;
	else
		E_preset = zpi;
	E_zpi = E_preset - zam;
	return 0;
}

// -----------------------------------------------------------------


segment("pm_sdram") void ArrestoGruppoMandrino(void){
	
	switch(E_gmc){
	case UC_DIASTD_C:
	case UC_DIACU:
		SetPosAbs(Ac,0);
		break;
		
	case UC_DIASTD_A:
		SetPosAbs(Aa,0);
		break;
		
	case UC_DIASTD_B:
		SetPosAbs(Ab,0);
		break;
		
	case UC_DIALAMA:
		Sequenza_Lama_GetAbs(M_ARRESTO_LAMA);
		break;
		
	}
	Insert_Vector(UCM_OFF);	// arresta gruppo mandrino
}

segment("pm_sdram") int Cambio_Gruppo_Mandrino(void) {
	
	if(E_ngm != E_gmc) ArrestoGruppoMandrino();

	switch(E_ngm) {

	case UC_SPINDLE:
		if(cgm == TGM_MONO)
			return Cambio_Ut_MonoMandrino();
		if(cgm == TGM_ATC)
			return(Cambio_Ut_ATC());
		break;

		case UC_MSPINDLE:
		case UC_MPNEUSPINDLE:
			return(Cambio_Ut_MM());

		case UC_DIASTD_C:
		case UC_DIALAMA:
		case UC_DIASTD_A:
		case UC_DIASTD_B:
			E_xpo = oxd;				// modifico pos iniziali
			E_ypo = oyd;
			E_xpi = L_xpi + E_xpo;
			E_ypi = L_ypi + E_ypo;
			E_preset = pdz;
			E_zpi = E_preset - zam;
			
			//04-11-2024 Aggiungo gestione utensile acs per la diastandard, non lo faccio per la lama per
			//evitare cambio anomalo di behaviour
			switch(E_ngm) {
				case UC_DIASTD_C:
				case UC_DIASTD_A:
				case UC_DIASTD_B:
					Load_Turret_ACS();
					break;
			}
			
			//Elabora anche avvio dia/lama, lo deve fare qui perchè
			//l'avvio lama viene effettuato sull'M3, ma in get_iso
			//su M3 avrà già E_gmc==E_ngm
			if(E_ngm==UC_DIALAMA && E_ngm != E_gmc) Sequenza_Lama_GetAbs(M_AVVIO_LAMA);

			Vc.auxint = neb;
			Insert_Vector(spray_set);
			return 0;

		case UC_DIACU:
			return(Cambio_Ut_Diacu());


		case UC_SATINATRICE:
		case UC_GUILLOCHER:
		
			Load_Turret_ACS();

			Insert_Vector(change_tool_sat);	// cambia utensile satinatrice
			SetPosAbs(Az,0);

			E_xpo = satin_X;				// modifico pos iniziali
			E_ypo = satin_Y;
			E_xpi = L_xpi + E_xpo;
			E_ypi = L_ypi + E_ypo;

			E_nus = T_value;
			// associa zpi al valore di preset
			if(E_nus == 20) E_preset = satin_Z20;
			else if(E_nus == 21) E_preset = satin_Z21;
			else if(E_nus == 22) E_preset = satin_Z22;
			else if(E_nus == 23) E_preset = satin_Z23;
			
			E_zpi = E_preset - zam;
			break;
			
		case UC_CUSTOM_TOOL:
			E_nuc  = T_value;
			E_xpo = custom_tool[E_nuc-40].offset_x;				// modifico pos iniziali
			E_ypo = custom_tool[E_nuc-40].offset_y;
			E_xpi = L_xpi + E_xpo;
			E_ypi = L_ypi + E_ypo;
			E_preset = custom_tool[E_nuc-40].preset;
			// associa zpi al valore di preset
			E_zpi = E_preset - zam;
			
			//Svincola Z
			if(vabs.z != 0.0) {
				Vc.flag_assi = zmove_c;
				Vc.zid = Z_value = 0;
				Insert_Vector(G52);	
				SetPosAbs(Az,0);
			}
			
			//Inserisce indicazione del cambio utensile (effettua DW in exec_iso se definito)
			Vc.auxint = E_nuc;
			Insert_Vector(M06_custom_tool);
			break;
	}
	return 0;
}


segment("pm_sdram") int Imposta_Gruppo_Mandrino(void) {
	double preset_iso = 0;
	if(function_iso & L_funct)
		preset_iso = L_value;

	switch(E_ngm) {

	case UC_SPINDLE:
		if(cgm == TGM_MONO){
			E_xpo = E_ypo = 0.0;
			E_xpi = L_xpi + E_xpo;
			E_ypi = L_ypi + E_ypo;
			if(preset_iso)
				E_preset = preset_iso;
			else
				E_preset = zpi;
			E_zpi = E_preset - zam;
			return 0;
		}
		else if(cgm == TGM_ATC){
			int m = T_value;
			if(m == 0){
				E_xpo =	E_ypo =	0.0;
				E_xpi =	L_xpi +	E_xpo;
				E_ypi =	L_ypi +	E_ypo;
				E_preset = 0;
				E_zpi =	0;
				return 0;
			}
			if(m<1 || m>nmt) return msg_nro_torretta_errato;
			if(preset_iso) Mag_Utensili[m].preset=preset_iso;
			E_xpo =	E_ypo =	0.0;
			E_xpi =	L_xpi +	E_xpo;
			E_ypi =	L_ypi +	E_ypo;
			E_preset = Mag_Utensili[m].preset;
			E_zpi =	E_preset - zam;
			return 0;	
		}
		break;

	case UC_MSPINDLE:
	case UC_MPNEUSPINDLE:{
		int m = T_value -1;
		if(m<0	|| m>3)	return (Fault = msg_nro_torretta_errato);
		if(!(MMandrino[m].abm & 0x01))	return(Fault = msg_nro_torretta_errato);
		if(preset_iso) MMandrino[m].preset = preset_iso;
		E_xpo =	MMandrino[m].xpos;
		E_ypo =	MMandrino[m].ypos;
		E_xpi =	L_xpi +	E_xpo;
		E_ypi =	L_ypi +	E_ypo;
		E_preset = MMandrino[m].preset;
		E_zpi =	E_preset - zam;
		return 0;
		}

	case UC_DIASTD_C:
	case UC_DIALAMA:
	case UC_DIASTD_A:
	case UC_DIASTD_B:
		E_xpo = oxd;				// modifico pos iniziali
		E_ypo = oyd;
		E_xpi = L_xpi + E_xpo;
		E_ypi = L_ypi + E_ypo;
		E_preset = pdz;
		E_zpi = E_preset - zam;
		return 0;

	case UC_DIACU:{
		E_nud = T_value;		// cambia utensile in uso
		E_xpo = oxd;				// modifico pos iniziali
		E_ypo = oyd;
		E_xpi = L_xpi + E_xpo;
		E_ypi = L_ypi + E_ypo;
		// associa zpi al valore di preset
		if(T_value == 96) E_preset = pd1;
		if(T_value == 97) E_preset = pd2;
		if(T_value == 98) E_preset = pd3;
		E_zpi = E_preset - zam;
		return 0;
		}
		
	case UC_SATINATRICE:
	case UC_GUILLOCHER:
		E_xpo = satin_X;				// modifico pos iniziali
		E_ypo = satin_Y;
		E_xpi = L_xpi + E_xpo;
		E_ypi = L_ypi + E_ypo;
		E_nus = T_value;
		// associa zpi al valore di preset
		if(E_nus == 20) E_preset = satin_Z20;
		else if(E_nus == 21) E_preset = satin_Z21;
		else if(E_nus == 22) E_preset = satin_Z22;
		else if(E_nus == 23) E_preset = satin_Z23;
		E_zpi = E_preset - zam;
		break;
		
	case UC_CUSTOM_TOOL:
		E_nuc  = T_value;
		E_xpo = custom_tool[E_nuc-40].offset_x;				// modifico pos iniziali
		E_ypo = custom_tool[E_nuc-40].offset_y;
		E_xpi = L_xpi + E_xpo;
		E_ypi = L_ypi + E_ypo;
		E_preset = custom_tool[E_nuc-40].preset;
		// associa zpi al valore di preset
		E_zpi = E_preset - zam;
		break;
	}
	return 0;
}


segment("pm_sdram") int Reimposta_Preset_Utensile(void){

	switch(E_gmc) {

		case UC_SPINDLE:

			if(cgm == TGM_MONO) {
				E_preset = zpi;
				E_zpi = E_preset - zam;
				return 1;
			}
			if(cgm == TGM_ATC) {
				if(E_nuc<0) return 0;
				E_preset = Mag_Utensili[E_nuc].preset;
				E_zpi =	E_preset - zam;
				return 1;
			}
			break;

		case UC_MSPINDLE:
		case UC_MPNEUSPINDLE:
			if(E_nuc<0) return 0;
			E_preset = MMandrino[E_nuc].preset;
			E_zpi =	E_preset - zam;
			return 1;
			
		case UC_DIASTD_C:
		case UC_DIALAMA:
		case UC_DIASTD_A:
		case UC_DIASTD_B:
			E_preset = pdz;
			E_zpi = E_preset - zam;
			return 1;
			
		case UC_DIACU:
			// associa zpi al valore di preset
			if(E_nud == 96) E_preset = pd1;
			else if(E_nud == 97) E_preset = pd2;
			else if(E_nud == 98) E_preset = pd3;
			else return 0;
			E_zpi = E_preset - zam;
			return 1;
			
		case UC_SATINATRICE:
		case UC_GUILLOCHER:
			if(E_nus == 20) E_preset = satin_Z20;
			else if(E_nus == 21) E_preset = satin_Z21;
			else if(E_nus == 22) E_preset = satin_Z22;
			else if(E_nus == 23) E_preset = satin_Z23;
			else return 0;
			E_zpi = E_preset - zam;
			return 1;
			
		case UC_CUSTOM_TOOL:
			E_preset = custom_tool[E_nuc-40].preset;
			E_zpi = E_preset - zam;
			break;
	}
	return 0;
}

//Prelevo dell'utensile predefinito per l'utilizzo degli accessori:
//richiamato dalla selezione della diamantatrice, lama, minidia, satinatrice, martellatore
//carica l'utensile predefinito se specificato, lascia l'utensile corrente, oppure lo scarica
segment("pm_sdram") void Load_Turret_ACS(void) {

	if(cgm == TGM_ATC) {
		//Disabilitato deposito cono (upa<0) per rischio di sporcare il mandrino!
		if(upa_iso>0 && E_ntc != upa_iso){
			//Cambia il cono
			Vc.auxint = upa_iso;
			Insert_Vector(T_turret);
			Seq_Cambio_Utensile_GetAbs(M_CAMBIO_UT, E_ntc, upa_iso);
			E_ntc = upa_iso;
			E_sdc = 1;
			Insert_Vector(M06_change_tool);
		}
		//else, upa==0, lascia l'utensile corrente
	}
	return;
}

// -----------------------------------------------------------------
// Aggiorna centro di rotazione assi

segment("pm_sdram") void Aggiorna_Centro_Rotazione(void) {

	if(T_value >= 96 && T_value <= 99) {

		vcxa = cxa + oxd;
		vcya = cya + oyd;

		switch (T_value) {
			case 96:
				vcza = pd1;
				break;

			case 97:
				vcza = pd2;
				break;

			case 98:
				vcza = pd3;
				break;

			case 99:
				vcza = pdz;
				break;
		}
	}

	else {
		vcxa = cxa;
		vcya = cya;
		vcza = cza;

		if(cgm == TGM_ATC) vcza = Mag_Utensili[ntc].preset;
	}
}


segment("pm_sdram") bool RemoveIsoChar(){
	if(isof_pnt_in==isof_pnt_out)
		return false;
	
	isof_pnt_out++;
	if(isof_pnt_out >= isof_end){
		isof_pnt_out = iso_fifo;
	}
	return true;
}

segment("pm_sdram") void SkipIsoLine(bool skip_cr){
	int i=0;
	while(*isof_pnt_out != 0x0d){
		RemoveIsoChar();
		i++;
	}
	if(skip_cr){
		RemoveIsoChar();
	}
}


segment("pm_sdram") bool StrEqualNoCase(char const *a, char const *b)
{
	if(!a && !b) return true;
	if(!a || !b) return false;
    while(*a && *b){
    	if(tolower(*a)!=tolower(*b)) return false;
    	a++;
    	b++;
    }
    return *a == *b;
}

segment("pm_sdram") bool StrIsoEqualNoCase(char const *str){

	char *loc_isof_pnt_out = isof_pnt_out;

	if(!loc_isof_pnt_out && !str) return true;
	if(!loc_isof_pnt_out || !str) return false;
	
    while(*str && isof_pnt_in!=loc_isof_pnt_out){
    	if(tolower(*str)!=tolower(*loc_isof_pnt_out))
    		return false;
    	str++;
		loc_isof_pnt_out++;
		if(loc_isof_pnt_out >= isof_end)
			loc_isof_pnt_out = iso_fifo;
	
    }
    //Se arriva qui allora str è finita o isof_pnt_in==loc_isof_pnt_out
    if(*str) return false;
    //E' finita str, quindi il confronto è andato a buon fine, controlla solo che i prossimo carattere in loc_isof_pnt_out non sia alfabetico
    if(isof_pnt_in!=loc_isof_pnt_out){
    	char c= *loc_isof_pnt_out;
    	if('A'<=c && c<='z')
    		//Le memoria iso conteneva ancora caratteri validi!
    		return false;
    }
    return true;
}


segment("pm_sdram") void StopElaborazioneIso(void){
	stop_elab_iso = 1;
}

segment("pm_sdram") void AvviaElaborazioneIso(void){
	stop_elab_iso = 0;
}

