#include <def21065l.h>
#include <asm_sprt.h>
#include <signal.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "Bolina.h"
#include "RxTx.h"
#include "Reference.h"


//---------------------------------------------------
//-													-
//-			GESTIONE SEQUENZE DI HOME				-
//-													-
//---------------------------------------------------

segment("dm_sdram") SUBPROGRAM_DATA HomeProgData;
segment("dm_sdram")	int SensoriBascule;
segment("dm_sdram")	int flag_check_sens_aux;

extern char** msg_testi[];
extern char* txt_home[];

int CheckSensAux(POS_ASSI_DATA *data);
void AsseinHome(int asse);
void Home_Azzera_Pos_Assi(int asse);
void ClearPosAssiData(POS_ASSI_DATA *data);

#define PresenzaAsse(a) ((Vx[a].Pa & pa_presenza)!=0)

segment("pm_sdram") int	Home_Sequence(int funct){
	
	return Subprogram_Start(funct,
		&HomeProgData,
		Seq_Homing,
		chk_emergenza|chk_selettore|chk_drive|chk_user,
		0,0,
		true);
	
}

segment("pm_sdram") int Seq_Homing(SUBPROGRAM_DATA *subp) {

	int		i, m;
	char	*p;

	switch (subp->phase)	{

		case 0:
			return Subprogram_GetLine(subp);

		case 701:		// movimento rapido assi XYZABC
			if((status & pos_home) && (status & stato_inattivo)) {
				m = 0;
				if((subp->function & X_funct)!=0 && PresenzaAsse(Ax)) {
					m |= xmove_c;
					posX = subp->X_value;
				}

				if((subp->function & Y_funct)!=0 && PresenzaAsse(Ay)) {
					m |= ymove_c;
					posY = subp->Y_value;
				}

				if((subp->function & Z_funct)!=0 && PresenzaAsse(Az)) {
					m |= zmove_c;
					posZ = subp->Z_value;
				}

				if((subp->function & A_funct)!=0 && PresenzaAsse(Aa)) {
					m |= amove_c;
					posA = subp->A_value;
				}

				if((subp->function & B_funct)!=0 && PresenzaAsse(Ab)) {
					m |= bmove_c;
					posB = subp->B_value;
				}

				if((subp->function & C_funct)!=0 && PresenzaAsse(Ac)) {
					m |= cmove_c;
					posC = subp->C_value;
				}

				if((subp->function & W_funct)!=0 && PresenzaAsse(Aw)) {
					m |= wmove_c;
					posW = subp->W_value;
				}

				subp->save_vxr = vxr;
				if(subp->function & F_funct) vxr = subp->F_value / 60.0;

				if(m) Pos_assi(m);

				vxr = subp->save_vxr;
			}

			subp->phase = 0;
			break;


// --------------------------------------------------------------

		case 702:		// homing su sensore induttivo: ridirezione su comando comune
			subp->phase = 440;
			break;

// --------------------------------------------------------------


		case 703:		// distanza dello zero encoder
			
			Send_Err_Assi();	// invia errore assi	
		
			for (i=0; i<HMA; i++) {
				if(!(Vx[i].Pa)) continue;	// presenza asse?
				if(!BitTest(Vx[i].Pe,pe_presenza_enc)) continue;	// presenza encoder?
				if(!BitTest(Vx[i].Pe,pe_azz_enc)) continue;	// azzeramento su encoder?

				float tmp = (float)Vx[i].Ezpos * Vx[i].Fix;

				m=sprintf(usb_buf, "\\xze=%.3f\r\n", tmp);
				usb_buf[1] = Vx[i].Sa;
				Write_stringa(usb_buf,m);
			}

			subp->phase = 0;
			break;


// --------------------------------------------------------------


		case 704:{		// recupero distanza da zero encoder
		
			for (i=0; i<HMA; i++) Home_Azzera_Pos_Assi(i);
		
			//Riabilita sempre il controllo zero encoder per gli assi movimentati durante il recupero posizione altrimenti rischio di non vedere
			//eventuali problemi di movimento!!
			CheckEncoderOn(subp->function);
		
			int flag_assi = 0;
			//Verifica quali assi deve muovere
			for (i=0; i<HMA; i++) {
				Vx[i].Iflag = 0;
				if(!(Vx[i].Pa)) continue;			// presenza asse?
				if(!BitTest(Vx[i].Pe,pe_presenza_enc)) continue;	// presenza encoder?
				if(!BitTest(Vx[i].Pe,pe_azz_enc)) continue;	// azzeramento su encoder?
				if(Vx[i].Ez == 0.0) continue;		// errore di azzeramento nullo?
				flag_assi|=(xmove_c<<i);
			}
			if(flag_assi & xmove_c)posX=-fabs(Vx[Ax].Ez)*Vx[Ax].Cfq;
			if(flag_assi & ymove_c)posY=-fabs(Vx[Ay].Ez)*Vx[Ay].Cfq;
			if(flag_assi & zmove_c)posZ=-fabs(Vx[Az].Ez)*Vx[Az].Cfq;
			if(flag_assi & amove_c)posA=-fabs(Vx[Aa].Ez)*Vx[Aa].Cfq;
			if(flag_assi & bmove_c)posB=-fabs(Vx[Ab].Ez)*Vx[Ab].Cfq;
			if(flag_assi & cmove_c)posC=-fabs(Vx[Ac].Ez)*Vx[Ac].Cfq;
			if(flag_assi & vmove_c)posV=-fabs(Vx[Av].Ez)*Vx[Av].Cfq;
			if(flag_assi & wmove_c)posW=-fabs(Vx[Aw].Ez)*Vx[Aw].Cfq;

			
			if(flag_assi){
				float save_vxr = vxr;
				vxr = 50.0;
				
				if(subp->function & F_funct)
					vxr = subp->F_value;
				
				Pos_assi_relativa(flag_assi,false);
				vxr=save_vxr;
			}
			//Stampa la posizione degli encoder a scopo di debug
			for (i=0; i<HMA; i++) {
				if(!(Vx[i].Pa)) continue;	// presenza asse?
				if(!BitTest(Vx[i].Pe,pe_presenza_enc)) continue;	// presenza encoder?
				if(!BitTest(Vx[i].Pe,pe_azz_enc)) continue;	// azzeramento su encoder?
				
				float tmp = ((float)Vx[i].Ngiri * Vx[i].Pv) + (float)Vx[i].Epos * Vx[i].Fie;	
				m=sprintf(usb_buf, "\\xre=%.3f\r\n", tmp);
				usb_buf[1] = Vx[i].Sa;
				Write_stringa(usb_buf,m);				
			}

			for (i=0; i<HMA; i++) Home_Azzera_Pos_Assi(i);
			
			subp->phase = 0;
			break;
		}

// --------------------------------------------------------------


		case 705:		// assi di rotazione in pos. 0
			i = 0;
			if((subp->function & A_funct) && PresenzaAsse(Aa)) i |= amove_c;
			if((subp->function & B_funct) && PresenzaAsse(Ab)) i |= bmove_c;
			if((subp->function & C_funct) && PresenzaAsse(Ac)) i |= cmove_c;
			if((subp->function & W_funct) && PresenzaAsse(Aw)) i |= wmove_c;
			if((subp->function & V_funct) && PresenzaAsse(Av)) i |= vmove_c;
			
			posA = p0A;
			posB = p0B;
			posC = p0C;
			posW = p0W;
			posV = p0V;

			if(i){
				subp->save_vxr = vxr;
				if(subp->function & F_funct) vxr = subp->F_value / 60.0;
				Pos_assi(i);
				vxr = subp->save_vxr;
			}
			
			if(subp->function & A_funct) Home_Azzera_Pos_Assi(Aa);
			if(subp->function & B_funct) Home_Azzera_Pos_Assi(Ab);
			if(subp->function & C_funct) Home_Azzera_Pos_Assi(Ac);
			if(subp->function & W_funct) Home_Azzera_Pos_Assi(Aw);
			if(subp->function & V_funct) Home_Azzera_Pos_Assi(Av);
			
			//Abilita controllo encoder
			CheckEncoderOn(subp->function & (A_funct|B_funct|C_funct|W_funct|V_funct));
			
			subp->phase = 0;
			break;


// --------------------------------------------------------------


		case 706:{		// homing su zero encoder
	
		
			for (i=0; i<HMA; i++) Vx[i].Iflag = 0;
			IntFA= (char*)&GoHome_int;
			Ve = vlh;
			
			float velocita = 200;
			if(subp->function & F_funct)
				velocita = subp->F_value/60.;

			//Per convenienza interpreta la F espressa nel sottoprogramma in unita/min in unita/s per 
			//gli assi di rotazione, che altrimenti si muoverebbero molto lentamente
			if((subp->function & A_funct) && (Vx[Aa].Pa & pa_presenza)) AsseinHomeZeroEncoder(Aa,velocita*((subp->function & F_funct)?60:1),true);
			if((subp->function & B_funct) && (Vx[Ab].Pa & pa_presenza)) AsseinHomeZeroEncoder(Ab,velocita*((subp->function & F_funct)?60:1),true);
			if((subp->function & W_funct) && (Vx[Aw].Pa & pa_presenza)) AsseinHomeZeroEncoder(Aw,velocita*((subp->function & F_funct)?60:1),true);
			if((subp->function & V_funct) && (Vx[Av].Pa & pa_presenza)) AsseinHomeZeroEncoder(Av,velocita*((subp->function & F_funct)?60:1),true);
			
			subp->phase += 1000;
			break;}


		case 1706:
			for (i=0; i<HMA; i++) {
				if(Vx[i].Iflag & c_move_in) return 0;
			}

			if((subp->function & A_funct) && (Vx[Aa].Pa & pa_presenza)) Home_Azzera_Pos_Assi(Aa);
			if((subp->function & B_funct) && (Vx[Ab].Pa & pa_presenza)) Home_Azzera_Pos_Assi(Ab);
			if((subp->function & W_funct) && (Vx[Aw].Pa & pa_presenza)) Home_Azzera_Pos_Assi(Aw);
			if((subp->function & V_funct) && (Vx[Av].Pa & pa_presenza)) Home_Azzera_Pos_Assi(Av);
			
			//Abilita controllo encoder
			CheckEncoderOn(subp->function & (A_funct|B_funct|W_funct|V_funct));
			
			subp->phase = 0;
			break;


// --------------------------------------------------------------


		case 707:		// richiede la conferma gohome, sempre con R o solo se home non noto
			if((subp->function & R_funct) || !(status & pos_home)) {
				//Se parametro testuale sostituisce il testo di default
				if(subp->function & STR_funct){
					clear_lcd();
					copy_string_lcd(1,1,subp->STR_value);
					snprintf(txt_home[lng],33,"%s",subp->STR_value);
				}
				
				Menu(HOME_view,0);

				while (!request) {
					Polling();
				}
				
				Menu(0,0);

				if(request != rq_home_confermato) {
					Fault = msg_stop_operatore;
					break;
				}
			}
			subp->phase = 0;
			break;

			
// --------------------------------------------------------------

			
		case 708:
			//Azzera posizione di  tutti gli assi
			for (i=0; i<HMA; i++) Home_Azzera_Pos_Assi(i);
			//Abilita controllo encoder
			CheckEncoderOn(XYZABCVW_funct);
			
			subp->phase = 0;
			break;

			
		case 709:
			//Azzera posizione asse
			if(subp->function & X_funct) Home_Azzera_Pos_Assi(Ax);
			if(subp->function & Y_funct) Home_Azzera_Pos_Assi(Ay);
			if(subp->function & Z_funct) Home_Azzera_Pos_Assi(Az);
			if(subp->function & A_funct) Home_Azzera_Pos_Assi(Aa);
			if(subp->function & B_funct) Home_Azzera_Pos_Assi(Ab);
			if(subp->function & C_funct) Home_Azzera_Pos_Assi(Ac);
			if(subp->function & W_funct) Home_Azzera_Pos_Assi(Aw);
			
			//Abilita controllo encoder
			CheckEncoderOn(subp->function);
			
			subp->phase = 0;
			break;
			
						
			
		case 710:{
			//Recupero distanza zero encoder per singoli assi
			int flag_assi = 0;
			
			//Verifica quali assi muovere
			if(subp->function & X_funct) flag_assi|=xmove_c;
			if(subp->function & Y_funct) flag_assi|=ymove_c;
			if(subp->function & Z_funct) flag_assi|=zmove_c;
			if(subp->function & A_funct) flag_assi|=amove_c;
			if(subp->function & B_funct) flag_assi|=bmove_c;
			if(subp->function & C_funct) flag_assi|=cmove_c;
			if(subp->function & V_funct) flag_assi|=vmove_c;
			if(subp->function & W_funct) flag_assi|=wmove_c;
			
			for (i=0; i<HMA; i++) {
				//Azzera posizione asse se richiesto movimento
				if(flag_assi & (xmove_c<<i)) Home_Azzera_Pos_Assi(i);
				//Verifica se può muovere l'asse
				Vx[i].Iflag = 0;
				if(	!(Vx[i].Pa) ||							// presenza asse?
					!BitTest(Vx[i].Pe,pe_presenza_enc) ||	// presenza encoder?
					!BitTest(Vx[i].Pe,pe_azz_enc) ||	// azzeramento su encoder?
					(Vx[i].Ez == 0.0))		// errore di azzeramento nullo?
					//Annullo il movimento dell'asse
					flag_assi &= ~(xmove_c<<i);
			}
			
			//Calcola il movimento da compiere
			if(flag_assi & xmove_c)posX=-fabs(Vx[Ax].Ez)*Vx[Ax].Cfq;
			if(flag_assi & ymove_c)posY=-fabs(Vx[Ay].Ez)*Vx[Ay].Cfq;
			if(flag_assi & zmove_c)posZ=-fabs(Vx[Az].Ez)*Vx[Az].Cfq;
			if(flag_assi & amove_c)posA=-fabs(Vx[Aa].Ez)*Vx[Aa].Cfq;
			if(flag_assi & bmove_c)posB=-fabs(Vx[Ab].Ez)*Vx[Ab].Cfq;
			if(flag_assi & cmove_c)posC=-fabs(Vx[Ac].Ez)*Vx[Ac].Cfq;
			if(flag_assi & vmove_c)posV=-fabs(Vx[Av].Ez)*Vx[Av].Cfq;
			if(flag_assi & wmove_c)posW=-fabs(Vx[Aw].Ez)*Vx[Aw].Cfq;

			//Abilita controllo encoder
			CheckEncoderOn(subp->function);
			
			if(flag_assi){
				float save_vxr = vxr;
				vxr = 50.0;
				
				if(subp->function & F_funct)
					vxr = subp->F_value;
				
				Pos_assi_relativa(flag_assi,false);
				vxr=save_vxr;
			
				//Stampa la posizione degli encoder a scopo di debug
				for (i=0; i<HMA; i++) {
					if(!(flag_assi & (xmove_c<<i))) continue;
					float tmp = ((float)Vx[i].Ngiri * Vx[i].Pv) + (float)Vx[i].Epos * Vx[i].Fie;	
					m=sprintf(usb_buf, "\\xre=%.3f\r\n", tmp);
					usb_buf[1] = Vx[i].Sa;
					Write_stringa(usb_buf,m);
				}

				//Azzera posizione asse degli assi movimentati
				for (i=0; i<HMA; i++){
					if(flag_assi & (xmove_c<<i)) Home_Azzera_Pos_Assi(i);
				}
			}
			
			subp->phase = 0;
			break;}

// --------------------------------------------------------------

			
		case 711:		// check tavora rotante a 0 o 180°
			if((CHK_TRS0) || (CHK_TRS180)) subp->phase = 0;
			else Fault = msg_alm_pos_trs;
			break;	
			
		case 712:		// pos. home conosciuta
			status = pos_home;
			subp->phase = 0;
			break;
								
		case 713:		// movimento rapido assi relativo XYZABCW
			m = 0;
			if(subp->function & X_funct) {
				m |= xmove_c;
				posX = Vx[Ax].Cpos * Vx[Ax].Fix + subp->X_value;
			}

			if(subp->function & Y_funct) {
				m |= ymove_c;
				posY = Vx[Ay].Cpos * Vx[Ay].Fix + subp->Y_value;
			}

			if(subp->function & Z_funct) {
				m |= zmove_c;
				posZ = Vx[Az].Cpos * Vx[Az].Fix + subp->Z_value;
			}

			if(subp->function & A_funct) {
				m |= amove_c;
				posA = Vx[Aa].Cpos * Vx[Aa].Fix + subp->A_value;
			}

			if(subp->function & B_funct) {
				m |= bmove_c;
				posB = Vx[Ab].Cpos * Vx[Ab].Fix + subp->B_value;
			}

			if(subp->function & C_funct) {
				m |= cmove_c;
				posC = Vx[Ac].Cpos * Vx[Ac].Fix + subp->C_value;
			}

			if(subp->function & V_funct) {
				m |= vmove_c;
				posV = subp->V_value;
			}

			if(subp->function & W_funct) {
				m |= wmove_c;
				posW = Vx[Aw].Cpos * Vx[Aw].Fix + subp->W_value;
			}

			subp->save_vxr = vxr;
			if(subp->function & F_funct) vxr = subp->F_value / 60.0;

			Pos_assi(m);

			vxr = subp->save_vxr;
			subp->phase = 0;
			break;
			
		case 714:		// ritorno verso sensore con rapido assi di rotazione
			if((status & pos_home) && (status & stato_inattivo)) {
				i = 0;
				posA = -p0A;
				posB = -p0B;
				posC = -p0C;
				posW = -p0W;
				posV = -p0V;
			
				if(subp->function & A_funct){
					i |= amove_c;
					posA+=-Sgn(posA)*fabs(subp->A_value);
				}
				if(subp->function & B_funct){
					i |= bmove_c;
					posB+=-Sgn(posB)*fabs(subp->B_value);
				}
				if(subp->function & C_funct){
					i |= cmove_c;
					posC+=-Sgn(posC)*fabs(subp->C_value);
				}
				if(subp->function & W_funct){
					i |= wmove_c;
					posW+=-Sgn(posW)*fabs(subp->W_value);
				}
				if(subp->function & V_funct){
					i |= vmove_c;
					posV+=-Sgn(posV)*fabs(subp->V_value);
				}
				subp->save_vxr = vxr;
				if(subp->function & F_funct) vxr = subp->F_value / 60.0;
				Pos_assi(i);
				vxr = subp->save_vxr;
			}
			subp->phase = 0;
			break;
			
		case 715:
			//Home bascule TRS su sensore magnetico: se macchina configurata come TRSM allora
			//i segnali di sensore sono una AND tra lo zero encoder (encoder a 16 imp/giro) e
			//la serie dei contatti del magnete di sicurezza. I due segnali per V e W sono sempre
			//stati cablati su IAV_port I3 e INS_port I6, per averne accesso in interrupt 
			//li associo direttamente come registro in lettura
			SensoriBascule = 0;
			for (i=0; i<HMA; i++) Vx[i].Iflag = 0;
			IntFA= (char*)&GoHome_int;	// interrupt function address
			Ve = vlh;
			if(subp->function & F_funct) Ve = subp->F_value;	//Velocità in mm/sec

			SensoriBascule = 0;
			if(CHK_SENS_V) SensoriBascule|=SENS_V;
			if(CHK_SENS_W) SensoriBascule|=SENS_W;
			
			if(subp->function & V_funct){
				if(csl == CSL_F1TRM){
					Vx[Av].Sinp = (char*)&IAV_port;
					Vx[Av].Smsk = 0x04;
				}
				else Vx[Av].Sinp = (char*)&SensoriBascule;
				AsseinHomeVel(Av,Ve, 10);
			}
			if(subp->function & W_funct){
				if(csl == CSL_F1TRM){
					Vx[Aw].Sinp = (char*)&INS_port;
					Vx[Aw].Smsk = 0x40;
				}
				else Vx[Aw].Sinp = (char*)&SensoriBascule;
				AsseinHomeVel(Aw,Ve, 10);
			}
			
			subp->phase += 1000;
			break;

		case 1715:
			if(csl != CSL_F1TRM){
				//Tiene aggiornate le posizioni dei sensori
				if(CHK_SENS_V) SensoriBascule|=SENS_V;
				else SensoriBascule&=~SENS_V;
				if(CHK_SENS_W) SensoriBascule|=SENS_W;
				else SensoriBascule&=~SENS_W;
			}
			
			for (i=0; i<HMA; i++) {
				if(Vx[i].Iflag & c_move_in) return 0;
			}

			// fissa l'errore di posizione
			if(subp->function & V_funct)
				Home_Azzera_Pos_Assi(Av);
			
			if(subp->function & W_funct)
				Home_Azzera_Pos_Assi(Aw);
			
			//Abilita controllo encoder
			CheckEncoderOn(subp->function & (W_funct|V_funct));
			
			subp->phase = 0;
			break;
			
		case 716:{	//Movimento relativo asse con limite su sensore AUX
			
			POS_ASSI_DATA data;
			ClearPosAssiData(&data);
			
			data.function = subp->function & XYZABCVW_funct;
			data.X_value = Vx[Ax].Cpos * Vx[Ax].Fix + subp->X_value;
			data.Y_value = Vx[Ay].Cpos * Vx[Ay].Fix + subp->Y_value;
			data.Z_value = Vx[Az].Cpos * Vx[Az].Fix + subp->Z_value;
			data.A_value = Vx[Aa].Cpos * Vx[Aa].Fix + subp->A_value;
			data.B_value = Vx[Ab].Cpos * Vx[Ab].Fix + subp->B_value;
			data.C_value = Vx[Ac].Cpos * Vx[Ac].Fix + subp->C_value;
			data.V_value = Vx[Av].Cpos * Vx[Av].Fix + subp->V_value;
			data.W_value = Vx[Aw].Cpos * Vx[Aw].Fix + subp->W_value;
			
			data.F_value = vxr;
			if(subp->function & F_funct){
				data.F_value = subp->F_value / 60.0;
				data.function |= F_funct;
			}
			
			data.flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_encoder | chk_user;
			data.c_routine = &CheckSensAux;
			flag_check_sens_aux = 0;
			
			//Effettua il movimento con arresto su segnale sensore attivo o fino a completamento movimento
			PosAssi(&data);
			
			//Potrebbe testare flag_check_sens_aux != 0 sapere se ha completato il movimento o se ha trovato il sensore
		
			subp->phase = 0;
			break;}
			
		default:
			//Gestione comune sottoprogrammi
			if(Subprogram_Common(subp))
				break;
		
			if(!Fault) Fault = msg_funz_indisponibile;
			break;
	}
	
	//Gestione del fault
	if(Fault) Subprogram_Fault(subp);

	return Fault;
}


segment("pm_sdram") void AsseinHomeVel(int asse,float vel_ricerca_sensore,float vel_ricerca_zero_encoder) {
	if(!(Vx[asse].Pa & pa_presenza))
		return;
		
	if(BitTest(Vx[asse].Pe,pe_presenza_enc)){
		//La durata del segnale zero encoder equivale alla durata di un impulso: posta una durata minima pari
		//a 60ms (3 x periodo di interrupt) ==> freq = 1/60us = 16Khz, imposta la velocita massima
		//di ricerca zero encoder
		float imp_unita = (float)(((long double)Vx[asse].Ni * Vx[asse].Qr) / Vx[asse].Pv);
		float freq = vel_ricerca_zero_encoder*imp_unita;
		if(freq > 16000){
			freq = 16000;
			vel_ricerca_zero_encoder = freq/imp_unita;
		}
	}
	//Usata da Ricerca_Sens per ricerca zero encoder
	Vx[asse].Aux = vel_ricerca_zero_encoder;
	Vx[asse].Vc = vin;
	Vx[asse].Sr = Vx[asse].lim_sup_i;
	Vx[asse].Ve = vel_ricerca_sensore;
	Vx[asse].Fadd = (char*)&Ricerca_Sens;
	Vx[asse].Iflag = c_move_dir | c_move_in;
}

segment("pm_sdram") void AsseinHome(int asse) {
	//Velocita di home default: ricerca encoder 10mm/s
	AsseinHomeVel(asse,vlh,10);
}

/*
Homing su zero encoder in velocita: accelera fino alla velocita di ricerca indicata (espressa in unita/s);
individuato lo zero encode decelera fino a fermarsi, quindi ricerca all'indietro lo zero a velocita ridotta,
calcolata in base alla massima frequenza rilevabile.
NB: la velocita di ricerca impostata è EFFETTIVA per l'asse in quanto il fattore di conversione utilizzato
è Vx[asse].Fxi proprio dell'asse in movimento!!!*/
segment("pm_sdram") void AsseinHomeZeroEncoder(int asse,float velocita_ricerca_unita_sec,bool azzera_pos){
	float vel_home = 10;
	
	if(!(Vx[asse].Pa & pa_presenza))
		return;
		
	if(BitTest(Vx[asse].Pe,pe_presenza_enc)){
		//La durata del segnale zero encoder equivale alla durata di un impulso: posta una durata minima pari
		//a 60ms (3 x periodo di interrupt) ==> freq = 1/60us = 16Khz, imposta la velocita massima
		//di ricerca zero encoder
		float imp_unita = (float)(((long double)Vx[asse].Ni * Vx[asse].Qr) / Vx[asse].Pv);
		float freq = vel_home*imp_unita;	//[Impulsi/sec]
		if(freq > 16000){
			freq = 16000;
			vel_home = freq/imp_unita;
		}
		freq = velocita_ricerca_unita_sec*imp_unita;
		if(freq > 16000){
			freq = 16000;
			velocita_ricerca_unita_sec = freq/imp_unita;
		}
	}
	
	if(azzera_pos)
		//Azzero la posizione asse in modo che possa valutare correttamente il movimento effettuato per la ricerca
		//dello zero encoder (verifica di non effettuare più di 2 giri)
		AzzeraPosAsse(asse);
	
	Vx[asse].Aux = vel_home;
	Vx[asse].Vc = vin;
	
	//Vx[asse].Sr = Vx[asse].lim_sup_i;
	
	if(Vx[asse].lim)
		//Asse limitato
		Vx[asse].Sr = 1.1*(Vx[asse].lim_sup_i-Vx[asse].lim_inf_i); //10% in più della massima corsa asse
	else//Asse non limitato, massimo 2 giri dell'asse (albero o vite) a valle del riduttore
		Vx[asse].Sr = 2*(float)((long double)Vx[asse].Nl * Vx[asse].Ni * Vx[asse].Qr);
		
	
	Vx[asse].Ve = velocita_ricerca_unita_sec;
	Vx[asse].Fadd = (char*)&Ricerca_Zero_Encoder;
	Vx[asse].Ezpos = Vx[asse].Cpos;	//Salva posizione corrente per limitare la ricerca a 2 giri motore
	Vx[asse].Iflag = c_move_in;
}



// -------------------------------------------------------------------------

segment("pm_sdram") void AzzeraPosAsse(int asse){

	//Disabilito controllo encoder!
	int save_ace = ace;
	int save_encoders_status = encoders_status;
	ace = 0;
	
	Vx[asse].X_pt = 0;		// azzera la posizione asse
	Vx[asse].Cpos = 0;		// azzera la posizione asse
	Vx[asse].Epos = 0;		// azzera pos encoder
	Vx[asse].Ngiri = 0;		// azzera giri
	
	//Riabilita se necessario
	ace = save_ace;
	encoders_status = save_encoders_status;	
}

segment("pm_sdram") void Home_Azzera_Pos_Assi(int asse) {
	AzzeraPosAsse(asse);
	Vx[asse].Iflag = 0;		// azzera flag interrupt
}


segment("pm_sdram") int CheckSensAux(POS_ASSI_DATA *data){
	//Verifica segnale sensore aux, ritornare != 0 se errore
	if(CHK_SENS_AUX)
		flag_check_sens_aux = 1;
	
	if(flag_check_sens_aux){
		//Ferma il movimento
		Ve = 0;
		if(Va == 0)
			//Assi fermi, resetta il flag movimento
			flag_run_int = 0;
	}
		
	return Fault;
}

segment("pm_sdram") void RecuperoPosizioneZeroEncoder(POS_ASSI_DATA *data, bool send_pos_to_host){

		
	int flag_assi = data->function;
	int i;
	if((data->function & X_funct) && VxAbi(Ax) && ((Vx[Ax].Pe & 0x03) == 0x03) && Vx[Ax].Ez!=0){
		Home_Azzera_Pos_Assi(Ax);
		data->X_value=-fabs(Vx[Ax].Ez)*Vx[Ax].Cfq;
	}
	if((data->function & Y_funct) && VxAbi(Ay) && ((Vx[Ay].Pe & 0x03) == 0x03) && Vx[Ay].Ez!=0){
		Home_Azzera_Pos_Assi(Ay);
		data->Y_value=-fabs(Vx[Ay].Ez)*Vx[Ay].Cfq;
	}
	if((data->function & Z_funct) && VxAbi(Az) && ((Vx[Az].Pe & 0x03) == 0x03) && Vx[Az].Ez!=0){
		Home_Azzera_Pos_Assi(Az);
		data->Z_value=-fabs(Vx[Az].Ez)*Vx[Az].Cfq;
	}
	if((data->function & A_funct) && VxAbi(Aa) && ((Vx[Aa].Pe & 0x03) == 0x03) && Vx[Aa].Ez!=0){
		Home_Azzera_Pos_Assi(Aa);
		data->A_value=-fabs(Vx[Aa].Ez)*Vx[Aa].Cfq;
	}
	if((data->function & B_funct) && VxAbi(Ab) && ((Vx[Ab].Pe & 0x03) == 0x03) && Vx[Ab].Ez!=0){
		Home_Azzera_Pos_Assi(Ab);
		data->B_value=-fabs(Vx[Ab].Ez)*Vx[Ab].Cfq;
	}
	if((data->function & C_funct) && VxAbi(Ac) && ((Vx[Ac].Pe & 0x03) == 0x03) && Vx[Ac].Ez!=0){
		Home_Azzera_Pos_Assi(Ac);
		data->C_value=-fabs(Vx[Ac].Ez)*Vx[Ac].Cfq;
	}
	if((data->function & W_funct) && VxAbi(Aw) && ((Vx[Aw].Pe & 0x03) == 0x03) && Vx[Aw].Ez!=0){
		Home_Azzera_Pos_Assi(Aw);
		data->W_value=-fabs(Vx[Aw].Ez)*Vx[Aw].Cfq;
	}

		
	//Riabilita sempre il controllo zero encoder per gli assi movimentati durante il recupero posizione altrimenti rischio di non vedere
	//eventuali problemi di movimento!!
	CheckEncoderOn(data->function);

	if(data->function & XYZABCVW_funct){
		data->movimento_relativo = true;
		data->salta_check_limiti = true;
		data->flag_emergenza = chk_emergenza | chk_selettore | chk_drive | chk_sensore | chk_encoder | chk_user;
		if(!(data->function & F_funct)){
			data->function |= F_funct;
			data->F_value = 50;
		}
		PosAssi(data);
	}
	
	if(send_pos_to_host){
		//Stampa la posizione degli encoder a scopo di debug
		for (i=0; i<HMA; i++) {
			if((flag_assi & (X_funct<<i))==0) continue;
			float tmp = ((float)Vx[i].Ngiri * Vx[i].Pv) + (float)Vx[i].Epos * Vx[i].Fie;	
			int m=snprintf(usb_buf,SIZEOF_USB_BUF, "\\xre=%.3f\r\n", tmp);
			usb_buf[1] = Vx[i].Sa;
			Write_stringa(usb_buf,m);
		}
	}
	
	
	for (i=0; i<HMA; i++){
		if(flag_assi & (X_funct<<i)) Home_Azzera_Pos_Assi(i);
	}
	
}

// EOF
