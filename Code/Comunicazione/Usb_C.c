//-------------------------------------------------------
//	MC_usb.c
//-------------------------------------------------------

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <sysreg.h>
#include <def21065l.h>
#include "Bolina.h"
#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"
#include "msg_usb.c"
#include "RxTx.h"
#include "Reference.h"
#include "Flash(H2).h"


void Gestione_Str_Flash(int nchar);
void Gestione_Str_Iso(int nchar);

extern char** msg_testi[];
extern char** msg_cfg[];

void Send_Vector(void);
void Consuma_Cmd(int nchar);

#define SIZE_STRINGA_CMD 600
#define SIZE_GET_BUF 50		// dimensione di Get_buf (vedi Data_C.c)

segment("dm_sdram") char	temp_buf[SIZE_STRINGA_CMD+1];	// +1 per il terminatore

//-------------------------------------------------------
segment	("pm_sdram") void Polling(void) {
	/*
	static int pollingCalls=0;
	static int timePolling = 0;
	if(pollingCalls == 0)timePolling = time_counter;
	pollingCalls++;
	if(time_counter-timePolling>2*sec){
		int callsPerSecond = (int)((float)pollingCalls*sec/(time_counter-timePolling));
		WriteHostMessage("\\war=Polling freq = %d calls per second\r",callsPerSecond);
		pollingCalls = 0;
		
	}
	*/
	
	int i;
	
	Comunica_FSB();				// i/o via FSB
	
	cmd_serial_input();			// rx/tx via USB

	Lettura_KB();				// in da tastiera
	
	Lettura_Console();			// in da console
		
	Write_Video();				// out su display
	
	Gestione_Menu();			// gestisce le diverse viste
	
	Plc_Handler(false);			// gestione eventuale del PLC (comunicazione asincrona)
	
	//Aggiornamento flag allarmi
	GestioneAllarmi();
	
	//Aggiornamento accessori
	GestioneAccessori();
	
	//Sequenze asincrone
	if(MagProgData.sequenza_attiva) Seq_Muovi_Mag(&MagProgData);
	
	// variazione del software result
	if(sw_result	!= old_sw_result) {		
		old_sw_result	= sw_result;
		Send_Iparm(sw_result,	RxTx_srs);
	}
	
	// variazione del software request
	if(sw_request	!= old_sw_request) {		
		old_sw_request	= sw_request;
		Send_Iparm(sw_request,	RxTx_srq);
	}	

	// variazione dei software registers
	for(i=0;i<NUM_SW_REGISTER;i++){
		if(sw_register[i]	!= old_sw_register[i]) {		
			old_sw_register[i]	= sw_register[i];
			int n=sprintf(usb_buf,"\\srg=%d,%d\r\n",i,sw_register[i]);
			Write_stringa(usb_buf,n);
		}
	}
	
	if(status != old_status) {	// variazione di stato
		old_status = status;
		Send_Iparm(status, RxTx_sts);
	}
	
	if(flag_fifo_iso != old_flag_fifo_iso) {		// variazione di stato
		old_flag_fifo_iso = flag_fifo_iso;
		Send_Iparm(flag_fifo_iso, RxTx_ffi);
	}
	if(Fault != old_Fault) {
		old_Fault = Fault;
		Send_Iparm(Fault, RxTx_flt);
	}
	if(Fault_p != old_Fault_p) {
		old_Fault_p = Fault_p;
		Send_Iparm(Fault_p, RxTx_flp);
	}
	if(Fault_s != old_Fault_s){
		old_Fault_s = Fault_s;
		Send_Iparm(Fault_s, RxTx_fls);
	}
	
	if(abs(time_send-time_counter)	< 200*msec) return;
	time_send=time_counter;
	
//ATTENZIONE: la sezione a seguire viene eseguita solo ogni 200msec!

	kb_led ^=led_num_lock;		// flash led sul terminale

	if(opt_term) Lcd_to_Host();	// se terminale	host attivo

	
	if(!ipa) return;			// dati	richiesti?

	if(ipa	& ipa_send_pos_assi)	Send_Pos_Assi(0);// posizione assi richiesta?
	
	if(ipa	& ipa_send_IO)	Lettura_IO();	// lettura i/o richiesta?

	if(cmi	!= old_cmi) {			// variazione di cmi
		old_cmi	= cmi;
		Send_Iparm(cmi,	RxTx_cmi);
	}

	if(nbe	!= old_nbe) {			// variazione di nbe
		old_nbe	= nbe;
		Send_Iparm(nbe,	RxTx_nbe);
	}
	
	if(Percent != old_Percent) {		// variazione di stato
		old_Percent = Percent;
		Send_Iparm(Percent, RxTx_prc);
	}

	if(vxi	!= old_vxi) {			// variazione di vxi
		old_vxi	= vxi;
		Send_Fparm(vxi,	RxTx_vxi);
	}

	if(vzi	!= old_vzi) {			// variazione di vzi
		old_vzi	= vzi;
		Send_Fparm(vzi,	RxTx_vzi);
	}

	if(vcf	!= old_vcf) {			// variazione di vcf
		old_vcf	= vcf;
		Send_Iparm(vcf,	RxTx_vcf);
		Set_Spindle_Speed();
	}

	if(xpi	!= old_xpi) {			// variazione di xpi
		old_xpi	= xpi;
		Send_Fparm(xpi,	RxTx_xpi);
	}

	if(ypi	!= old_ypi) {			// variazione di ypi
		old_ypi	= ypi;
		Send_Fparm(ypi,	RxTx_ypi);
	}

	if(zpi	!= old_zpi) {			// variazione di zpi
		old_zpi	= zpi;
		Send_Fparm(zpi,	RxTx_zpi);
	}
	
	// variazione di linear gage
	if(pos_corrente_mm_cage != old_plg) {
		old_plg = pos_corrente_mm_cage;
		i=sprintf(usb_buf, "\\plg=%.3f\r\n", old_plg);
		Write_stringa(usb_buf,i);
	}
}


//-----------------------------------------------
//
// Init_serial_input()
//
//-----------------------------------------------

segment("pm_sdram") void Init_serial_input(void) {

	int	i;

	flag_fifo_iso = 0;
	cmd_fifo_pnt = 0;							// pnt fifo cmd
	isof_pnt_in = isof_pnt_out = iso_fifo;		// pnt fifo iso
	isof_chr_in = isof_chr_out = 0;				// cnt caratteri in fifo
	isof_blk_in = isof_blk_out = 0;				// cnt blocchi in fifo
	// abilita timer per la	ricezione USB
	IntFA = (char*)&exit_int;				// indirizzo di	gestione dell'interrupt
	IntFA2 = 0;
	sysreg_bit_clr(sysreg_MODE2,TIMEN1);	// disabilita il timer
	sysreg_bit_clr(sysreg_IMASK,TMZLI);		// maschera di int
	sysreg_bit_clr(sysreg_MODE2,TIMEN0);	// disabilita il timer
	set_reg(TPERIOD0,cst_timer);
    set_reg(TPERIOD1,cst_timer);
    sysreg_bit_set(sysreg_IMASK,TMZHI);		// maschera di int
	sysreg_bit_set(sysreg_MODE2,TIMEN0);	// disabilita il timer
	sysreg_bit_set(sysreg_MODE2,TIMEN1);	// disabilita il timer

	init_addr_iso_flash = last_addr_iso_flash = isof_pnt_in;
					
	// invio n.ro byte disponibili in ricezione
	i=sprintf(usb_buf, comet_fmt, L_CMD_B);
	Write_stringa(usb_buf,i);

	
	Df_min_cr = L_CMD_B - 4000;
}


//****************************************************************************
//
// Function:   cmd_serial_input()
//
//	  Decodifica le	stringhe di caratteri.
//
//****************************************************************************
segment("pm_sdram") void cmd_serial_input(void)	{

	// controllo che il numero minimo di caratteri rimanenti nelle due fifo	sia > 10000
	// allora invio	un comando di sblocco con l'indicazione	di quanti byte trasmettere.

	if(blocco_ricevuto) {
		//Calcola memoria disponibile in fifo iso
		int char_iso = isof_pnt_in	- isof_pnt_out;
		if(char_iso<0) char_iso+=L_ISO;
		char_iso = L_ISO - char_iso;
		
		
		Df_min = L_CMD_B - cnt_char_cmd;

		if(Df_min > char_iso) Df_min = char_iso;

		if(Df_min >= 70000) {
			int i=sprintf(usb_buf, "\\nby=%i\r\n", Df_min);
			Write_stringa(usb_buf,i);		// ddt
			Df_min_cr = Df_min - 4000;
			blocco_ricevuto	= 0;
		}
	}

	if(cnt_stringa_cmd<=0 || cnt_char_cmd<=0)
		return;
	

	int nchar =	LeggiStringa(cmd_fifo,	&cmd_fifo_pnt, temp_buf,SIZE_STRINGA_CMD);	// acq.	stringa
	
	if(nchar == -1) {
		Msg_to_User(msg_err_rx_dati,1,0);
		flag_fifo_iso |= iso_recycled;
		return;
	}
	
	
	if(nchar>0){

		if(temp_buf[0] == '\\') {
			//Termina la stringa
			temp_buf[nchar] = 0x00;
			Gestione_Str_Cmd(temp_buf,nchar);		// gestione stringhe comandi
			return;
		}

		if(flash_prg == 1) {
			if(temp_buf[0] == ':') {
				Gestione_Str_Flash(nchar);	// gestione stringhe flash
			}
			return;
		}
	}


	if(nchar>=0)
		Gestione_Str_Iso(nchar);			// gestione stringhe iso
}
		
segment ("pm_sdram") unsigned int hex_digit(char c)
{
    if (c >= '0' && c <= '9')
        return (unsigned int)(c - '0');

    if (c >= 'A' && c <= 'F')
        return (unsigned int)(c - 'A' + 10);

    return (unsigned int)(c - 'a' + 10);
}

segment ("pm_sdram") unsigned int read_hex_byte(const char *p)
{
    return (hex_digit(p[0]) << 4) | hex_digit(p[1]);
}
		
segment ("pm_sdram") void Gestione_Str_Flash(int nchar) {
	char	* p;
	int	bytes_analizzati=0;
	int	checksum_parziale=0;
	int	checksum_totale=0;
	int	byte=0;
	int	tiporecord=0;
	int	indice_inizio_dati=0;
	int i;
	
	p = temp_buf;
	isof_blk_in++;
	isof_chr_in += nchar;

	flag_fifo_iso |= iso_present;		// dati	in fifo

	// routine filtro dati in buffer per ricavare i	dati di	scrittura flash
	// nel buffer ISO devono essere	scritti	solo i codici operativi	programma.
	// in uscita buffer p filtrato e relativo nchar
	bytes_analizzati++;//salto il record marker

	//sscanf(&(p[bytes_analizzati]),"%2x",&nchar);// leggo la	lunghezza dei soli dati
	nchar = read_hex_byte(&p[bytes_analizzati]);
	checksum_parziale+=nchar;
	bytes_analizzati+=2;

	//sscanf(&(p[bytes_analizzati]),"%2x",&byte);// leggo l'indirizzo	da usare nel controllo di checksum
	byte = read_hex_byte(&p[bytes_analizzati]);
	checksum_parziale+=byte;
	bytes_analizzati+=2;
	
	//sscanf(&(p[bytes_analizzati]),"%2x",&byte);
	byte = read_hex_byte(&p[bytes_analizzati]);
	checksum_parziale+=byte;
	bytes_analizzati+=2;

	//sscanf(&(p[bytes_analizzati]),"%2x",&tiporecord);// leggo il tipo di record
	tiporecord = read_hex_byte(&p[bytes_analizzati]);
	checksum_parziale+=tiporecord;
	bytes_analizzati+=2;

	if(tiporecord==0) indice_inizio_dati=bytes_analizzati;

	if(tiporecord!=1) {//se	non sono sul record che	segnala	la fine	del file

		for (i=0;i<nchar;i++) {//	leggo i	byte dei dati per il checksum

			//sscanf(&(p[bytes_analizzati]),"%2x",&byte);
			byte = read_hex_byte(&p[bytes_analizzati]);
			checksum_parziale+=byte;
			bytes_analizzati+=2;
		}
	}

	if(checksum_parziale > 0xFF)//se supero	tale valore esadecimale, considero solo	il valore minore di 0x100
		checksum_parziale &= 0x000000FF;
	checksum_parziale=0x100-checksum_parziale;//calcolo il complemento a 2 e lo salvo in checksum_parziale
	checksum_parziale &= 0x000000FF;//considero solo le 2 cifre meno significative


	//sscanf(&(p[bytes_analizzati]),"%2x",&checksum_totale);// leggo il checksum
	checksum_totale = read_hex_byte(&p[bytes_analizzati]);
	bytes_analizzati+=2;

	if(checksum_totale == checksum_parziale) {
		if(tiporecord==0) {
			//preparo il puntatore p
			p=(char*)(&(temp_buf[indice_inizio_dati]));
		}
		else nchar=0;
	}
	else {
		//errore di checksum:
		flash_prg = 0;
		Send_Iparm(cmd_stop_tx_file, RxTx_cmd);	// req arresto tx file
		Msg_to_User(msg_cksum_flash_err,1,0);	// checksum error
	}

	bytes_analizzati+=2;//salto i terminatori di record (0x0D e 0x0A); probabilmente superfluo

	// fine	routine	filtro dati in buffer per ricavare i dati di scrittura flash


	flash_fifo_char_cnt+=nchar;		// contatore dati programma flash
	
	/* mette il nuovo buffer p in iso_fifo con il nuovo numero di nchar*/
	for (i=0;i<nchar;i++) {
		//sscanf(&(p[2*i]),"%2x",&byte);
		byte = read_hex_byte(&p[2*i]);
	
		*isof_pnt_in = (char)(byte);				//copia	carattere puntato da p in locazione puntata da iso_fifo_pnt_in
		isof_pnt_in++;
		if((isof_pnt_in - iso_fifo)>= L_ISO) {
			isof_pnt_in	= iso_fifo;
			flag_fifo_iso |= iso_recycled;
		}
	}
}	


segment ("seg_pmco1") void Gestione_Str_Iso(int nchar) {
	char * p = NULL;
	int i = 0, m=0;
	
	if(!cfi) 
		return;

		
	bool cmd_string = false;
	p = temp_buf;
	temp_buf[nchar]	= 0x0d;
	nchar++;
	isof_blk_in_test++;				// righe iso
	isof_chr_in += nchar;

	//Non verifica il checksum su MDI!
	if(!verifica_checksum)
		isof_blk_in = isof_blk_in_test;
	
	flag_fifo_iso |= iso_present;	// dati	in fifo
	
	if(nchar>2){
		
		if(*p == 'P'){
			//Inizio di procedura: riga che inizia esattamente con P e segue l'indice della procedura!
			float value = 0;
			int indice_procedura = -1;
			if(acq_valore_float_ptr(&value,p+1))
				indice_procedura = (int)value;
			
			if(procedure_iso_ok && indice_procedura>=0 && indice_procedura<NUM_PROCEDURE_ISO){
				procedure_iso[indice_procedura].ptr_iso = isof_pnt_in;
				procedure_iso[indice_procedura].start_line = isof_blk_in_test-1;
			}
			else{
				//Errore, procedura non allocabile, resetto tutto in modo che dia errore poi
				memset(procedure_iso,0,NUM_PROCEDURE_ISO*sizeof(PROCEDURA_ISO));
				procedure_iso_ok = false;
			}
		}
		else if(*p == '#')
			cmd_string=true;
	}

	for (i=0;i<nchar;i++) {
		
		if(!cmd_string)
			*p = toupper(*p);				// converte i caratteri	in maiuscoli
			
		*isof_pnt_in = *p;					// copia carattere puntato da p	in locazione puntata da	iso_fifo_pnt_in
		p++;
		isof_pnt_in++;
		if((isof_pnt_in - iso_fifo) ==	L_ISO) {
			isof_pnt_in	= iso_fifo;
			flag_fifo_iso |= iso_recycled;
			//Non può avere procedure se ISO riciclata!
			memset(procedure_iso,0,NUM_PROCEDURE_ISO*sizeof(PROCEDURA_ISO));
		}
	}

	if(rx_nchar<=0 && verifica_checksum) {
		
		if(rx_nchar == 0 && rx_cks==0)
			//Checsum e conteggio caratteri corretto ==> conferma il blocco
			m = rx_nblocco;
		else
			//Rigetta il blocco
			m = -1;		
		
		if(m>=0){
			//Conferma i dati caricati
			isof_blk_in = isof_blk_in_test;
		}	
		
		i=sprintf(usb_buf, "\\rxb=%i\r\n", m);
		Write_stringa(usb_buf,i);		// ddt
		blocco_ricevuto=1;
		cfi = 0;	// fifo	chiusa
	}
}


segment ("pm_sdram") void Gestione_Str_Cmd(char *stringa_cmd,int nchar) {
	POS_ASSI_DATA data;
	char	* pnt;		// pnt a stringa
	int		id, ir,iw, j, m, k, i;

	//stringa_cmd[0] è sempre uguale a '\' quindi il controllo qui di seguito non ha senso...

	if(stringa_cmd[0] == '*')	return;		// ignora i commenti

	//I parametri hanno almeno 3 caratteri nel nome ==> \XYZ[?=] la stringa deve avere almeno 5 caratteri
	if(nchar < 5) return;

	//Estrae il nome del parametro e individua l'operatore

	//Salta il '\'
	ir = 1;
	iw = 0;
	while(iw<SIZEOF_BUFFER-1 && ir<nchar && stringa_cmd[ir]!= '?' && stringa_cmd[ir]!='='){
		variabile[iw] = stringa_cmd[ir];
		iw++;
		ir++;
	}
	
	if(iw==0 || ir>=nchar) return;
	
	//Di default lo considera come comando di assegnazione
	cmd_get = false;
	
	//La sintassi dei comandi è \cmd? o \cmd=? o \cmd=...
	if(stringa_cmd[ir] == '?' || stringa_cmd[ir]=='=' && ir+1<nchar && stringa_cmd[ir+1] == '?')
		//Richiesta di parametro
		cmd_get = true;
	else if(stringa_cmd[ir] != '=')
		//Formato comando errato
		return;	
	
	//Termina la stringa
	variabile[iw]=0;
	
	//Salta l'operatore
	ir++;
	
	if(!cmd_get){
		//In caso di assegnazione di parametro ne estrae il valore	
		iw = 0;
		while(ir<nchar && iw<SIZEOF_BUFFER-1 && (
			stringa_cmd[ir] == '.' ||
			stringa_cmd[ir] == '-' ||
			(stringa_cmd[ir] >= '0' && stringa_cmd[ir] <= '9'))){
			
		
			valore[iw] = stringa_cmd[ir];
			ir++;
			iw++;
		}
		//Mantiene la stringa valida anche se ha terminato per fine buffer, ci sono casi in cui
		//potrebbe capitare, come comandi '\xyz='
		valore[iw] = 0;		// terminatore

		valore_float = (float) atof(valore);	// converte in float, se possibile
	}

// -----------------------------------------------------------------------------
//									decodifica comandi
// -----------------------------------------------------------------------------

	for (id=0; id<RxTx_end;	id++) {
		if(!strcmp(variabile,cmd_usb_tot[id]))
			break;
	}

	if(id >= RxTx_end) return;		// cmd non trovato

	switch (id) {
		
	case RxTx_sfp:
		if(cmd_get){
			int i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r",
				cmd_usb_tot[RxTx_sfp],
				safety_position.flag,
				safety_position.x,
				safety_position.y,
				safety_position.z,
				safety_position.a,
				safety_position.b,
				safety_position.c,
				safety_position.v,
				safety_position.w
				);
				
			Write_stringa(usb_buf,i);
		}
		else{
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			safety_position.flag = atoi(Get_buf);
			Get_Val();
			safety_position.x= atof(Get_buf);
			Get_Val();
			safety_position.y= atof(Get_buf);
			Get_Val();
			safety_position.z= atof(Get_buf);
			Get_Val();
			safety_position.a= atof(Get_buf);
			Get_Val();
			safety_position.b= atof(Get_buf);
			Get_Val();
			safety_position.c= atof(Get_buf);
			Get_Val();
			safety_position.v= atof(Get_buf);
			Get_Val();
			safety_position.w= atof(Get_buf);
		}
		return;
		
	
	case RxTx_o99:
		if(cmd_get){
			int i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%d,%.3f,%.3f\r",
				cmd_usb_tot[RxTx_o99],
				t99_flag,
				t99_X,
				t99_Y);
				
			Write_stringa(usb_buf,i);
		}
		else{
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			t99_flag = atoi(Get_buf);
			Get_Val();
			t99_X = atof(Get_buf);
			Get_Val();
			t99_Y = atof(Get_buf);
		}
		return;
		
				
	case RxTx_lwt: //Load Wait Timeout
		Get_Iparm((int*)&timeout_attesa_carico, RxTx_lwt);
		break;
		
		
// IF25 -----------------------------------------------------
	case RxTx_Asx:	// A sx
		Get_Fparm(&Asx, RxTx_Asx);
        return;

	case RxTx_Adx:	// A dx
		Get_Fparm(&Adx, RxTx_Adx);
        return;

	case RxTx_Bsx:	// B sx
		Get_Fparm(&Bsx, RxTx_Bsx);
        return;

	case RxTx_Bdx:	// B dx
		Get_Fparm(&Bdx, RxTx_Bdx);
        return;

	case RxTx_Hsx:	// H sx
		Get_Fparm(&Hsx, RxTx_Hsx);
        return;

	case RxTx_Hdx:	// H dx
		Get_Fparm(&Hdx, RxTx_Hdx);
        return;

	case RxTx_F25:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		Apc = atof(Get_buf);
		Get_Val();
		Bpc = atof(Get_buf);
		Get_Val();
		Ypc = atof(Get_buf);
		Get_Val();
		Zpc = atof(Get_buf);
		return;
	
	
	case RxTx_occ:
		Get_Iparm(&opz_controllo_curvatura, RxTx_occ);	
		return;
	
	case RxTx_oci:
		Get_Iparm(&opz_controllo_intersezione, RxTx_oci);	
		return;
			
	case RxTx_plg:
		if(cmd_get)
			//Richiesta
			Send_Fparm(pos_corrente_mm_cage, RxTx_plg);	
		else{
			//Impostazione
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			double value = atof(Get_buf);
			ImpostaEncoderCalibro(value);
			Send_Fparm(pos_corrente_mm_cage, RxTx_plg);	
		}
		return;
	
	case RxTx_csp:
		if(cmd_get){
			//Richiesta
			for(m=0; m<NUM_CUSTOM_PAR; m++){
				//Limita lunghezza nome
				custom_par[m].nome[16]=0;
				i=sprintf(usb_buf,"\\%s=%i,%i,%s,%.3f\r",
					cmd_usb_tot[RxTx_csp],
					m,
					custom_par[m].flag,
					custom_par[m].nome,
					custom_par[m].value);
	
				Write_stringa(usb_buf,i);
			}
		}
		else{
			//Settaggio
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			m = atoi(Get_buf);	//indice utensile
			if(m<0||m>=NUM_CUSTOM_PAR)
				return;
				
			Get_Val();
			custom_par[m].flag = atoi(Get_buf);
			Get_Val();
			snprintf(custom_par[m].nome,17,"%s",Get_buf);
			Get_Val();
			custom_par[m].value = atof(Get_buf);
		}
		return;

	//09/04/2025 copio da FDC per allineare a nuova gestione M123.1
	case RxTx_smp:{ //Set punto mappatura: pensato in origine per settare correzioni da Yumi da richimare con M123.1
		if(cmd_get) return;
		Get_pnt=stringa_cmd+5;
		//Indice punto
		Get_Val();
		int i = atoi(Get_buf);
		if(i<0 || i>=MAX_TST_PUNTI) 
			return;
			
		//Set punto tastatura: utilizza il quinto, sesto e settimo bit di flag
		//per selezionare la validità dei dati ricevuti. Se nessun dato è valido
		//imposta il flag del punto di tastatura a 0
		Get_Val();
		int flag = atoi(Get_buf);
		Get_Val();
		if(flag & 0x10)//X valido
			TST[i].pt_prb.x = atof(Get_buf);
			
		Get_Val();
		if(flag & 0x20)//Y valido
			TST[i].pt_prb.y = atof(Get_buf);
			
		Get_Val();
		if(flag & 0x40)//Z valido
			TST[i].pt_prb.z = atof(Get_buf);
			
			
		//Imposto uguale anche prb_rel in modo che possa funzionare anche M123
		TST[i].pt_rel = TST[i].pt_prb;
		
		//Imposto pt_pos_iso a 0 in modo da poter modificare M123.1 come vera funzione relativa che possa lavorare per differenza con il dato teorico
		//memorizzato in TST da G12x XYZ IJK
		memset(&TST[i].pt_pos_iso,0,sizeof(V3));
			
		if(!(flag & (0x10|0x20|0x40)))
			TST[i].flag = 0;
		else if(flag & 0x1)
			TST[i].flag |= FLG_TST_ESEGUITA|FLG_TST_POS_ISO_XYZ;
			
		return;}

	case RxTx_gmp:{
		if(cmd_get) return;
		
		Get_pnt=stringa_cmd+5;
		//Indice punto
		Get_Val();
		int i = atoi(Get_buf);
		if(i<0 || i>=MAX_TST_PUNTI) return;
		//Get punto tastatura
		m=snprintf(usb_buf,SIZEOF_USB_BUF, gmp_fmt,cmd_usb_tot[RxTx_gmp],
			i,
			TST[i].flag,
			TST[i].pt_prb.x, TST[i].pt_prb.y, TST[i].pt_prb.z,
			TST[i].pt_rel.x, TST[i].pt_rel.y, TST[i].pt_rel.z,
			TST[i].pt_abs.x, TST[i].pt_abs.y, TST[i].pt_abs.z,
			TST[i].pt_pos_abs.x, TST[i].pt_pos_abs.y, TST[i].pt_pos_abs.z);
			
		Write_stringa(usb_buf,m);
		return;}
	
	case RxTx_msh:
		if(!cmd_get){
			Get_pnt=stringa_cmd+5;
			int len = strlen(Get_pnt);
			if(len>32) len=32;
			memcpy(txt_messaggio[lng],Get_pnt,len);
			txt_messaggio[lng][len]='\0';
			Menu(MESSAGGIO_view,0);
		}
		return;
	

		case RxTx_flt:
			Get_Iparm(&Fault, RxTx_flt);	
			return;
			
		case RxTx_fls:
			Get_Iparm(&Fault_s, RxTx_fls);	
			return;
			
		case RxTx_flp:
			Get_Iparm(&Fault_p, RxTx_flp);	
			return;
			
		case RxTx_cbx:
			if(cmd_get){
				//Richiesta
				int i;
				for(i=0;i<NUM_COLLISION_BOX;i++){
					int rotary_axis_indexes = (collision_box[i].rotary_axis_index1 & 0xF);
					rotary_axis_indexes += (collision_box[i].rotary_axis_index2 & 0xF)<<4;
					
					int j=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%d,%d,%d,%d",cmd_usb_tot[RxTx_cbx],i,collision_box[i].flag,collision_box[i].origin_index,rotary_axis_indexes);
					j+=snprintf(usb_buf+j, SIZEOF_USB_BUF-j,",%.3f,%.3f,%.3f",collision_box[i].pt_min.x,collision_box[i].pt_min.y,collision_box[i].pt_min.z);
					j+=snprintf(usb_buf+j, SIZEOF_USB_BUF-j,",%.3f,%.3f,%.3f",collision_box[i].pt_max.x,collision_box[i].pt_max.y,collision_box[i].pt_max.z);
					j+= snprintf(usb_buf+j, SIZEOF_USB_BUF - j, "\r");
					Write_stringa(usb_buf,j);
				}
			}
			else{
				//Impostazione
				CheckSum(stringa_cmd);
				Get_pnt=stringa_cmd+5;
				Get_Val();
				int i = atoi(Get_buf);	//indice limite
				if(i<0||i>=NUM_COLLISION_BOX)
					return;
					
				Get_Val();
				collision_box[i].flag = atoi(Get_buf);
				Get_Val();
				collision_box[i].origin_index = atoi(Get_buf);
				Get_Val();
				int rotary_axis_indexes = atoi(Get_buf);
				collision_box[i].rotary_axis_index1 = rotary_axis_indexes & 0xF;
				collision_box[i].rotary_axis_index2 = (rotary_axis_indexes>>4) & 0xF;
				Get_Val();
				collision_box[i].pt_min.x = atof(Get_buf);
				Get_Val();
				collision_box[i].pt_min.y = atof(Get_buf);
				Get_Val();
				collision_box[i].pt_min.z = atof(Get_buf);
				Get_Val();
				collision_box[i].pt_max.x = atof(Get_buf);
				Get_Val();
				collision_box[i].pt_max.y = atof(Get_buf);
				Get_Val();
				collision_box[i].pt_max.z = atof(Get_buf);				
			}
			return;
	
	case RxTx_ffi:
		Send_Iparm(flag_fifo_iso, RxTx_ffi);	
		return;
	
	case RxTx_cst:
		if(cmd_get){
			//Richiesta
			for(m=0; m<NUM_CUSTOM_TOOL; m++){
				i=sprintf(usb_buf,"\\%s=%i,%i,%s,%.3f,%.3f,%.3f,%d,%d,%d,%d,%d,%d,%d\r",
					cmd_usb_tot[RxTx_cst],
					m,
					custom_tool[m].flag,
					custom_tool[m].nome,
					custom_tool[m].offset_x,
					custom_tool[m].offset_y,
					custom_tool[m].preset,
					custom_tool[m].ireference_up,
					custom_tool[m].ireference_dw,
					custom_tool[m].isubprogram_on,
					custom_tool[m].isubprogram_off,
					custom_tool[m].isubprogram_preset,
					custom_tool[m].spray_aria_auto,
					custom_tool[m].spray_liquido_auto);
		
				Write_stringa(usb_buf,i);
			}
		}
		else{
			//Settaggio
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			m = atoi(Get_buf);	//indice utensile
			if(m<0||m>=NUM_CUSTOM_TOOL)
				return;
				
			Get_Val();
			custom_tool[m].flag = atoi(Get_buf);
			Get_Val();
			snprintf(custom_tool[m].nome,17,"%s",Get_buf);
			Get_Val();
			custom_tool[m].offset_x = atof(Get_buf);
			Get_Val();
			custom_tool[m].offset_y = atof(Get_buf);
			Get_Val();
			custom_tool[m].preset = atof(Get_buf);
			Get_Val();
			custom_tool[m].ireference_up = atoi(Get_buf);
			Get_Val();
			custom_tool[m].ireference_dw = atoi(Get_buf);
			Get_Val();
			custom_tool[m].isubprogram_on = atoi(Get_buf);
			Get_Val();
			custom_tool[m].isubprogram_off = atoi(Get_buf);
			Get_Val();
			custom_tool[m].isubprogram_preset = atoi(Get_buf);
			Get_Val();
			custom_tool[m].spray_aria_auto = atoi(Get_buf);
			Get_Val();
			custom_tool[m].spray_liquido_auto = atoi(Get_buf);
		}
		break;

	case RxTx_swr:
		//Software Reset
		//adios!
		set_reg(SYSCON,get_reg(SYSCON)|1);
		break;
	
//--------------------------BEGIN-AUTOMATION ----------------------------------

	case RxTx_srs:
		Get_Iparm(&sw_result, RxTx_srs);
		return;
		
	case RxTx_srp:
		//Get/Set Software request parameter
		Get_Iparm(&sw_request_param, RxTx_srp);
		return;
	
	case RxTx_srq:
		Get_Iparm(&sw_request, RxTx_srq);
		if(!cmd_get){
			//Verifica la validità della richiesta effettuata
			if(sw_request<srq_first || sw_request>srq_last){
				sw_request = srq_null;
				sw_result = -1;
			}
		}
		return;
		
	case RxTx_srg:
		if(cmd_get){
			//Richiesta
			int reg;
			for(reg=0;reg<NUM_SW_REGISTER;reg++){
				old_sw_register[reg] = sw_register[reg];
				i=sprintf(usb_buf,"\\srg=%d,%d\r\n",reg,sw_register[reg]);
				Write_stringa(usb_buf,i);
			}
		}
		else{
			//Settaggio
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			int reg = atoi(Get_buf);	//numero del registro
			Get_Val();
			int value = atoi(Get_buf);	//valore
			if(0<=reg && reg<NUM_SW_REGISTER){
				old_sw_register[reg] = sw_register[reg]= value;
				i=sprintf(usb_buf,"\\srg=%d,%d\r\n",reg,sw_register[reg]);
				Write_stringa(usb_buf,i);
			}
		}
		return;
		
	case RxTx_srb:{
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		int reg = atoi(Get_buf);			//numero del registro
		
		if(reg<0||reg>=NUM_SW_REGISTER)
			return;
		
		Get_Val();
		int status_mask = atoi(Get_buf);	//maschera di modifica dei bit
		Get_Val();
		int status_value = atoi(Get_buf);	//valore
		
		sw_register[reg] = (sw_register[reg] & (~status_mask)) | (status_value & status_mask);
		old_sw_register[reg]	= sw_register[reg];
		i=sprintf(usb_buf,"\\srg=%d,%d\r\n",reg,sw_register[reg]);
		Write_stringa(usb_buf,i);
		
		return;}			

	case RxTx_smb:{
		//Set software register bits mutex
		if(cmd_get) return;	//Non definita la richiesta del valore!
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		int reg = atoi(Get_buf);			//numero del registro
		
		if(reg<0||reg>=NUM_SW_REGISTER)
			return;
		
		
		Get_Val();
		int status_mask = atoi(Get_buf);	//maschera di modifica dei bit
		Get_Val();
		int status_value = atoi(Get_buf);	//valore

		if(status_value!=0 && (sw_register[reg] & status_mask)!=0){
			//Registro mutex già occupato
			i=sprintf(usb_buf,"\\smb=0\r\n");
			Write_stringa(usb_buf,i);
		}
		else{
			sw_register[reg] = (sw_register[reg] & (~status_mask)) | (status_value & status_mask);
			old_sw_register[reg]	= sw_register[reg];
			//Registro mutex impostato!
			i=sprintf(usb_buf,"\\smb=1\r\n");
			Write_stringa(usb_buf,i);
			//Aggiorna registro
			i=sprintf(usb_buf,"\\srg=%d,%d\r\n",reg,sw_register[reg]);
			Write_stringa(usb_buf,i);
		}
		
		return;}
					
//-----------------------------END-AUTOMATION ----------------------------------

	case RxTx_nvs:	//Numero vettori minimo per elaborazione sequenza
		Get_Iparm(&nro_min_vettori_seq, RxTx_nvs);	
		return;
	
	case RxTx_nmv:	//Numero minomo vettori elaborati per avvio sequenza
		Get_Iparm(&nro_min_vettori_exe, RxTx_nmv);	
		return;
	
	case RxTx_mps:
		if(cmd_get){
			int i=sprintf(usb_buf,"\\%s=%d,%.3f,%.3f,%d,%d,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_mps],
				matrice_posizioni.index,
				matrice_posizioni.x,
				matrice_posizioni.y,
				matrice_posizioni.num_div_x,
				matrice_posizioni.num_div_y,
				matrice_posizioni.dx,
				matrice_posizioni.dy);
			Write_stringa(usb_buf,i);
		}
		else{
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			int index = atoi(Get_buf);
			if(index>=0) matrice_posizioni.index=index;
			Get_Val();
			matrice_posizioni.x = atof(Get_buf);
			Get_Val();
			matrice_posizioni.y = atof(Get_buf);
			Get_Val();
			matrice_posizioni.num_div_x = atoi(Get_buf);
			Get_Val();
			matrice_posizioni.num_div_y = atoi(Get_buf);
			Get_Val();
			matrice_posizioni.dx = atof(Get_buf);
			Get_Val();
			matrice_posizioni.dy = atof(Get_buf);
			if(matrice_posizioni.index>=matrice_posizioni.num_div_x*matrice_posizioni.num_div_y)
				matrice_posizioni.index = 0;
		}
		return;
	
	case RxTx_eqp:
		if(cmd_get) Send_Iparm(100,RxTx_eqp);			// SCNC C17/C27
		return;
		
	case RxTx_nio:{	// abilitazione PLC
		int old_nio = nio;
		Get_Iparm(&nio, RxTx_nio);
		nio_asm = nio;
		if(nio!=old_nio && nio>0) Plc_Connect();
		return;}
	
	//Preset calibro
	case RxTx_pcl:
		if(cmd_get){
			int i=sprintf(usb_buf,"\\%s=%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_pcl],
				pcal_flag,
				pcal_x,
				pcal_y,
				pcal_a,
				pcal_b,
				pcal_zr,
				pcal_zl,
				pcal_h);
			Write_stringa(usb_buf,i);
		}
		else{
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			pcal_flag = atoi(Get_buf);
			Get_Val();
			pcal_x = atof(Get_buf);
			Get_Val();
			pcal_y = atof(Get_buf);
			Get_Val();
			pcal_a = atof(Get_buf);
			Get_Val();
			pcal_b = atof(Get_buf);
			Get_Val();
			pcal_zr = atof(Get_buf);
			Get_Val();
			pcal_zl = atof(Get_buf);
			Get_Val();
			pcal_h = atof(Get_buf);
		}
		return;
		
	// sensore infrarossi ------------------------------------------------
	
	case RxTx_sir:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		probe3d_flag = atoi(Get_buf);		// abilitazione: 0x01=abilitato 0x02=pneumatico
		Get_Val();
		probe3d_tool = atoi(Get_buf);		// n.ro utensile
		Get_Val();
		probe3d_preset = atof(Get_buf);	// preset Z
		Get_Val();
		probe3d_offset_X = atof(Get_buf);	// Offset X
		Get_Val();
		probe3d_offset_Y = atof(Get_buf);	// Offset Y
		
		if(Probe3D_Present() && (probe3d_flag & probe3d_flg_integ_always_on))
			probe3d_attivo |= probe3d_chk_contatto;
				
		return;			
	
	case RxTx_via:	//Max velocità intersezione assi
		if(!cmd_get){
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			cfg_v.mx_Vel_int[Ax] = Vx2[Ax].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Ay] = Vx2[Ay].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Az] = Vx2[Az].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Aa] = Vx2[Aa].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Ab] = Vx2[Ab].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Ac] = Vx2[Ac].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Av] = Vx2[Av].Vi = atof(Get_buf);
			Get_Val();
			cfg_v.mx_Vel_int[Aw] = Vx2[Aw].Vi = atof(Get_buf);
		}
		else{
			i=sprintf(usb_buf,
				"\\%s=%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3ff\r\n",
				cmd_usb_tot[RxTx_via],
				Vx2[Ax].Vi,
				Vx2[Ay].Vi,
				Vx2[Az].Vi,
				Vx2[Aa].Vi,
				Vx2[Ab].Vi,
				Vx2[Ac].Vi,
				Vx2[Av].Vi,
				Vx2[Aw].Vi);
			Write_stringa(usb_buf,i);
		}
		return;
	
	case RxTx_mac:	//massima accelerazione
		Get_Fparm(&(cfg_v.mx_Acc_Curve), RxTx_mac);
		break;
	
	case RxTx_mdc:	//massima deviazione
		Get_Fparm(&(cfg_v.mx_Dev_Curve), RxTx_mdc);
		break;
	
		case RxTx_pwd:
			if(!cmd_get){
				int pwd = 0;
				Get_Iparm(&pwd, RxTx_pwd);
				//Non gestibile su tavola rotante!
				if (!(acs & Rototavola)){
					if(pwd) ACCESSORI_OFF;
					else ACCESSORI_ON;
				}
			}
			break;
		
	case RxTx_tpp:	//Timeout Powerdown Pausa (minuti)
		Get_Iparm(&timeout_powerdown, RxTx_tpp);
		return;
	
	case RxTx_dbg:
		Get_Iparm(&flag_debug, RxTx_dbg);
		return;	

	 case RxTx_dir:	// per imporre una direzione da	host
		if(!cmd_get) {
			flag_host =	(int)valore_float;
			if(flag_host){
				flag_vl = 1;
				time_flag_vl = time_counter;
			}
			else{
				Azzera_Volantino();
				flag_vl = 0;
			}
		
			if(opt_term & 0x80) {
				flag_move = flag_host;
				Set_Mov_Min();
			}
		}
		return;
		
	case RxTx_tmr:
		if(cmd_get)
			//Timer in ms
			Send_Iparm(time_counter/50., RxTx_tmr);
		else
			Get_Iparm(&time_counter,RxTx_tmr);
		break;
		
	case RxTx_oid:
		Get_Sparm(stringa_cmd,order_id,sizeof(order_id),RxTx_oid);
		break;
		
	case RxTx_cnt:
		Get_Iparm(&pieces_counter,RxTx_cnt);
		break;
	
				
	case RxTx_atp:
		Get_Iparm(&atp,RxTx_atp);
		break;
	
	
	case RxTx_trq:	// test	request
		if(!cmd_get) {
			testrq = save_trq = (int)valore_float;
			if(testrq == rq_term_on)		{opt_term = Host_flg_row1 = Host_flg_row2 = 1;}
			if(testrq == rq_term_off)		opt_term = 0;
			if(testrq == rq_term_M)			data_entry = MENU_key;
			if(testrq == rq_term_UP)		data_entry = UP_key;
			if(testrq == rq_term_E)			data_entry = ENTER_key;
			if(testrq == rq_term_J) 		data_entry = JOG_key;
			if(testrq == rq_term_A)			data_entry = UPDATE_key;
			if(testrq == rq_term_mm)		data_entry = MINMOVE_key;
			if(testrq == rq_term_V)			data_entry = VEL_key;
			if(testrq == rq_term_Cu)		data_entry = CU_key;
			if(testrq == rq_term_Put)		data_entry = PRESET_key;
			if(testrq == rq_term_Pc)		data_entry = POS_key;
			if(testrq == rq_term_S)			data_entry = SPINDLE_key;
			if(testrq == rq_can_manuale)	testrq = 0;
			if(testrq == rq_gtubo_manuale)	testrq = 0;
		}
		else Send_Iparm(save_trq, RxTx_trq);
		return;

	case RxTx_req:
		if(cmd_get)
			Send_Iparm(save_req, RxTx_req);
		else{
			request	= save_req = atoi(valore);
			switch(request){
				case rqstop:
					request = rqhome;
					break;
				case rq_restore_parm:
					if(LeggiParametri()) Fault_s = msg_err_lettura_parm;
					else Fault_s = msg_parm_restored;
					break;
				case rq_save_parm:
					SalvaParametri(AREA_PARAMETRI_EXT,true);
					Fault_s = msg_parm_saved;
					break;
				case rq_get_mappatura:
					Send_Map(request);
					break;
				case rq_get_mappatura_lastra:
					Send_Map(request);
					break;
				case rq_get_iso:
					Send_Iso_Line();
					break;
				case rq_get_sequenza_vettori:
					Send_Vector();
					break;
			}
		}
		return;

	case RxTx_sts:		// status
		if(cmd_get) Send_Iparm(status, RxTx_sts);
		return;

	 // stato fifo

	case RxTx_cfi:	// clear fifo iso
		Get_Iparm(&cfi,	RxTx_cfi);
		if(!cmd_get) {
			if(cfi	== 0) {
				i=sprintf(usb_buf,"iso fifo closed\r\n");
				Write_stringa(usb_buf,i);
				return;
			}
			else if(cfi	== 1)
				ClearFifoIso(true);
		}
		return;
		
			
	case RxTx_fpt:
		Get_Sparm(stringa_cmd,file_path,FILE_PATH_SIZE,RxTx_fpt);
		return;

	case RxTx_nci:	// numero caratteri iso
	if(cmd_get) Send_Iparm(isof_chr_in, RxTx_nci);
	return;

	case RxTx_nbi:	// numero blocchi iso
		if(cmd_get) Send_Iparm(isof_blk_in, RxTx_nbi);
		return;

	case RxTx_iso:	// rx dati iso
		if(cmd_get) {
			i=sprintf(usb_buf, "\\rxb=%i\r\n", rx_nblocco);
			Write_stringa(usb_buf,i);
		}
		else {
			//Se arriva un comando ISO abilita la verifica checksum sui dati a seguire
			verifica_checksum = true;
				
			Get_pnt=stringa_cmd+5;
			Get_Val();
			rx_nchar = atoi(Get_buf);		// n.ro	char da	ricevere
			Get_Val();
			rx_cks = tx_cks	= atoi(Get_buf);	// checksum relativo
			Get_Val();
			rx_nblocco = atoi(Get_buf);		// n.ro	blocco da ricevere
			Get_Val();
			isof_blk_in_test = isof_blk_in = atoi(Get_buf);		// cnt righe iso già ricevuti
			Get_Val();
			i = isof_chr_in	= atoi(Get_buf);	// cnt char già	ricevuti

		ll99:	if(i >= L_ISO)	{
					i -= L_ISO;
					flag_fifo_iso |= iso_recycled;
					goto ll99;
				}

				isof_pnt_in	= iso_fifo + i;

			cfi = 1;				// fifo	aperta
		}
		return;

	case RxTx_nbk:	// numero di blocchi iso trasmessi da host
		Get_Iparm(&nbk,	RxTx_nbk);
		return;

	case RxTx_nbe:	// blocchi iso eseguiti
		if(cmd_get) Send_Iparm(nbe, RxTx_nbe);
		return;

	case RxTx_prc://Percentuale corrente
		Get_Iparm(&Percent, RxTx_prc);
		if(!cmd_get && menu_corrente == VEL_view) VEL_view_update();
		return;
			
	case RxTx_lrq:	// luxottica request
		if(!cmd_get) Lreq = save_lrq = (int)valore_float;
		else Send_Iparm(save_lrq, RxTx_lrq);
		return;

	case RxTx_jma:	// move	assi in	jog
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		xjpos =	atof(Get_buf);
		Get_Val();
		yjpos =	atof(Get_buf);
		Get_Val();
		zjpos =	atof(Get_buf);
		Get_Val();
		ajpos =	atof(Get_buf);
		Get_Val();
		bjpos =	atof(Get_buf);
		return;

	case RxTx_map:{
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		
		//Primo indice da scaricare
		Get_Val();
		int k = atoi(Get_buf);
		Get_Val();
		int j = atoi(Get_buf);
		if(k<0 || k>=MAX_MAP_PUNTI)
			return;
		if(j<=0) j = MAX_MAP_PUNTI-1;
		
		if(j<k || j>=MAX_MAP_PUNTI)
			return;
		
		int i,p=0;	
		for (i=k; i<=j; i++,p++) {
			m=sprintf(usb_buf,map_fmt,i, MAP[i].xpos, MAP[i].ypos, MAP[i].zvalue);
			usb_buf[m] = 0x0d;
			usb_buf[m+1] = 0x0a;
			Write_stringa(usb_buf,m+2);
			Polling();
			if(p>10){
				Delay_Msec(50);
				p=0;
			}
		}
		return;}	

// richieste da host -------------------------------------------------


	case RxTx_ipa:	// invio posizione assi	a host
		Get_Iparm(&ipa,	RxTx_ipa);
		return;

	case RxTx_all:	// invia tutti i parametri
		if(cmd_get) Send_All(0);
		return;

	case RxTx_pos:	// posizione corrente degli assi
		if(cmd_get)	Send_Pos_Assi(1);
		Send_Iparm(cmd_pos_assi_ok,	RxTx_cmd);
		return;

	case RxTx_err:	// errore di posizione degli assi
		if(cmd_get) Send_Err_Assi();
		return;

	case RxTx_cks:	// valore di check sum in ricezione stringhe
		if(cmd_get) Send_Iparm(cks,	RxTx_cks);
		return;

	case RxTx_enc:	// lettura encoder
		if(cmd_get) {
			for (i=0; i<HMA; i++) {
				if(BitTest(Vx[i].Pe,pe_presenza_enc)) {
					j=sprintf(usb_buf,"\\enx=%.3f\r\n", (float)Vx[i].Epos * Vx[i].Fie);
					usb_buf[3] = Vx[i].Sa | 0x20;
					Write_stringa(usb_buf,j);
				}
			}
		}
		return;

	case RxTx_edi:	// esegue dati iso
		Get_Iparm(&flag_run, RxTx_edi);
		return;

	case RxTx_rid:	// richiesta invio dati
		if(!cmd_get) {
			rid = (int)valore_float;
			
			if(rid == 999){
				//Richiesta cancellazione parametri
				erase_blk = flash_prg =	flash_write = flash_error =0;
				Npar = (char*)&cksumm -	(char*)&xpi +1;	// dati	flash.
				memset((char*)&xpi,0,Npar);
				Send_All(0);
			}
			else if(rid == Rid_procedure){
				//Richiesta procedura iso, ritorna l'indirizzo, se valido, della procedura
				Get_pnt=stringa_cmd+5;
				Get_Val();
				Get_Val();
				int index = atoi(Get_buf);	//indice procedura richiesta
				int address = -1;
				int start_line = -1;
				if(index>=0 && index<NUM_PROCEDURE_ISO){
					address = (int)procedure_iso[index].ptr_iso;
					start_line = procedure_iso[index].start_line;
				}
				
				//Invia la risposta
				i=sprintf(usb_buf, "\\pro=%d,%d,%d\r",index,address,start_line);
				Write_stringa(usb_buf,i);
			}
			else if(rid>RRD_BEGIN && rid<RRD_END)
				//Registrazione dati
				Write_All(rid);
			else
				//Invio dati
				Send_All(rid);

		}
		return;

	case RxTx_cmd:	// ricezione comando
		if(!cmd_get) {
			i = (int)valore_float;
			if(i == cmd_agg_par_motori) Aggiorna_parametri_motori();
			if(i == cmd_pos_assi) {
				Send_Pos_Assi(1);
				Send_Iparm(cmd_pos_assi_ok, RxTx_cmd);
			}

			if(i == cmd_req_io) {
				old_INS	= old_INA = old_IAX = old_IAV =	old_SAA	=
				old_OUT1 = old_OUTB = -1;
				Lettura_IO();
			}
		}
		return;

	case RxTx_Reg_par:	// registrazione parametri
		if(!cmd_get) {
			if((int)valore_float == 2) SalvaParametri(AREA_PARAMETRI_EXT,true);
		}
		return;

	case RxTx_flash:	// flash = . Comando inizio e fine ricezione file programma per	flash on board
			if(!cmd_get) {
				flash_tmp = (int)valore_float;
				if((flash_prg == 0) &&	(flash_tmp == 1)) {
					flash_fifo_char_cnt = 0;
					flash_prg = 1;
					flash_write = 0;
					init_addr_iso_flash = isof_pnt_in;	//salva	indirizzo iniziale fifo	iso
					Msg_to_User(msg_agg_fw_incorso,1,0);
					Write_Video();
				}
				else if((flash_prg == 1) &&	(flash_tmp == 0)) {
					flash_prg = 0;
					flash_write = 1;
					last_addr_iso_flash = isof_pnt_in;	//salva	indirizzo attuale fifo iso
				}
				else if((flash_prg == 1) &&	(flash_tmp == 2)) {
					flash_prg = 0;
					flash_write = 2;	//Verifica dimensione, quindi cancella e riprogramma flash
					last_addr_iso_flash = isof_pnt_in;	//salva	indirizzo attuale fifo iso
				}
				else if((flash_prg == 0) &&	(flash_tmp == 0)) {
					//E' stata gestita un programmazione legacy della memoria estesa, mi aspetto che attivi
					//il messaggio \flash=0 finale nella sequenza legacy
					flash_prg = 0;
					flash_write = 0;
				}
				else if(flash_tmp<0) { //Blocca ricezione firmware
					flash_fifo_char_cnt = 0;
					flash_prg = 0;
					flash_write = 0;
					ClearFifoIso(true);
					init_addr_iso_flash = last_addr_iso_flash = isof_pnt_in;
					Msg_to_User(msg_agg_fw_annullato,1,0);
					Write_Video();
				}
			}
			return;

		case RxTx_addr:		// addr	= . Comando impostazione indirizzo base	scrittura flash
			if(!cmd_get) addr_flash =	(int)valore_float;
			return;

		case RxTx_erase:	// erase_blk = . Comando impostazione indirizzo	base scrittura flash
			if(!cmd_get) erase_blk = (int)valore_float;
			return;

		case RxTx_TTM:	// tempo totale	macchina
			Get_Iparm(&TTM,	RxTx_TTM);
			return;


// posizione iniziale assi --------------------------------------------


		case RxTx_xpi:	// posizione iniziale asse X
			Get_Fparm(&xpi,	RxTx_xpi);
			return;

		case RxTx_ypi:	// posizione iniziale asse Y
			Get_Fparm(&ypi,	RxTx_ypi);
		return;

		case RxTx_zpi:	// posizione iniziale asse Z
			Get_Fparm(&zpi,	RxTx_zpi);
			return;

		case RxTx_api:	// posizione iniziale asse A
			Get_Fparm(&api,	RxTx_api);
		return;

		case RxTx_bpi:	// posizione iniziale asse B
			Get_Fparm(&bpi,	RxTx_bpi);
		return;

		case RxTx_cpi:	// posizione iniziale asse C
			Get_Fparm(&cpi,	RxTx_cpi);
		return;

		case RxTx_dyi:	// variazione posizione	iniziale asse Y
			Get_Fparm(&dyi,	RxTx_dyi);
		return;


// posizioni iniziali predefinite


	case RxTx_G54:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf);
		
		if(i<0 || i>=MAX_G54)
			return;
		
		Get_Val();
		G54[i].xpos = atof(Get_buf);
		Get_Val();
		G54[i].ypos = atof(Get_buf);
		Get_Val();
		G54[i].zpos = atof(Get_buf);
		Get_Val();
		G54[i].hpos = atof(Get_buf);
		return;


// dimensione piano -----------------------------------------------------


		case RxTx_xpl:	// dimensione piano X
		if(cmd_get) Send_Fparm(Vx[Ax].Ls,	RxTx_xpl);
		return;

		case RxTx_ypl:	// dimensione piano Y
		if(cmd_get) Send_Fparm(fabs(Vx[Ay].Ls), RxTx_ypl);
		return;


// velocità assi --------------------------------------------------------


		case RxTx_vxi:	// velocita' xy	in incisione
			if(!cmd_get) vxi = old_vxi = valore_float;
			else Send_Fparm(vxi, RxTx_vxi);
			return;

		case RxTx_vxr:	// velocita' xy	in rapido
			Get_Fparm(&vxr,	RxTx_vxr);
			return;

		case RxTx_vzi:	// velocita' z in incisione
			if(!cmd_get) vzi = old_vzi = valore_float;
			else Send_Fparm(vzi, RxTx_vzi);
		return;

		case RxTx_vzr:	// velocita' z in rapido
			Get_Fparm(&vzr,	RxTx_vzr);
		return;

		case RxTx_vlx:	// velocità limite xy
			if(cmd_get) Send_Fparm(vlx, RxTx_vlx);
			return;

		case RxTx_vlz:	// velocità limite z
			if(cmd_get) Send_Fparm(vlz, RxTx_vlz);
			return;


// fresa & nebulizzazione ------------------------------------------


		case RxTx_raf:	// ritardo avvio fresa
			Get_Iparm(&raf,	RxTx_raf);
			return;

		case RxTx_vmf:	// velocita' massima fresa
			if(!cmd_get) { vmf = (int) valore_float; Set_Spindle_Speed(); }
			else Send_Iparm(vmf, RxTx_vmf);
			return;

		case RxTx_vcf:	// velocita' corrente fresa
			if(!cmd_get) {
				vcf = (int) valore_float;
				Set_Spindle_Speed();
			}
			else Send_Iparm(vcf, RxTx_vcf);
			return;

		case RxTx_neb:	// abilita nebulizzatore
			if(!cmd_get) {
			neb = (int)valore_float;
			if(stato_Spindle) {
				E_neb =	neb;
				Spray_on();
			}
			}
			else Send_Iparm(neb, RxTx_neb);
		return;


// setup ---------------------------------------------------------------

	case RxTx_nby:{
		int char_iso = isof_pnt_in	- isof_pnt_out;
		if(char_iso<0) char_iso+=L_ISO;
		char_iso = L_ISO - char_iso;
		
		Df_min = L_CMD_B - cnt_char_cmd;
		if(Df_min > char_iso) Df_min = char_iso;
		i=sprintf(usb_buf, "\\nby=%i\r\n", Df_min);
		Write_stringa(usb_buf,i);		// ddt
		return;}

	case RxTx_opt:	// opzioni
		Get_Iparm(&opt,	RxTx_opt);
		if(opt & opt_Map) {
			if(Map_enable != 0xaa) opt &= ~opt_Map;
		}
		opt_asm = opt;
		return;
		
	case RxTx_upa:	// utensile da prelevare per uso accessori
		Get_Iparm(&upa, RxTx_upa);
		return;

	case RxTx_lng:	// lingua
		Get_Iparm(&lng,	RxTx_lng);
		return;

	case RxTx_acs:	// accessori
		Get_Iparm(&acs,	RxTx_acs);
		
		ccl = 0;
		if(acs & Carica_lastra) ccl = CL_PORTELLO;
		if(acs & Carica_lastra2) ccl = CL_NO_PORTELLO;
		if(acs & Carica_lastra3) ccl = CL_RULLI;
		return;

	case RxTx_flv:	// flag vuoto
		Get_Iparm(&flv, RxTx_flv);
		return;
		
	case RxTx_cgm:	// configura gruppo mandrino
		Get_Iparm(&cgm,	RxTx_cgm);
		return;

	case RxTx_cmu:	// configura magazzino utensili
		Get_Iparm(&cmu,	RxTx_cmu);
		return;

	case RxTx_cgd:	// configura gruppo diamantatrice
		Get_Iparm(&cgd,	RxTx_cgd);
		return;
		
	case RxTx_csl:	// configura sistema luxottica
		Get_Iparm(&csl,	RxTx_csl);
		csl_asm=csl;
		return;

	case RxTx_asw:	// abilitazione	sw
		Get_Iparm(&asw,	RxTx_asw);
		return;


// dati	doppio mandrino	---------------------------------------------


	case RxTx_ddm:
	if(cmd_get) return;
	
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf) -1;
		
		if(i<0 || i>=MAX_MULTIMANDRINO)
			return;
			
		Get_Val();
		MMandrino[i].abm =	atoi(Get_buf);
		Get_Val();
		MMandrino[i].tpm =	atoi(Get_buf);
		Get_Val();
		MMandrino[i].neb =	atoi(Get_buf);
		Get_Val();
		MMandrino[i].xpos = atof(Get_buf);
		Get_Val();
		MMandrino[i].ypos = atof(Get_buf);
		Get_Val();
		MMandrino[i].preset = atof(Get_buf);
		return;


// preset utensile -------------------------------------------------


	case RxTx_xsp:	// posizione x sensore di preset
		Get_Fparm(&xsp,	RxTx_xsp);
		return;

	case RxTx_ysp:	// posizione y sensore di preset
		Get_Fparm(&ysp,	RxTx_ysp);
		return;

	case RxTx_zsp:	// posizione z sensore di preset
		Get_Fparm(&zsp,	RxTx_zsp);
		return;

	case RxTx_asp:	// altezza sensore di preset
		Get_Fparm(&asp,	RxTx_asp);
		return;

	case RxTx_dzs:	// discesa z sul sensore
		Get_Fparm(&dzs,	RxTx_dzs);
		return;

	case RxTx_mdz:	// max discesa z
		Get_Fparm(&mdz,	RxTx_mdz);
		return;

	case RxTx_zam:	// spessore materiale
		Get_Fparm(&zam,	RxTx_zam);
		return;

	case RxTx_Ram:	// spessore materiale di riferimento
		Get_Fparm(&Ram,	RxTx_Ram);
		return;
		
	case RxTx_opp:	// opzioni preset
		Get_Iparm(&opp,	RxTx_opp);
		return;
	
	case RxTx_tpu:	// tolleranza preset utensile
		Get_Fparm(&tpu, RxTx_tpu);
		return;

// controllo allarmi ----------------------------------------------


	case RxTx_cka:	// controllo allarmi
		Get_Iparm(&cka,	RxTx_cka);
		return;

	case RxTx_saz:	// stato azionamenti
		Get_Iparm(&saz,	RxTx_saz);
		return;

	case RxTx_maz:	// maschera azionamenti
		Get_Iparm(&maz,	RxTx_maz);
		return;


// porte di I/O	----------------------------------------------------


	case RxTx_ins:	// porta INS
		if(cmd_get) Send_Iparm(INS_port, RxTx_ins);
		return;

	case RxTx_iax:	// porta IAX
		if(cmd_get) Send_Iparm(IAX_port, RxTx_iax);
	return;

	case RxTx_ina:	//porta	INA
		if(cmd_get) Send_Iparm(INA_port, RxTx_ina);
		return;

	case RxTx_saa:	//porta	SAA
		if(cmd_get) Send_Iparm(SAA_port, RxTx_saa);
		return;

	case RxTx_iav:	//porta	IAV
		if(cmd_get) Send_Iparm(IAV_port, RxTx_iav);
		return;

	case RxTx_ou1:	// per imporre una scrittura nella porta OUT
		Get_Iparm(&OUT1_port, RxTx_ou1);
		return;

	case RxTx_ou2:	// per imporre una scrittura nella porta OUTB
		Get_Iparm(&OUTB_port, RxTx_ou2);
		return;

	case RxTx_ru1:	// stato di reset porta	OUT1
		Get_Iparm(&rout1, RxTx_ru1);
		return;

	case RxTx_ru2:	// stato di reset porta	OUTB
		Get_Iparm(&rout2, RxTx_ru2);
		return;
		
	case RxTx_of1:	// xor porta OUT1
		Get_Iparm(&i, RxTx_of1);
		OUT1_port ^= i;
		return;

	case RxTx_of2:	// xor porta UTB
		Get_Iparm(&i, RxTx_of2);
		OUTB_port ^= i;
		return;

	case RxTx_ipl:	// ingressi plc
		if(cmd_get)
			Send_Iplc(plc_ingressi);
		return;

	case RxTx_upl:	// uscite plc
		if(!cmd_get){
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			i = atoi(Get_buf);
			Get_Val();
			plc_uscite = atoi(Get_buf);
		}
		else
			Send_Uplc(plc_uscite);
		return;
		
	case RxTx_rpl:	// reset uscite plc
		Get_Iparm(&rpl, RxTx_rpl);
		return;


// cambio utensile -------------------------------------------------


	case RxTx_ntc:	// numero torretta corrente
		Get_Iparm(&ntc,	RxTx_ntc);
		flag_Agg_CU=1;
		return;

	case RxTx_nts:	// numero torretta selezionata
		Get_Iparm(&nts,	RxTx_nts);
		return;

	case RxTx_sdc:	// stato del cono
		Get_Iparm(&sdc,	RxTx_sdc);
		flag_Agg_CU=1;
		return;

	case RxTx_acu:	// abilita cu
		Get_Iparm(&acu,	RxTx_acu);
	return;

	case RxTx_ciu:	// controllo integrità utensile
		Get_Iparm(&ciu,	RxTx_ciu);
		return;

	case RxTx_cil:	// controllo integrità lastre
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		
		for (i=0; i<11;i++) {
			Get_Val();
			Lastre[i] = atoi(Get_buf);
		}
		return;

	case RxTx_cld:	// controllo lastre disabilitato
		Get_Iparm(&cld,	RxTx_cld);
		return;

	case RxTx_MCU:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf);
		
		if(i<0 || i>=MAX_UTENSILI)
			return;
		
		Get_Val();
		Mag_Utensili[i].stato	= atoi(Get_buf);
		Get_Val();
		Mag_Utensili[i].Xpos	= atof(Get_buf);
		Get_Val();
		Mag_Utensili[i].Ypos	= atof(Get_buf);
		Get_Val();
		Mag_Utensili[i].preset	= atof(Get_buf);
		Get_Val();
		Mag_Utensili[i].dxs		= atof(Get_buf);
		Get_Val();
		Mag_Utensili[i].dys		= atof(Get_buf);
		Get_Val();
		Mag_Utensili[i].radius	= atof(Get_buf);
		Get_Val();
		Mag_Utensili[i].integro	= atoi(Get_buf);
		Get_Val();
		Mag_Utensili[i].gemello	= atoi(Get_buf);
		flag_Agg_CU=1;
		return;

	case RxTx_PCU:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		nmt = atoi(Get_buf);	// numero massimo torrette
		Get_Val();
		dcl = atoi(Get_buf);	// delay on clamp
		Get_Val();
		zdp = atof(Get_buf);	// posizione Z di deposito
		Get_Val();
		zpl = atof(Get_buf);	// posizione Z di prelievo
		Get_Val();
		zsv = atof(Get_buf);	// posizione Z di svincolo
		return;


// assi di rotazione -----------------------------------------------


	case RxTx_aar:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		aar = atoi(Get_buf);	// Abilita Assi	di Rotazione
		Get_Val();
		sABC = atoi(Get_buf);	// scambia A,B,C
		Get_Val();
		sgA = atof(Get_buf);	// segno A
		Get_Val();
		sgB = atof(Get_buf);	// segno B
		Get_Val();
		sgC = atof(Get_buf);	// segno C
		Get_Val();
		sgV = atof(Get_buf);	// segno V
		Get_Val();
		sgW = atof(Get_buf);	// segno W
		Get_Val();
		p0A = atof(Get_buf);	// pos 0 asse A
		Get_Val();
		p0B = atof(Get_buf);	// pos 0 asse B
		Get_Val();
		p0C = atof(Get_buf);	// pos 0 asse C
		Get_Val();
		p0V = atof(Get_buf);	// pos 0 asse V
		Get_Val();
		p0W = atof(Get_buf);	// pos 0 asse W
		return;

	case RxTx_cra:	
		if(cmd_get) return;
					// centro di rotazione assi
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		cxa = atof(Get_buf);	// centro X
		Get_Val();
		cya = atof(Get_buf);	// centro Y
		Get_Val();
		cza = atof(Get_buf);	// centro Z


// ripetizioni	-----------------------------------------------------


	case RxTx_Rpa:				// abilita ripetizioni
		Get_Iparm(&rpa,	RxTx_Rpa);
		return;

	case RxTx_npr:				// n.ro	prima ripetizione
		Get_Iparm(&npr,	RxTx_npr);
		return;

	case RxTx_Rip:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		nrx = atoi(Get_buf);	// n.ro	ripetizioni in x
		Get_Val();
		nry = atoi(Get_buf);	// n.ro	ripetizioni in y
		Get_Val();
		nrz = atoi(Get_buf);	// n.ro	ripetizioni in z
		Get_Val();
		rdx = atof(Get_buf);	// distanza ripetizioni	in x
		Get_Val();
		rdy = atof(Get_buf);	// distanza ripetizioni	in y
		Get_Val();
		rdz = atof(Get_buf);	// distanza ripetizioni	in z
		Get_Val();
		qzs = atof(Get_buf);	// quota z di sicurezza
		return;


// multi -----------------------------------------------------------


	case RxTx_cma:	// Abilitazione	al conteggio lavorazioni
		Get_Iparm(&cma, RxTx_cma);
		return;

	case RxTx_cmi:	// contatore multi lavorazioni
		Get_Iparm(&cmi, RxTx_cmi);
		if(!cmd_get && cmi == 0){
			matrice_posizioni.index = 0;
			cnt_req_controllo_integrita = 0;
		}
		return;

	case RxTx_nmi:	// numero totale multi lavorazioni
		Get_Iparm(&nmi, RxTx_nmi);
		return;

	case RxTx_rdp:	// Richiesta di	pausa
		Get_Iparm(&rdp, RxTx_rdp);
		return;

	case RxTx_pxp:	// posizione x di pausa
		Get_Fparm(&pxp, RxTx_pxp);
		return;

	case RxTx_pyp:	// posizione y di pausa
		Get_Fparm(&pyp, RxTx_pyp);
		return;

	case RxTx_pzp:	// posizione z di pausa
		Get_Fparm(&pzp, RxTx_pzp);
		return;


// sequenza vettori ----------------------------------------------------


	case RxTx_seq:
		if(cmd_get)
			return;
			
		j = (int)valore_float;

		if(j > nro_max_vettori) j = nro_max_vettori;	// SqV e' un buffer circolare da nro_max_vettori elementi
		if(j < 0) j = 0;
	
		for (i=0; i<j; i++) {
				m=sprintf(usb_buf,"[%4d] %i,  %.3f,  %.3f,  %.3f,  %.3f,  %.3f, %.3f\r\n",
				i+1,
				SqV[i].len,
				SqV[i].Vim, SqV[i].Vfm,	SqV[i].Vmt, SqV[i].Acc,	SqV[i].Kinterp_max,	SqV[i].Kinterp_fin);
				Write_stringa(usb_buf,m);
				Delay_Msec(50);
		}
		return;


// configurazione assi -----------------------------------------------


	case RxTx_cfa:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf);
		
		if(i<0 || i>=MAX_CFA)
			return;
		
		Get_Val();
		cfg_ax[i].Pa = atoi(Get_buf);	// presenza asse
		Get_Val();
		cfg_ax[i].Fm = atoi(Get_buf);	// flag	motore
		Get_Val();
		cfg_ax[i].Ni = atof(Get_buf);	// numero impulsi
		Get_Val();
		cfg_ax[i].Pv = atof(Get_buf);	// passo vite
		Get_Val();
		cfg_ax[i].Qr = atof(Get_buf);	// rapporto riduzione
		Get_Val();
		cfg_ax[i].Dr = atoi(Get_buf);	// direzione asse
		Get_Val();
		cfg_ax[i].Pe = atoi(Get_buf);	// presenza encoder
		Get_Val();
		cfg_ax[i].De = atoi(Get_buf);	// direzione encoder
		Get_Val();
		cfg_ax[i].Ne = atof(Get_buf);	// impulsi encoder
		Get_Val();
		cfg_ax[i].Ei = atof(Get_buf)/1000.0;	// errore inseguimento
		Get_Val();
		cfg_ax[i].Li = atof(Get_buf);	// limite inferiore
		Get_Val();
		cfg_ax[i].Ls = atof(Get_buf);	// limite superiore
		Get_Val();
		cfg_ax[i].mx_Vel = atof(Get_buf);// velocità max
		Get_Val();
		cfg_ax[i].mx_Acc = atof(Get_buf);// accelerazione max
		Get_Val();
		cfg_ax[i].Ez = atof(Get_buf);	// errore azzeramento su encoder
		return;


// tavola rotante ----------------------------------------------------

	case RxTx_sTR:
		return;

	case RxTx_csm:
		return;

	case RxTx_ppm:
		return;

	case RxTx_dl1:
		return;

	case RxTx_dl2:
		return;

	case RxTx_dl3:
		return;


// Allineamento	lastre --------------------------------------


	case RxTx_aal:	// Allineamento	lastre
		Get_Iparm(&aal,	RxTx_aal);
		return;

	case RxTx_fal:	// flag	allineamento lastre
		Get_Iparm(&fal,	RxTx_fal);
		return;

	case RxTx_cha:	// correzione H	in allineamento	lastre
		Get_Fparm(&cha,	RxTx_cha);
		return;

	case RxTx_ntl:	// n.ro trascina lastre
		Get_Iparm(&ntl, RxTx_ntl);
		return;

	case RxTx_DAL:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf);
		Get_Val();
		Lastra[i].flag = atoi(Get_buf);
		Get_Val();
		Lastra[i].idx_G = atoi(Get_buf);
		Lastra[i].dxc2 = 0;
		Get_Val();
		Lastra[i].dyc2 = atof(Get_buf);
		Get_Val();
		Lastra[i].dxph = atof(Get_buf);
		Get_Val();
		Lastra[i].dyph = atof(Get_buf);
		return;

	case RxTx_DAX:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf);
		
		if(i<0 || i>=4)
			return;
		
		Get_Val();
		Lastra[i].flag = atoi(Get_buf);
		Get_Val();
		Lastra[i].idx_G = atoi(Get_buf);
		Get_Val();
		Lastra[i].dxc2 = atof(Get_buf);
		Get_Val();
		Lastra[i].dyc2 = atof(Get_buf);
		Get_Val();
		Lastra[i].dxph = atof(Get_buf);
		Get_Val();
		Lastra[i].dyph = atof(Get_buf);
		return;
		
	case RxTx_DAE:
		if(cmd_get) return;
		
		//Dati allineamento lastra ESTESI:
		//Indica:
		
		//Identifica che non specifica alcuna G ma le coordinate!
		Lastra[i].idx_G=0;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		//Indice della lastra
		Get_Val();
		i = atoi(Get_buf);
		
		
		if(i<0 || i>=4)
			return;
		
		
		//Flag lastra: 0x1==>valida, 0x8==>eseguito allineamento
		Get_Val();
		Lastra[i].flag = atoi(Get_buf);
		//Posizione X assoluta del primo foro
		Get_Val();
		Lastra[i].xc1 = atof(Get_buf);
		//Posizione Y assoluta del primo foro
		Get_Val();
		Lastra[i].yc1 = atof(Get_buf);
		//Posizione X relativa del secondo foro
		Get_Val();
		Lastra[i].dxc2 = atof(Get_buf);
		Lastra[i].xc2 = Lastra[i].xc1+Lastra[i].dxc2;
		//Posizione Y relativa del secondo foro
		Get_Val();
		Lastra[i].dyc2 = atof(Get_buf);
		Lastra[i].yc2 = Lastra[i].yc1+Lastra[i].dyc2;
		//Posizione X relativa del punto di preset
		Get_Val();
		Lastra[i].dxph = atof(Get_buf);
		//Posizione Y relativa del punto di preset
		Get_Val();
		Lastra[i].dyph = atof(Get_buf);
		//Z discesa in rapito
		Get_Val();
		Lastra[i].zrapido=atof(Get_buf);
		return;
		
	case RxTx_MPL:{
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		Map_Lastra.flag	= atoi(Get_buf);
		Get_Val();
		Map_Lastra.xc1 = atof(Get_buf);
		Get_Val();
		Map_Lastra.yc1 = atof(Get_buf);
		Get_Val();
		Map_Lastra.xc2 = atof(Get_buf);
		Get_Val();
		Map_Lastra.yc2 = atof(Get_buf);
		Get_Val();
		Map_Lastra.zrapido = atof(Get_buf);
		Get_Val();
		Map_Lastra.risxy = atof(Get_buf);
		
		float deltax = Map_Lastra.xc2 -	Map_Lastra.xc1;
		float deltay = Map_Lastra.yc2 -	Map_Lastra.yc1;

		Map_Lastra.ndiv_x = (int)(fabs(deltax)/Map_Lastra.risxy) +1;
		Map_Lastra.ndiv_y = (int)(fabs(deltay)/Map_Lastra.risxy) +1;

		Map_Lastra.delta_x = deltax /(float)Map_Lastra.ndiv_x;
		Map_Lastra.delta_y = deltay /(float)Map_Lastra.ndiv_y;

		return;}

// tastatore ------------------------------------------------


	case RxTx_prb:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		probe_flag = atoi(Get_buf);		// flag
		Get_Val();
		probe_addr = atoi(Get_buf);		// addr
		Get_Val();
		probe_X = atof(Get_buf);		// offset X
		Get_Val();
		probe_Y = atof(Get_buf);		// offset Y
		Get_Val();
		probe_Z = atof(Get_buf);		// preset Z
		Get_Val();
		probe_zrapido = atof(Get_buf);	// z rapido
		Get_Val();
		probe_zlimite = atof(Get_buf);	// z limite
		Get_Val();
		probe_zsic = atof(Get_buf);		// z sicurezza
		Get_Val();
		probe_tolleranza_ricerca_centro = atof(Get_buf);	// probe_tolleranza_ricerca_centro
		Get_Val();
		probe_tool = atoi(Get_buf);	// torretta usata come probe
		Get_Val();
		probe_massima_ricerca = atof(Get_buf);	// massima ricerca probe in allinea lastra
		return;
		
	case RxTx_cal:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		cage_axis = atoi(Get_buf);		// n.ro asse usato per il calibro lineare
		Get_Val();
		cage_X = atof(Get_buf);		// offset X
		Get_Val();
		cage_Y = atof(Get_buf);		// offset Y
		Get_Val();
		cage_Z = atof(Get_buf);		// preset Z
		Get_Val();
		cage_zrapido = atof(Get_buf);	// z rapido
		Get_Val();
		cage_zlimite = atof(Get_buf);	// z limite
		Get_Val();
		cage_pos_allarme = atof(Get_buf);	// lettura di allarme
		Get_Val();
		cage_delay = atof(Get_buf);	// ritardo millisecondi lettura calibro
		
		calReadDataSize = cage_delay * ((float)msec/CAL_READ_PERIOD);
		if(calReadDataSize>CAL_READ_DATA_SIZE)
			calReadDataSize=0;
			
		return;	
		
	case RxTx_daa:
		if(cmd_get) return;
		
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		i = atoi(Get_buf) -1;
		
		if(i<0 || i>=MAX_DAA)
			return;
		
		Get_Val();
		daa_data[i].flag = atoi(Get_buf);
		Get_Val();
		daa_data[i].xpos = atof(Get_buf);
		Get_Val();
		daa_data[i].ypos = atof(Get_buf);
		Get_Val();
		daa_data[i].hvalue = atof(Get_buf);
		return;


// satinatrice ------------------------------------------------


	case RxTx_sat:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		satin_X = atof(Get_buf);		// offset X
		Get_Val();
		satin_Y = atof(Get_buf);		// offset Y
		Get_Val();
		satin_Z20 = atof(Get_buf);		// preset Z T20
		Get_Val();
		satin_Z21 = atof(Get_buf);		// preset Z T21
		Get_Val();
		satin_Z22 = atof(Get_buf);		// preset Z T22
		Get_Val();
		satin_Z23 = atof(Get_buf);		// preset Z T23
		Get_Val();
		satin_offset_x = atof(Get_buf);	// offset x
		Get_Val();
		satin_offset_y = atof(Get_buf);	// offset y
		Get_Val();
		satin_flag = atoi(Get_buf);		// applica offset
		Get_Val();
		nus = atoi(Get_buf);		// numero utensile corrente
		return;



// carica anelli --------------------------------------------


	case RxTx_lca:				// pos.	di lavoro
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		CA_poslav_X = atof(Get_buf);	// X
		Get_Val();
		CA_poslav_Y = atof(Get_buf);	// Y
		Get_Val();
		CA_poslav_Z = atof(Get_buf);	// Z
		Get_Val();
		CA_poslav_A = atof(Get_buf);	// A
		Get_Val();
		CA_poslav_C = atof(Get_buf);	// C
		return;

	case RxTx_pca:				// pos.	di prelievo
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		CA_pospre_X = atof(Get_buf);	// X
		Get_Val();
		CA_pospre_Y = atof(Get_buf);	// Y
		Get_Val();
		CA_pospre_Z = atof(Get_buf);	// Z
		Get_Val();
		CA_pospre_A = atof(Get_buf);	// A
		Get_Val();
		CA_pospre_C = atof(Get_buf);	// C
		return;

	case RxTx_dca:				// pos.	di deposito
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		CA_posdep_X = atof(Get_buf);	// X
		Get_Val();
		CA_posdep_Y = atof(Get_buf);	// Y
		Get_Val();
		CA_posdep_Z = atof(Get_buf);	// Z
		Get_Val();
		CA_posdep_A = atof(Get_buf);	// A
		Get_Val();
		CA_posdep_C = atof(Get_buf);	// C
		return;


// carica lastra ----------------------------------------


	case RxTx_ycl:	// trascinamento Y nel carica lastra
		Get_Fparm(&ycl,	RxTx_ycl);
		return;

/*		case RxTx_ntl:	// n.ro trascina lastre
		Get_Iparm(&ntl,	RxTx_ntl);
		return;
*/

// spegnimento degli accessori --------------------------


	case RxTx_fsa:
		Get_Iparm(&flag_acs, RxTx_fsa);
		return;


// Mappatura --------------------------------------------


	case RxTx_mre:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		ra = atof(Get_buf);
		Get_Val();
		esx = atof(Get_buf);
		Get_Val();
		esy = atof(Get_buf);
		Get_Val();
		esz = atof(Get_buf);
		Get_Val();
		cos_eo_xy = atof(Get_buf);
		Get_Val();
		sin_eo_xy = atof(Get_buf);
		Get_Val();
		sin_eo_xz = atof(Get_buf);
		Get_Val();
		cos_eo_xz = atof(Get_buf);
		Get_Val();
		sin_eo_yz = atof(Get_buf);
		Get_Val();
		cos_eo_yz = atof(Get_buf);
		return;

	case RxTx_mr1:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		c_erx_xy.ca = atof(Get_buf);
		Get_Val();
		c_erx_xy.cb = atof(Get_buf);
		Get_Val();
		c_erx_xy.r2 = atof(Get_buf);
		return;

	case RxTx_mr2:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		c_ery_xy.ca = atof(Get_buf);
		Get_Val();
		c_ery_xy.cb = atof(Get_buf);
		Get_Val();
		c_ery_xy.r2 = atof(Get_buf);
		return;

	case RxTx_mr3:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		c_erx_xz.ca = atof(Get_buf);
		Get_Val();
		c_erx_xz.cb = atof(Get_buf);
		Get_Val();
		c_erx_xz.r2 = atof(Get_buf);
		return;

	case RxTx_mr4:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		c_erz_xz.ca = atof(Get_buf);
		Get_Val();
		c_erz_xz.cb = atof(Get_buf);
		Get_Val();
		c_erz_xz.r2 = atof(Get_buf);
		return;

	case RxTx_mr5:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		c_ery_yz.ca = atof(Get_buf);
		Get_Val();
		c_ery_yz.cb = atof(Get_buf);
		Get_Val();
		c_ery_yz.r2 = atof(Get_buf);
		return;

	case RxTx_mr6:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		c_erz_yz.ca = atof(Get_buf);
		Get_Val();
		c_erz_yz.cb = atof(Get_buf);
		Get_Val();
		c_erz_yz.r2 = atof(Get_buf);

		Map_enable = 0xaa;
		return;


// diamantatrice --------------------------------------------
//	dst=oxd, oyd, pdz, rgd
//	dcu=nud, od1, od2, od3,	pd1, pd2, pd3, psx, psy, psz, psc


	case RxTx_dst:				// diamantatrice standard
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		oxd = atof(Get_buf);	// offset X
		Get_Val();
		oyd = atof(Get_buf);	// offset Y
		Get_Val();
		pdz = atof(Get_buf);	// preset Z
		Get_Val();
		rgd = atof(Get_buf);	// raggio
		return;

	case RxTx_dcu:				// diamantatrice cu
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		nud = atoi(Get_buf);	// numero utensile
		Get_Val();
		oxd = atof(Get_buf);	// offset X
		Get_Val();
		oyd = atof(Get_buf);	// offset Y
		Get_Val();
		od1 = atof(Get_buf);	// offset 1
		Get_Val();
		od2 = atof(Get_buf);	// offset 2
		Get_Val();
		od3 = atof(Get_buf);	// offset 3
		Get_Val();
		pd1 = atof(Get_buf);	// preset 1
		Get_Val();
		pd2 = atof(Get_buf);	// preset 2
		Get_Val();
		pd3 = atof(Get_buf);	// preset 3
		Get_Val();
		psx = atof(Get_buf);	// pos sgancio x
		Get_Val();
		psy = atof(Get_buf);	// pos sgancio y
		Get_Val();
		psz = atof(Get_buf);	// pos sgancio z
		Get_Val();
		psa = atof(Get_buf);	// pos sgancio a
		Get_Val();
		psb = atof(Get_buf);	// pos sgancio b
		Get_Val();
		psc = atof(Get_buf);	// pos sgancio c
		return;
		
		
// --- sensore a forcella			


	case RxTx_snf:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		sf_xpos = atof(Get_buf);	// pos X
		Get_Val();
		sf_ypos = atof(Get_buf);	// pos Y
		Get_Val();
		sf_apos = atof(Get_buf);	// pos A
		Get_Val();
		sf_bpos = atof(Get_buf);	// pos B
		Get_Val();
		sf_cpos = atof(Get_buf);	// pos C
		Get_Val();
		sf_spessore = atof(Get_buf);// spessore
		Get_Val();
		sf_discesaZ = atof(Get_buf);// discesa Z	
		Get_Val();
		sf_dly = atoi(Get_buf);// dly	
		return;
		
		
// --- parametri F29
		
		
	case RxTx_F29:	
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		pos_carico_A = atof(Get_buf);	// pos A
		Get_Val();
		pos_carico_B = atof(Get_buf);	// pos B
		return;	
		
	

// --- RESIDENTI --------------------------------------

// programmi da 9001 a 90xx
// per ogni programma un buffer da . char

// ricezione stringa
// \prg=[1,2,3...],numero_caratteri,checksum,M707,M701,M713,M712,M00 D2000,M708Y,M702,M703,M715,M02

// in memoria
// 8bit numero_programma [1,2,3...] + int numero_caratteri + int checksum + char M707,M701,M713,M712,M00 D2000,M708Y,M702,M703,M715,M02

	case RxTx_PRG:
		if(cmd_get)
			SendSottoprogrammi(true,"PRG");
		else {
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			i = atoi(Get_buf);		// numero prg
			m = i - 1;
			
			if(m<0 || m>=MAX_SOTTOPROGRAMMI)
				//Segnalare l'errore
				return;	
			
			
			Get_Val();
			int k = atoi(Get_buf);		// numero char
			Get_Val();
			j = atoi(Get_buf);		// checksum
			
			int maxsub = MAX_SOTTOPROGRAMMI;
			int size = SIZE_COMANDI_SOTTOPROGRAMMA;
			
			
			
			if(k>=SIZE_COMANDI_SOTTOPROGRAMMA){
				//Segnalare l'errore
				return;	
			}
			
			//Ferma i sottoprogrammi di IDLE prima di sovrascriverne il contenuto!!
			if(m+9001==M_IDLE_1){
				IdleProgDataValid1=-1;
				Subprogram_Stop(&IdleProgData1);
			}
			else if(m+9001==M_IDLE_2){
				IdleProgDataValid2=-1;
				Subprogram_Stop(&IdleProgData2);
			}

			sottoprogrammi[m].numero_sottoprogramma = i;
			sottoprogrammi[m].numero_byte = k;
			sottoprogrammi[m].checksum = j;
			memset(sottoprogrammi[m].buffer, 0xff, SIZE_COMANDI_SOTTOPROGRAMMA);
			memmove(sottoprogrammi[m].buffer,Get_pnt, k);
		}
		return;
		
	case RxTx_NSP:
		//Set Numero Sottoprogrammi validi in memoria, oppure richiede numero Sottoprogrammi validi
		if(cmd_get){
			int m;
			for(m = 0; m<MAX_SOTTOPROGRAMMI;m++){
				if(sottoprogrammi[m].numero_sottoprogramma != m+1)
				break;	//m+1 poichè il sottoprogramma in pos. 0 è il numero 1
			}
			int i=snprintf(usb_buf,SIZEOF_USB_BUF, "\\NSP=%d\r\n",m);
			Write_stringa(usb_buf,i);
		}
		else{
			Get_pnt=stringa_cmd+5;
			Get_Val();
			m = atoi(Get_buf);
			if(m<0 || m>=MAX_SOTTOPROGRAMMI)
				return;
			memset(&sottoprogrammi[m],0,(MAX_SOTTOPROGRAMMI-m)*sizeof(SOTTOPROGRAMMA));
		}
		return;

	case RxTx_SPR:	// salva programmi residenti
		i = SalvaResidenti(AREA_RESIDENTI_EXT);
		if (!i)	Send_Iparm(999,	RxTx_PRG);
		else Send_Iparm(990, RxTx_PRG);
		return;


	case RxTx_RPR:	// richiesta programma residente
		Get_Iparm(&m, RxTx_RPR);
		m-=9000;
		SendSottoprogramma(m,"PRG",true);
		return;
		
		
	case RxTx_XPR:	// richiesta programmi residenti
		SendSottoprogrammi(true,"XPR");
		return;
	
	case RxTx_NRF:
		//Set Numero Reference validi in memoria, oppure richiede numero reference validi
		if(cmd_get){
			int m;
			for(m = 0; m<MAX_REFERENCE;m++){
				if(reference[m].codice != m)
					break;
			}
			int i=sprintf(usb_buf, "\\NRF=%d\r\n",m);
			Write_stringa(usb_buf,i);
		}
		else{
			Get_pnt=stringa_cmd+5;
			Get_Val();
			m = atoi(Get_buf);
			if(m<0 || m>=MAX_REFERENCE)
				return;
			memset(&reference[m],0,(MAX_REFERENCE-m)*sizeof(REFERENCE));
		}
		return;

		
	case RxTx_REF:
		if(cmd_get)
			SendReference();
		else{
			CheckSum(stringa_cmd);
			Get_pnt=stringa_cmd+5;
			Get_Val();
			m = atoi(Get_buf);		
			
			if(m<0 || m>=MAX_REFERENCE)
				return;
			
			reference[m].codice = m;			// numero reference
			Get_Val();
			reference[m].scheda = atoi(Get_buf);// numero scheda
			Get_Val();
			reference[m].bit = atoi(Get_buf);	// bit
			Get_Val();
			reference[m].stato = atoi(Get_buf);	// stato
		}
		return;
	
		
	case RxTx_REI:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		m = atoi(Get_buf);	
		
		if(m<0 || m>=MAX_REFERENCE)
			return;
			
		reference[m].codice = m;			// numero reference
		Get_Val();
		reference[m].scheda = atoi(Get_buf);// numero scheda
		Get_Val();
		reference[m].bit = atoi(Get_buf);	// bit
		Get_Val();
		reference[m].stato = atoi(Get_buf);	// stato
		i = Read_IO(m);
		j = sprintf(usb_buf, "\\REI=%d\r\n", i);
		Write_stringa(usb_buf,j);
		return;

	case RxTx_REO:
		CheckSum(stringa_cmd);
		Get_pnt=stringa_cmd+5;
		Get_Val();
		m = atoi(Get_buf);	
		
		if(m<0 || m>=MAX_REFERENCE)
			return;
			
		reference[m].codice = m;			// numero reference
		Get_Val();
		reference[m].scheda = atoi(Get_buf);// numero scheda
		Get_Val();
		reference[m].bit = atoi(Get_buf);	// bit
		Get_Val();
		reference[m].stato = atoi(Get_buf);	// stato
		Write_IO(m);
		return;
		
		
	case RxTx_alm:
		Get_Iparm(&Alarms, RxTx_alm);
		return;
			
	case RxTx_al2:
		Get_Iparm(&Alarms2, RxTx_al2);
		return;
		
		
	case RxTx_clk:
		Get_Iparm(&rx_value, RxTx_clk);
		return;

					
	case RxTx_m3d:

		Get_pnt=stringa_cmd+5;
		Get_Val();
		Vx[Ax].DiffGB = atoi(Get_buf);	// pos X
		Get_Val();
		Vx[Ay].DiffGB = atoi(Get_buf);	// pos Y
		Get_Val();
		Vx[Az].DiffGB = atoi(Get_buf);	// pos Z
		Get_Val();
		Vx[Aa].DiffGB = atoi(Get_buf);	// pos A
		Get_Val();
		Vx[Ab].DiffGB = atoi(Get_buf);	// pos B
		Get_Val();
		Vx[Ac].DiffGB = atoi(Get_buf);	// pos C
		return;
	
		
	case RxTx_rfo:
		Get_pnt=stringa_cmd+5;
		Get_Val();
		rfposx = atof(Get_buf);	// pos X
		Get_Val();
		rfposy = atof(Get_buf);	// pos Y
		Get_Val();
		rfzrapido = atof(Get_buf);	
		Get_Val();
		rfzlimite = atof(Get_buf);	
		Get_Val();
		mrulli = atof(Get_buf);
		return;	
	}
}

segment("pm_sdram") void SendSottoprogrammi(bool separatore_virgola,char *cmd) {
	int numero_sottoprogramma;
	for(numero_sottoprogramma = 1; numero_sottoprogramma<=MAX_SOTTOPROGRAMMI;numero_sottoprogramma++)
		SendSottoprogramma(numero_sottoprogramma,cmd,separatore_virgola);
		
	//Finito
	int i=sprintf(usb_buf, "\\%s=9999\r\n",cmd);
	Write_stringa(usb_buf,i);
}


//numero_programma = 1,2,3...
segment("pm_sdram") void SendSottoprogramma(int numero_programma,char *cmd,bool separatore_virgola) {
	
	//L'indice è il numero programma - 1
	int m = numero_programma-1;
	if(m<0 || m>=MAX_SOTTOPROGRAMMI) return;
	if(sottoprogrammi[m].numero_sottoprogramma != m+1) return;	//m+1 poichè il sottoprogramma in pos. 0 è il numero 1
	
	//Invia le righe una per volta, in memoria sono separate da virgola!
	
	if(!separatore_virgola){
		int n = 1;
		int i=sprintf(usb_buf, "\\%s=%i\r\n",cmd,sottoprogrammi[m].numero_sottoprogramma+9000);
		Write_stringa(usb_buf,i);
		
		i = 0;
		
		while(i<sottoprogrammi[m].numero_byte){
			sprintf(usb_buf, "%d ", n);
			int j = strlen(usb_buf);
			char c = sottoprogrammi[m].buffer[i];
			while(c != 0xff && c != ',' && j+2<SIZEOF_USB_BUF){
				usb_buf[j] = c;
				j++;
				i++;
				c = sottoprogrammi[m].buffer[i];
			}
			usb_buf[j++] = 0x0d;
			usb_buf[j++] = 0x0a;
			Write_stringa(usb_buf,j);
			i++;
			n++;
			if(c==0xff) break;
		}
	}
	else{
		int size = sottoprogrammi[m].numero_byte;
		if(size>SIZE_COMANDI_SOTTOPROGRAMMA) size = SIZE_COMANDI_SOTTOPROGRAMMA;

		sprintf(usb_buf, "\\%s=%i=",cmd, sottoprogrammi[m].numero_sottoprogramma+9000);
		int len = strlen(usb_buf);
		memcpy(usb_buf+len,sottoprogrammi[m].buffer,size);
		usb_buf[size+len] = 0;
		strcat(usb_buf,"\r\n");
		size = strlen(usb_buf);
		Write_stringa(usb_buf,size);
	}
}


segment("pm_sdram") void SendReference(){
	int m;
	for(m = 0; m<MAX_REFERENCE;m++){
		if(reference[m].codice != m)
			break;
			
		int i = sprintf(usb_buf,"\\REF=%d,%d,%d,%d\r\n",m,reference[m].scheda,reference[m].bit,reference[m].stato);
		Write_stringa(usb_buf,i);
	}	
	//Finito
	int i=sprintf(usb_buf, "\\REF=9999\r\n");
	Write_stringa(usb_buf,i);
}

// ----------------------------------------------------------------------------
// funzione:	int Leggi_stringa(char *s, int *fifo_pnt, char *buff, int buff_size)
//
//				Legge la stringa di caratteri e	ritorna	la lunghezza della stringa
//
// argomenti:	puntatore alla fifo di ricezione (cmd o	iso),  buffer stringa
// ritorna:		numero di caratteri letti
//				-1 se la riga supera i 200 caratteri


// Aggiorna i contatori della fifo cmd condivisi con la ISR (Read_Usb_Run), che li incrementa.
// Il decremento e' un read-modify-write: va eseguito con gli interrupt mascherati,
// altrimenti un incremento della ISR potrebbe andare perso.
segment("seg_pmco1") void Consuma_Cmd(int nchar) {

	int mode1 = sysreg_read(sysreg_MODE1);

	sysreg_bit_clr(sysreg_MODE1,IRPTEN);
	cnt_char_cmd -= nchar;
	cnt_stringa_cmd--;
	if(mode1 & IRPTEN)
		sysreg_bit_set(sysreg_MODE1,IRPTEN);
}


segment("seg_pmco1") int LeggiStringa(char *s, int *fifo_pnt, char *buff, int buff_size) {

	int i=0;
	int overflow=0;

	if(cnt_stringa_cmd<=0)	return 0;

	cnt_char_str=0;

	do {

		rx_cks -= (short) s[*fifo_pnt];
		rx_nchar--;

		if((s[*fifo_pnt]!=0x0D) && (s[*fifo_pnt]!=0x0A) && (s[*fifo_pnt]!=0x00)) {
			if(i < buff_size)
				buff[i++]=s[*fifo_pnt];
			else
				overflow=1;		// riga troppo lunga: la scarta fino a fine riga
		}
		cnt_char_str++;

		(*fifo_pnt)++;
		if((*fifo_pnt)	>= L_CMD) *fifo_pnt=0;
		
		if(CountChar++ > Df_min_cr){
			blocco_ricevuto=1;
			CountChar=0;
		}

	} while((s[*fifo_pnt]!=0x0D) && (cnt_char_str <= cnt_char_cmd));
	
	// Il lettore ha scandito piu' caratteri di quelli ricevuti: e' uscito dai dati validi.
	// Riallinea al puntatore di scrittura della ISR e azzera i contatori.
	if(cnt_char_str > cnt_char_cmd) {
		int mode1 = sysreg_read(sysreg_MODE1);
		sysreg_bit_clr(sysreg_MODE1,IRPTEN);
		*fifo_pnt = (int)(cmd_curr_add - cmd_fifo);
		cnt_char_cmd = 0;
		cnt_stringa_cmd = 0;
		if(mode1 & IRPTEN)
			sysreg_bit_set(sysreg_MODE1,IRPTEN);
		cnt_resync_usb++;
		return 0;
	}

	// Aggiorna subito i contatori (non piu' demandato alla ISR tramite flag_extr, che
	// resta sempre 0 e quindi disattiva il relativo blocco in Read_Usb_Run).
	// Questo vale anche in caso di riga scartata, altrimenti i contatori perdono la sincronia.
	Consuma_Cmd(cnt_char_str);

	if(overflow)
		return -1;		// errore ricezione dati

	return(i);
}

segment("pm_sdram") void Write_stringa(char *stringa, int len) {

	int i;
	char *p;

	p = (char *)Rd_fifo_pnt;

	for (i=0; i<len; i++) {
		*p = *stringa;
		stringa++;
		p++;
		if(p == (Rd_fifo+L_RD)) p = (char*)Rd_fifo;
	}
	Rd_fifo_pnt = p;
}

// -------------------------------------------------------------------------


segment("pm_sdram") void Send_Pos_Assi(int flag) {

	int		i, j;
	float	value;

	if(flag == 0 && (ipa & 0x10)){
		//Invio distanza rimanente solo se non sto chiedendo esplicitamente la scrittura
		Send_Dist_Assi(flag);
	}

	for (i=0; i<HMA; i++) {
		if(!Vx[i].Pa) continue;
		if(Vx2[i].Spos != Vx[i].Cpos || flag) {
			float cpos = Vx[i].Cpos;
			Vx2[i].Spos = cpos;
			value =	(float)cpos * Vx[i].Fix;
			value+=((float)Vx[i].Ngiri * Vx[i].Pv);

			j=sprintf(usb_buf,"\\xpc=%.3f\r\n", value);
			usb_buf[1] = Vx[i].Sa | 0x20;
			Write_stringa(usb_buf,j);

			// posizione encoder
			if(asw==137) {
				if(BitTest(Vx[i].Pe,pe_presenza_enc)) {
					value = ((float)Vx[i].Ngiri * Vx[i].Pv) + (float)Vx[i].Epos * Vx[i].Fie;
					j=sprintf(usb_buf,"\\enx=%.3f\r\n", value);
					usb_buf[3] = Vx[i].Sa | 0x20;
					Write_stringa(usb_buf,j);
				}
			}
		}
	}
}

// -------------------------------------------------------------------------


segment("pm_sdram") void Send_Dist_Assi(int flag) {

	float	value;

	if(flag) Vx2[Ax].Sdis = -1;
	if(Vx2[Ax].Sdis != Vx[Ax].Cpos) {
		Vx2[Ax].Sdis = Vx[Ax].Cpos;
		value =	0.0;
		if(status & stato_run)	{
			if(SqV[vct_out].flag_assi & xmove_c) {		// se movimento	non nullo, asse	da muovere
				value =	SqV[vct_out].xid + SqV[vct_out].cosx * (float)SqV[vct_out].len - (float)Vx[Ax].Cpos;
				value *= Vx[Ax].Fix;
			}
		}
		Send_Fparm(value, RxTx_xds);
	}

	if(flag) Vx2[Ay].Sdis = -1;
	if(Vx2[Ay].Sdis != Vx[Ay].Cpos) {
		Vx2[Ay].Sdis = Vx[Ay].Cpos;
		value =	0.0;
		if(status & stato_run)	{
			if(SqV[vct_out].flag_assi & ymove_c) {		// se movimento	non nullo, asse	da muovere
				value =	SqV[vct_out].yid + SqV[vct_out].cosy * (float)SqV[vct_out].len - (float)Vx[Ay].Cpos;
				value *= Vx[Ay].Fix;
			}
		}
		Send_Fparm(value, RxTx_yds);
	}

	if(flag) Vx2[Az].Sdis = -1;
	if(Vx2[Az].Sdis != Vx[Az].Cpos) {
		Vx2[Az].Sdis = Vx[Az].Cpos;
		value =	0.0;
		if(status & stato_run)	{
			if(SqV[vct_out].flag_assi & zmove_c) {		// se movimento	non nullo, asse	da muovere
				value =	SqV[vct_out].zid + SqV[vct_out].cosz * (float)SqV[vct_out].len - (float)Vx[Az].Cpos;
				value *= Vx[Az].Fix;
			}
		}
		Send_Fparm(value, RxTx_zds);
	}
}


// -------------------------------------------------------------------------


segment("pm_sdram") void Send_Err_Assi(void) {

	int		i, j;

	for (i=0; i<HMA; i++) {
		if(Vx[i].Pa) {
			j=sprintf(usb_buf,xer_fmt, (float)Vx[i].xErr * Vx[i].Fix);
			usb_buf[1] = Vx[i].Sa | 0x20;
			Write_stringa(usb_buf,j);
		}
	}
}


segment("pm_sdram") void Send_Pos_Iniziali(void) {

	int		i;
	float	*p, *q;

	for (i=0; i<HMA; i++) {
		if(!Vx[i].Pa) continue;
		p = (float*)&xpi + i;
		q = (float*)&old_xpi + i;

		if(*q != *p) {			// variazione di xpi
			*q = *p;
			Send_Fparm(*p, RxTx_xpi+i);
		}
	}
}


// -------------------------------------------------------------------------

segment("pm_sdram") void Send_All(int flag) {

	int		i, m;
	
	// versione
	if(!flag) {
		//Invio di tutti i parametri, specifica che si tratta di versione BETA!
		strcpy(usb_buf,"SCNC FW VERSION C27\r\n");
		Write_stringa(usb_buf,strlen(usb_buf));
		
		strcpy(usb_buf,"FLASH_32Mb_EXT\r\n");
		Write_stringa(usb_buf,strlen(usb_buf));
			
		Send_Iparm(vrs, RxTx_vrs);
		Send_Iparm(TTM, RxTx_TTM);
		Send_Iparm(100,	RxTx_eqp);
	}


	// [setup]
	if(!flag || (flag==Rid_setup) || (flag==Rid_setup_fw)) {
		
		Plc_Attivo = 0;

		if(cgm == TGM_ATC && cmu == TMU_STD) {
			strcpy(usb_buf, msg_cfg[0][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgm == TGM_ATC && cmu == TMU_GS) {
			strcpy(usb_buf, msg_cfg[1][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgm == TGM_ATC && cmu == TMU_DS) {
			strcpy(usb_buf, msg_cfg[2][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgm == TGM_MULTI) {
			strcpy(usb_buf, msg_cfg[3][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgm == TGM_MULTI_PNEU) {
			strcpy(usb_buf, msg_cfg[4][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgm == TGM_MONO) {
			strcpy(usb_buf, msg_cfg[5][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgd == GD_DIACU) {
			strcpy(usb_buf, msg_cfg[6][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}
		
		if(cgd == GD_DIASTD_C){
			strcpy(usb_buf, msg_cfg[20][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}
		
		if(cgd == GD_DIASTD_A) {
			strcpy(usb_buf, msg_cfg[7][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}
		
		if(cgd == GD_DIASTD_B) {
			strcpy(usb_buf, msg_cfg[8][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(cgd == GD_DIALAMA) {
			strcpy(usb_buf, msg_cfg[9][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(acs & Carica_lastra) {
			strcpy(usb_buf, msg_cfg[10][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
			Plc_Attivo++;
		}

		if(acs & Carica_lastra2) {
			strcpy(usb_buf, msg_cfg[11][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
			Plc_Attivo++;
		}
		
		if(acs & Carica_lastra3) {
			strcpy(usb_buf, msg_cfg[12][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
			Plc_Attivo++;
		}

		if(acs & Tastatore) {
			strcpy(usb_buf, msg_cfg[13][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(acs & Satinatrice) {
			strcpy(usb_buf, msg_cfg[14][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		if(acs & Guillocher) {
			strcpy(usb_buf, msg_cfg[15][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}
		
		if(acs & Cambio_anelli) {
			strcpy(usb_buf, msg_cfg[16][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
			Plc_Attivo++;
		}

		if(acs & Giratubo) {
			strcpy(usb_buf, msg_cfg[17][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
			Plc_Attivo++;
		}

		if(acs & Controllo_morse) {
			strcpy(usb_buf, msg_cfg[18][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
			Plc_Attivo++;
		}
		
		if(acs & Rototavola) {
			strcpy(usb_buf, msg_cfg[19][lng]);
			Write_stringa(usb_buf,strlen(usb_buf));
		}

		Send_Iparm(opt,	RxTx_opt);
		Send_Iparm(upa,	RxTx_upa);
		Send_Iparm(lng,	RxTx_lng);
		Send_Iparm(acs,	RxTx_acs);
		Send_Iparm(flv,	RxTx_flv);
		Send_Iparm(cgm,	RxTx_cgm);
		Send_Iparm(cmu,	RxTx_cmu);
		Send_Iparm(cgd,	RxTx_cgd);
		Send_Iparm(csl,	RxTx_csl);
		Send_Iparm(asw,	RxTx_asw);
		Send_Iparm(100,	RxTx_eqp);
		Send_Iparm(nio,	RxTx_nio);
		
		
		i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r",
			cmd_usb_tot[RxTx_sfp],
			safety_position.flag,
			safety_position.x,
			safety_position.y,
			safety_position.z,
			safety_position.a,
			safety_position.b,
			safety_position.c,
			safety_position.v,
			safety_position.w
			);
		Write_stringa(usb_buf,i);

		Send_Iparm(Rid_setup, RxTx_rid);
		Send_Iparm(Rid_setup_fw, RxTx_rid);
	}


	// [posizioni iniziali]
	if(!flag || (flag==Rid_pi)) {
		Send_Fparm(xpi,	RxTx_xpi);
		Send_Fparm(ypi,	RxTx_ypi);
		Send_Fparm(zpi,	RxTx_zpi);
		Send_Fparm(api,	RxTx_api);
		Send_Fparm(bpi,	RxTx_bpi);
		Send_Fparm(cpi,	RxTx_cpi);
		Send_Fparm(dyi,	RxTx_dyi);
		Send_Iparm(Rid_pi, RxTx_rid);
	}

	// [posizioni iniziali predefinite]
	if(!flag || (flag==Rid_pp)) {
		for (m=0; m<12;	m++) {
			i=sprintf(usb_buf,"\\%s=%i,%.3f,%.3f,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_G54],
				m,
				G54[m].xpos,
				G54[m].ypos,
				G54[m].zpos,
				G54[m].hpos);
			Write_stringa(usb_buf,i);
		}

		Send_Iparm(Rid_pp, RxTx_rid);
	}


	// [dimensione piano]
	if(!flag) {
		Send_Fparm(Vx[Ax].Ls, RxTx_xpl);
		Send_Fparm(fabs(Vx[Ay].Ls), RxTx_ypl);
	}


	// [fresa]
	if(!flag || (flag==Rid_sp)) {
		Send_Iparm(vcf,	RxTx_vcf);
		Send_Iparm(vmf,	RxTx_vmf);
		Send_Iparm(raf,	RxTx_raf);
		Send_Iparm(neb,	RxTx_neb);
		Send_Iparm(Rid_sp, RxTx_rid);
	}


	// [velocità]
	if(!flag || (flag==Rid_vel)) {
		Send_Fparm(vxr,	RxTx_vxr);
		Send_Fparm(vxi,	RxTx_vxi);
		Send_Fparm(vzr,	RxTx_vzr);
		Send_Fparm(vzi,	RxTx_vzi);
		Send_Fparm(vlx,	RxTx_vlx);
		Send_Fparm(vlz,	RxTx_vlz);
		Send_Iparm(Rid_vel, RxTx_rid);
	}


	// [multi incisione]
	if(!flag || (flag==Rid_multi))	{
		Send_Iparm(cmi,	RxTx_cmi);
		Send_Iparm(nmi,	RxTx_nmi);
		Send_Iparm(cma,	RxTx_cma);
		Send_Iparm(rdp,	RxTx_rdp);
		Send_Fparm(pxp,	RxTx_pxp);
		Send_Fparm(pyp,	RxTx_pyp);
		Send_Fparm(pzp,	RxTx_pzp);
		Send_Iparm(Rid_multi, RxTx_rid);
	}


	// [preset utensile]
	if(!flag || (flag==Rid_preset)) {
		Send_Fparm(zam,	RxTx_zam);
		Send_Fparm(Ram,	RxTx_Ram);
		Send_Fparm(asp,	RxTx_asp);
		Send_Fparm(xsp,	RxTx_xsp);
		Send_Fparm(ysp,	RxTx_ysp);
		Send_Fparm(zsp,	RxTx_zsp);
		Send_Fparm(dzs,	RxTx_dzs);
		Send_Fparm(mdz,	RxTx_mdz);
		Send_Iparm(opp,	RxTx_opp);
		Send_Fparm(tpu,	RxTx_tpu);
		Send_Iparm(Rid_preset, RxTx_rid);
	}


	// [multi_mandrino]
	if(cgm == TGM_MULTI || cgm == TGM_MULTI_PNEU) {
		if(!flag || (flag==Rid_msp)) {
			for (m=0; m<4; m++) Send_MMandrino(m);
			Send_Iparm(Rid_msp, RxTx_rid);
		}
	}


	// [Magazzino Utensile]
	if(cgm == TGM_ATC) {
		if(!flag || (flag==Rid_pcu)) {

			for (m=1; m<=nmt; m++) Send_Mag(m);

			Send_Iparm(nts,	RxTx_nts);
			Send_Iparm(ntc,	RxTx_ntc);
			Send_Iparm(sdc,	RxTx_sdc);
			Send_Iparm(acu,	RxTx_acu);
			Send_Iparm(ciu,	RxTx_ciu);
			Send_Iparm(cld,	RxTx_cld);
			i=sprintf(usb_buf,"\\%s=%i,%i,%.3f,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_PCU], nmt, dcl, zdp, zpl, zsv);
			Write_stringa(usb_buf,i);

			Send_Lastre();
			Send_Iparm(Rid_pcu, RxTx_rid);
		}
	}

	// [Utensili personalizzati]
	if(!flag || (flag==Rid_ct)) {

		for(m=0; m<NUM_CUSTOM_TOOL; m++){
			i=sprintf(usb_buf,"\\%s=%i,%i,%s,%.3f,%.3f,%.3f,%d,%d,%d,%d,%d\r",
				cmd_usb_tot[RxTx_cst],
				m,
				custom_tool[m].flag,
				custom_tool[m].nome,
				custom_tool[m].offset_x,
				custom_tool[m].offset_y,
				custom_tool[m].preset,
				custom_tool[m].ireference_up,
				custom_tool[m].ireference_dw,
				custom_tool[m].isubprogram_on,
				custom_tool[m].isubprogram_off,
				custom_tool[m].isubprogram_preset);
				
			Write_stringa(usb_buf,i);
		}
		Send_Iparm(Rid_ct, RxTx_rid);
	}


	// [ripetizioni]
	if(!flag || (flag==Rid_rp)) {
		Send_Iparm(rpa,	RxTx_Rpa);

		i=sprintf(usb_buf,"\\%s=%i,%i,%i,%.3f,%.3f,%.3f,%.3f\r\n",
			cmd_usb_tot[RxTx_Rip], nrx, nry, nrz, rdx, rdy,	rdz, qzs);
		Write_stringa(usb_buf,i);

		Send_Iparm(Rid_rp, RxTx_rid);
	}

	// [Assi di rotazione]
	if(!flag || (flag==Rid_ar)) {

		i=sprintf(usb_buf,"\\%s=%i,%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
			cmd_usb_tot[RxTx_aar], aar, sABC, sgA, sgB, sgC, sgV, sgW, p0A, p0B, p0C, p0V, p0W);
		Write_stringa(usb_buf,i);

		i=sprintf(usb_buf,"\\%s=%.3f,%.3f,%.3f\r\n",
			cmd_usb_tot[RxTx_cra], cxa, cya, cza);
		Write_stringa(usb_buf,i);

		Send_Iparm(Rid_ar, RxTx_rid);
	}

	// cambio anelli
	if(acs	& Cambio_anelli) {

		if(!flag || (flag==Rid_can)) {

			i=sprintf(usb_buf, lca_fmt,
				cmd_usb_tot[RxTx_lca],
				CA_poslav_X,		// X
				CA_poslav_Y,		// Y
				CA_poslav_Z,		// Z
				CA_poslav_A,		// A
				CA_poslav_C);		// C
			Write_stringa(usb_buf,i);

			i=sprintf(usb_buf, lca_fmt,
				cmd_usb_tot[RxTx_pca],
				CA_pospre_X,		// X
				CA_pospre_Y,		// Y
				CA_pospre_Z,		// Z
				CA_pospre_A,		// A
				CA_pospre_C);		// C
			Write_stringa(usb_buf,i);

			i=sprintf(usb_buf, lca_fmt,
				cmd_usb_tot[RxTx_dca],
				CA_posdep_X,		// X
				CA_posdep_Y,		// Y
				CA_posdep_Z,		// Z
				CA_posdep_A,		// A
				CA_posdep_C);		// C
			Write_stringa(usb_buf,i);

			Send_Iparm(Rid_can, RxTx_rid);
		}
	}


	// diamantatrice cu
	if(cgd == GD_DIACU) {
		if(!flag || (flag==Rid_diacu)) Send_Dia_Cu();
	}


	if(cgd == GD_DIASTD_C || cgd == GD_DIASTD_A || cgd == GD_DIASTD_B || cgd == GD_DIALAMA) {

		if(!flag || (flag==Rid_dia)) {
			
			i=sprintf(usb_buf, dst_fmt,
				cmd_usb_tot[RxTx_dst],
				oxd,		// offset X
				oyd,		// offset Y
				pdz,		// preset Z
				rgd);		// raggio
			Write_stringa(usb_buf,i);
			
			//Invia offset T99
			i=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%d,%.3f,%.3f\r",
				cmd_usb_tot[RxTx_o99],
				t99_flag,
				t99_X,
				t99_Y);
			Write_stringa(usb_buf,i);

			Send_Iparm(Rid_dia, RxTx_rid);
		}
	}


	// configura assi
	if(!flag || (flag==Rid_cfa)) {
		
		for (m=0; m<HMA; m++) {
			i=sprintf(usb_buf, cfa_fmt,
				cmd_usb_tot[RxTx_cfa],
				m,
				cfg_ax[m].Pa,
				cfg_ax[m].Fm,
				cfg_ax[m].Ni,
				cfg_ax[m].Pv,
				cfg_ax[m].Qr,
				cfg_ax[m].Dr,
				cfg_ax[m].Pe,
				cfg_ax[m].De,
				cfg_ax[m].Ne,
				cfg_ax[m].Ei*1000.0,
				cfg_ax[m].Li,
				cfg_ax[m].Ls,
				cfg_ax[m].mx_Vel,
				cfg_ax[m].mx_Acc,
				cfg_ax[m].Ez);
			Write_stringa(usb_buf,i);
		}
		
		
		//Invio collision box
		for(i=0;i<NUM_COLLISION_BOX;i++){
			int rotary_axis_indexes = (collision_box[i].rotary_axis_index1 & 0xF);
			rotary_axis_indexes += (collision_box[i].rotary_axis_index2 & 0xF)<<4;
				
			int j=snprintf(usb_buf,SIZEOF_USB_BUF,"\\%s=%d,%d,%d,%d",cmd_usb_tot[RxTx_cbx],i,collision_box[i].flag,collision_box[i].origin_index, rotary_axis_indexes);
			j+=snprintf(usb_buf+j, SIZEOF_USB_BUF-j,",%.3f,%.3f,%.3f",collision_box[i].pt_min.x,collision_box[i].pt_min.y,collision_box[i].pt_min.z);
			j+=snprintf(usb_buf+j, SIZEOF_USB_BUF-j,",%.3f,%.3f,%.3f",collision_box[i].pt_max.x,collision_box[i].pt_max.y,collision_box[i].pt_max.z);
			j+= snprintf(usb_buf+j, SIZEOF_USB_BUF - j, "\r");
			Write_stringa(usb_buf,j);
		}
		
		Send_Iparm(Rid_cfa, RxTx_rid);
	}


	// allinea lastre
	if(flag==Rid_lastre) {
		Send_Iparm(aal,	RxTx_aal);
		for (m=0; m<3; m++) {
			i=sprintf(usb_buf, dal_fmt,
				cmd_usb_tot[RxTx_DAL],
				m,
				Lastra[m].flag,
				Lastra[m].idx_G,
				Lastra[m].dyc2,
				Lastra[m].dxph,
				Lastra[m].dyph);
				Write_stringa(usb_buf,i);
		}

		Send_Iparm(Rid_lastre, RxTx_rid);
	}

	// mappatura lastre
	if(flag==Rid_mappalastre) {
		i=sprintf(usb_buf, mpl_fmt,
			cmd_usb_tot[RxTx_MPL],
				Map_Lastra.flag,
				Map_Lastra.xc1,
				Map_Lastra.yc1,
				Map_Lastra.xc2,
				Map_Lastra.yc2,
				Map_Lastra.zrapido,
				Map_Lastra.risxy);
		Write_stringa(usb_buf,i);

		Send_Iparm(Rid_mappalastre, RxTx_rid);
	}


	// controllo allarmi
	if(!flag || (flag==Rid_alm)) {
		Send_Iparm(cka,	RxTx_cka);
		Send_Iparm(saz,	RxTx_saz);
		Send_Iparm(maz,	RxTx_maz);
		Send_Iparm(timeout_attesa_carico, RxTx_lwt);
		
		Send_Iparm(Rid_alm, RxTx_rid);
	}

	// tastatore
	if(acs & Tastatore) {
		
		if(!flag || (flag==Rid_daa)) {
			i=sprintf(usb_buf,prb_fmt,
				cmd_usb_tot[RxTx_prb], 
				probe_flag, 
				probe_addr, 
				probe_X, 
				probe_Y, 
				probe_Z, 
				probe_zrapido, 
				probe_zlimite, 
				probe_zsic, 
				probe_tolleranza_ricerca_centro, 
				probe_tool,
				probe_massima_ricerca);
				
			Write_stringa(usb_buf,i);

			i=sprintf(usb_buf,"\\%s=%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_cal],
				cage_axis,
				cage_X,
				cage_Y,
				cage_Z,
				cage_zrapido,
				cage_zlimite,
				cage_pos_allarme,
				cage_delay);
			Write_stringa(usb_buf,i);
			
			i=sprintf(usb_buf,"\\%s=%i,%i,%.3f,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_sir],
				probe3d_flag,
				probe3d_tool,
				probe3d_preset,
				probe3d_offset_X,
				probe3d_offset_Y), 
			Write_stringa(usb_buf,i);
			
			i=sprintf(usb_buf,"\\%s=%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
				cmd_usb_tot[RxTx_pcl],
				pcal_flag,
				pcal_x,
				pcal_y,
				pcal_a,
				pcal_b,
				pcal_zr,
				pcal_zl,
				pcal_h), 
			Write_stringa(usb_buf,i);
			
			for (m=0; m<4; m++) {
				i=sprintf(usb_buf,"\\%s=%i,%i,%.3f,%.3f,%.3f\r\n",
					cmd_usb_tot[RxTx_daa],
					m+1,
					daa_data[m].flag,
					daa_data[m].xpos,
					daa_data[m].ypos,
					daa_data[m].hvalue);
				Write_stringa(usb_buf,i);
			}

			Send_Iparm(Rid_daa, RxTx_rid);
		}

	}
	
	// satinatrice
	if(acs & Satinatrice) {
		if(!flag || (flag==Rid_sat)) {
			i=sprintf(usb_buf,"\\%s=%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d\r\n",
				cmd_usb_tot[RxTx_sat],
				satin_X, 
				satin_Y, 
				satin_Z20, 
				satin_Z21, 
				satin_Z22, 
				satin_Z23, 
				satin_offset_x, 
				satin_offset_y, 
				satin_flag, 
				nus);
				
			Write_stringa(usb_buf,i);

			Send_Iparm(Rid_sat, RxTx_rid);
		}
	}
	
	// sensore a forcella
	if(acs & Sensore_Forcella) {
		if(!flag || (flag==Rid_snf)) {
			i=sprintf(usb_buf, snf_fmt,
				cmd_usb_tot[RxTx_snf], sf_xpos, sf_ypos, sf_apos, sf_bpos, sf_cpos, sf_spessore, sf_discesaZ, sf_dly, sf_offset);
			Write_stringa(usb_buf,i);

			Send_Iparm(Rid_snf, RxTx_rid);
		}
	}

	// parametri F25
	if(csl == CSL_F25) {
		if (!flag || (flag==Rid_F25)) {
			Send_Iparm(LST, RxTx_lst);
			Send_Fparm(Asx, RxTx_Asx);
		    Send_Fparm(Adx, RxTx_Adx);
		    Send_Fparm(Bsx, RxTx_Bsx);
		    Send_Fparm(Bdx, RxTx_Bdx);
		    Send_Fparm(Hsx, RxTx_Hsx);
		    Send_Fparm(Hdx, RxTx_Hdx);

		   	i = sprintf(usb_buf,"\\%s=%.3f,%.3f,%.3f,%.3f\r\n",
		       	cmd_usb_tot[RxTx_F25],
				Apc,
				Bpc,
				Ypc,
				Zpc);
			Write_stringa(usb_buf,i);
			Send_Iparm(Rid_F25, RxTx_rid);
		}
	}
	
	
	// parametri F29
	if(csl == CSL_F29) {
		if(!flag || (flag==Rid_F29)) {
			i=sprintf(usb_buf, "\\%s=%.3f,%.3f\r\n", cmd_usb_tot[RxTx_F29], pos_carico_A, pos_carico_B);
			Write_stringa(usb_buf,i);

			Send_Iparm(Rid_F29, RxTx_rid);
		}
	}
	
	
	
	// [configurazione IO]
	if(!flag || (flag==Rid_conf_IO)) {
			
		Send_Iparm(nio,RxTx_nio);
		Send_Iparm(rout1,RxTx_ru1);
		Send_Iparm(rout2,RxTx_ru2);
		Send_Iparm(rpl,RxTx_rpl);
		
		Send_Iparm(Rid_conf_IO, RxTx_rid);
	}
	
	// [parametri controllo velocita]
	if(!flag || (flag==Rid_par_vel))	{
		//Velocita intersezione
		i=sprintf(usb_buf,
			"\\%s=%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
			cmd_usb_tot[RxTx_via],
			cfg_v.mx_Vel_int[Ax],
			cfg_v.mx_Vel_int[Ay],
			cfg_v.mx_Vel_int[Az],
			cfg_v.mx_Vel_int[Aa],
			cfg_v.mx_Vel_int[Ab],
			cfg_v.mx_Vel_int[Ac],
			cfg_v.mx_Vel_int[Av],
			cfg_v.mx_Vel_int[Aw]);
			
		Write_stringa(usb_buf,i);
		
		// massima accelerazione nelle curve
		Send_Fparm(cfg_v.mx_Acc_Curve, RxTx_mac);
		// massima deviazione nell'analisi interpolazione archi
		Send_Fparm(cfg_v.mx_Dev_Curve, RxTx_mdc);
		
		Send_Iparm(Rid_par_vel, RxTx_rid);
	}
	
	
	// [Parametri personalizzati]
	if(!flag || (flag==Rid_cp)) {

		for(m=0; m<NUM_CUSTOM_PAR; m++){
			//Limita lunghezza nome
			custom_par[m].nome[16]=0;
			i=sprintf(usb_buf,"\\%s=%i,%i,%s,%.3f\r",
				cmd_usb_tot[RxTx_csp],
				m,
				custom_par[m].flag,
				custom_par[m].nome,
				custom_par[m].value);
				
			Write_stringa(usb_buf,i);
		}
		Send_Iparm(Rid_cp, RxTx_rid);
	}

	if(!flag){
		Send_Iparm(Alarms, RxTx_alm);
		Send_Iparm(Alarms2, RxTx_al2);
	}
	
			
	if(!flag || (flag==Rid_rpp)){ //richiesta dati produzione
		Send_Sparm(order_id,RxTx_oid);
		Send_Sparm(file_path,RxTx_fpt);
		Send_Iparm(atp,RxTx_atp);
		
		Send_Iparm(Rid_rpp, RxTx_rid);
	}
	
	
	if(!flag){
		Send_Iparm(Fault, RxTx_flt);
		Send_Iparm(Fault_p, RxTx_flp);
		Send_Iparm(Fault_s, RxTx_fls);
		Send_Iparm(Percent, RxTx_prc);
	
		Send_Iparm(98, RxTx_msg);
	}
}


// --------------------------------------------------------------
segment("pm_sdram") void Write_All(int flag) {

	int		m;

	switch (flag) {
		
		case Rrd_cp:		// [Parametri personalizzati]
			for(m=0;m<NUM_CUSTOM_PAR;m++)
				custom_par_R[m] = custom_par[m];
			break;
		
		case Rrd_setup_fw:
			acs_R = acs;
			cgm_R = cgm;
			cmu_R = cmu;
			csl_R = csl;
			cgd_R = cgd;		
			break;
			
		case Rrd_sat:
			satin_X_R = satin_X;
			satin_Y_R = satin_Y;
			satin_Z20_R = satin_Z20;
			satin_Z21_R = satin_Z21;
			satin_Z22_R = satin_Z22;
			satin_Z23_R = satin_Z23;
			break;
			
		case Rrd_daa:
			probe_flag_R = probe_flag;
			probe_addr_R = probe_addr;
			probe_X_R = probe_X;
			probe_Y_R = probe_Y;
			probe_Z_R = probe_Z;
			probe_zrapido_R = probe_zrapido;
			probe_zlimite_R = probe_zlimite;
			probe_zsic_R = probe_zsic;
			probe_tolleranza_ricerca_centro_R = probe_tolleranza_ricerca_centro;
			probe_tool_R = probe_tool;
			probe_massima_ricerca_R = probe_massima_ricerca;

			for (m=0; m<4; m++) daa_data_R[m] = daa_data[m];
			
			cage_axis_R = cage_axis;
			cage_X_R = cage_X;
			cage_Y_R = cage_Y;
			cage_Z_R = cage_Z;
			cage_zrapido_R = cage_zrapido;		
			cage_zlimite_R = cage_zlimite;
			cage_pos_allarme_R = cage_pos_allarme;
			cage_delay_R = cage_delay;
			
			probe3d_flag_R = probe3d_flag;
			probe3d_tool_R = probe3d_tool;
			probe3d_preset_R = probe3d_preset;
			probe3d_offset_X_R = probe3d_offset_X;
			probe3d_offset_Y_R = probe3d_offset_Y;
			
			pcal_flag_R = pcal_flag;
			pcal_x_R = pcal_x;
			pcal_y_R = pcal_y;
			pcal_a_R = pcal_a;
			pcal_b_R = pcal_b;
			pcal_zr_R = pcal_zr;
			pcal_zl_R = pcal_zl;
			pcal_h_R = pcal_h;
			break;	
				
		case Rrd_tr:
			Dly1_R = Dly1;
			Dly2_R = Dly2;
			Dly3_R = Dly3;
			break;
				
		case Rrd_setup:		// [setup]
			opt_R = opt;
			lng_R = lng;
			upa_R = upa;
			break;

		case Rrd_pi:		// [posizioni iniziali]
			xpi_R = xpi;
			ypi_R = ypi;
			zpi_R = zpi;
			api_R = api;
			bpi_R = bpi;
			cpi_R = cpi;
			break;

		case Rrd_pp:		// [posizioni iniziali predefinite]
			for (m=0; m<12; m++)
				G54_R[m] = G54[m];
			break;

		case Rrd_sp:		// [fresa]
			vcf_R = vcf;
			vmf_R = vmf;
			raf_R = raf;
			neb_R = neb;
			break;

		case Rrd_vel:		// [velocità]
			vxr_R = vxr;
			vxi_R = vxi;
			vzr_R = vzr;
			vzi_R = vzi;
			break;

		case Rrd_multi:		// [lavorazione ripetuta]
			cmi_R = cmi;
			nmi_R = nmi;
			cma_R = cma;
			rdp_R = rdp;
			pxp_R = pxp;
			pyp_R = pyp;
			pzp_R = pzp;
			break;

		case Rrd_preset:	// [preset utensile]
			zam_R = zam;
			Ram_R = Ram;
			asp_R = asp;
			xsp_R = xsp;
			ysp_R = ysp;
			zsp_R = zsp;
			mdz_R = mdz;
			opp_R = opp;
			tpu_R = tpu;
			break;
			
		case Rrd_msp:		// [multi_mandrino]
			for (m=0; m<4; m++)
				MMandrino_R[m] = MMandrino[m];
			break;

		case Rrd_pcu:		// [Magazzino Utensile]
			for (m=0; m<nmt; m++)
				Mag_Utensili_R[m] = Mag_Utensili[m];

			ntc_R = ntc;
			sdc_R = sdc;
			acu_R = acu;
			dcl_R = dcl;
			zdp_R = zdp;
			zpl_R = zpl;
			zsv_R = zsv;
			break;
			
		case Rrd_ct:		// [Utensile personalizzato]
			for(m=0;m<NUM_CUSTOM_TOOL;m++)
				custom_tool_R[m] = custom_tool[m];
			break;

		case Rrd_rp:		// [ripetizioni]
			rpa_R = rpa;
			nrx_R = nrx;
			nry_R = nry;
			rdx_R = rdx;
			rdy_R = rdy;
			qzs_R = qzs;
			break;

		case Rrd_ar:		// [Assi di rotazione]
			aar_R = aar;
			sABC_R = sABC;
			
			sgA_R = sgA;
			sgB_R = sgB;
			sgC_R = sgC;
			sgV_R = sgV;
			sgW_R = sgW;
			

			p0A_R = p0A;
			p0B_R = p0B;
			p0C_R = p0C;
			
			cxa_R = cxa;
			cya_R = cya;
			cza_R = cza;
			break;

		case Rrd_diacu:		// [diamantatrice cu]
			nud_R = nud;
			oxd_R = oxd;
			oyd_R = oyd;
			od1_R = od1;
			od2_R = od2;
			od3_R = od3;
			pd1_R = pd1;
			pd2_R = pd2;
			pd3_R = pd3;
			psx_R = psx;
			psy_R = psy;
			psz_R = psz;
			psa_R = psa;
			psb_R = psb;
			psc_R = psc;
			break;

		case Rrd_dia:		// [diamantatrice]
			oxd_R = oxd;
			oyd_R = oyd;
			pdz_R = pdz;
			rgd_R = rgd;
			
			t99_flag_R = t99_flag;
			t99_X_R = t99_X;
			t99_Y_R = t99_Y;
			break;

		case Rrd_cfa:		// [configura assi]
			for (m=0; m<8; m++)
				cfg_ax_R[m] = cfg_ax[m];
			break;

		case Rrd_alm:		// [controllo allarmi]
			cka_R = cka;
			saz_R = saz;
			maz_R = maz;
			timeout_attesa_carico_R = timeout_attesa_carico;
			break;
			
		case Rrd_snf:			
			sf_xpos_R = sf_xpos;	
			sf_ypos_R = sf_ypos;
			sf_apos_R = sf_apos;
			sf_bpos_R = sf_bpos;
			sf_cpos_R = sf_cpos;
			sf_discesaZ_R = sf_discesaZ;
			sf_dly_R = sf_dly;
			sf_spessore_R = sf_spessore;
			sf_offset_R = sf_offset;
			break;
			
		case Rrd_can:
			memmove(&CA_poslav_X_R, &CA_poslav_X, 15);
			break;
			
		case Rrd_par_vel:	// [parametri velocita intersezione]
			memcpy(&cfg_vR,&cfg_v,sizeof(cfg_v));
			break;	
			
	}

	SalvaParametri(AREA_PARAMETRI_EXT,false);
}


segment("pm_sdram") void Send_MMandrino(int nro) {

	int i=sprintf(usb_buf,"\\%s=%i,%i,%i,%i,%.3f,%.3f,%.3f\r\n",
		cmd_usb_tot[RxTx_ddm],
		nro+1,
		MMandrino[nro].abm,
		MMandrino[nro].tpm,
		MMandrino[nro].neb,
		MMandrino[nro].xpos,
		MMandrino[nro].ypos,
		MMandrino[nro].preset);
	Write_stringa(usb_buf,i);
}


// --------------------------------------------------------------

segment("pm_sdram") void Send_Mag(int torre) {
	
	if(torre<=0 || torre>MAX_UTENSILI)
		return;

	int i=sprintf(usb_buf, mcu_fmt,
			cmd_usb_tot[RxTx_MCU],
			torre,
			Mag_Utensili[torre].stato,
			Mag_Utensili[torre].Xpos,
			Mag_Utensili[torre].Ypos,
			Mag_Utensili[torre].preset,
			Mag_Utensili[torre].dxs,
			Mag_Utensili[torre].dys,
			Mag_Utensili[torre].radius,
			Mag_Utensili[torre].integro,
			Mag_Utensili[torre].gemello);
	Write_stringa(usb_buf,i);
}

// --------------------------------------------------------------

segment("pm_sdram") void Send_Lastre(void) {

	int	i;
	char	buf[10];

	sprintf(usb_buf,"\\%s=", cmd_usb_tot[RxTx_cil]);

	for (i=0; i<10;	i++) {
		sprintf(buf,"%i,", Lastre[i]);
		strcat(usb_buf,	buf);
	}
	sprintf(buf,"\r\n");
	strcat(usb_buf,	buf);
	Write_stringa(usb_buf,strlen(usb_buf));
}

// --------------------------------------------------------------

segment("pm_sdram") void Send_Iso_Line(void) {

	char	* p;
	int		i, m ;

	if(flag_fifo_iso & iso_present) {

		if(isof_blk_in) {

			p = iso_fifo;

			for (i=0; i<isof_blk_in; i++) {
				
				m=sprintf(usb_buf,"[%.4d] ", i+1);
				
				do {
					usb_buf[m] = *p;
					if(*p == 0x0d || *p == 0)	break;
					m++;
					p++;
				} while(m<SIZEOF_USB_BUF-10);
				p++;
				usb_buf[m++] = 0x0d;
				usb_buf[m++] = 0x0a;
				usb_buf[m] = 0;

				//Verifica se ha memoria libera per trasmettere
				int byte_liberi = Rd_fifo_pnt-Rd_curr_add;
				if(byte_liberi<0) byte_liberi+=L_RD;
				byte_liberi=L_RD-byte_liberi;
				while(byte_liberi<m+10){
					Delay_Msec(100);
					byte_liberi = Rd_fifo_pnt-Rd_curr_add;
					if(byte_liberi<0) byte_liberi+=L_RD;
					byte_liberi=L_RD-byte_liberi;
				}
		
				Write_stringa(usb_buf,m);
				
			}
		}
	}
}


// --------------------------------------------------------------


segment("pm_sdram") void Send_Map(int request) {

	int		i, m;
	float   delta_z = 0;
	
	if(request==rq_get_mappatura_lastra){
		//Invia anche i dati MPL	
		i=sprintf(usb_buf, "\\MPL=%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n",
			Map_Lastra.flag,
			Map_Lastra.xc1,
			Map_Lastra.yc1,
			Map_Lastra.xc2,
			Map_Lastra.yc2,
			Map_Lastra.zrapido,
			Map_Lastra.risxy);
				
		Write_stringa(usb_buf,i);
		
		//Invia i dati di mappatura
		if(Map_Lastra.flag == (flg_mappa_abilitato|flg_mappa_eseguito)) {
			for (i=0; i<Map_Lastra.cnt; i++) {
				
				m=sprintf(usb_buf,"X%.6f Y%.6f Z%.6F (%d)\r\n",MAP[i].xpos, MAP[i].ypos, MAP[i].zvalue+delta_z,i);
				
				//Verifica se ha memoria libera per trasmettere
				int byte_liberi = Rd_fifo_pnt-Rd_curr_add;
				if(byte_liberi<0) byte_liberi+=L_RD;
				byte_liberi=L_RD-byte_liberi;
				while(byte_liberi<m+10){
					Delay_Msec(100);
					byte_liberi = Rd_fifo_pnt-Rd_curr_add;
					if(byte_liberi<0) byte_liberi+=L_RD;
					byte_liberi=L_RD-byte_liberi;
				}
		
				Write_stringa(usb_buf,m);
			}
		}
		
		//Termina invio reinviando la richiesta
		i=sprintf(usb_buf,"\\req=%d\r\n",request);
		Write_stringa(usb_buf,i);
	}
	else{
		
		if(Map_Lastra.flag == (flg_mappa_abilitato|flg_mappa_eseguito)) {

			for (i=0; i<Map_Lastra.cnt; i++) {

				m=sprintf(usb_buf,map_fmt,i+1, MAP[i].xpos, MAP[i].ypos, MAP[i].zvalue);

				usb_buf[m] = 0x0d;
				usb_buf[m+1] = 0x0a;
				Write_stringa(usb_buf,m+2);
				Delay_Msec(50);
			}
		}
	}
}


// --------------------------------------------------------------

segment("pm_sdram") void Send_Dia_Cu(void) {

	int i=sprintf(usb_buf, dcu_fmt,
		cmd_usb_tot[RxTx_dcu],
		nud,		// numero utensile
		oxd,		// offset X
		oyd,		// offset Y
		od1,		// offset 1
		od2,		// offset 2
		od3,		// offset 3
		pd1,		// preset 1
		pd2,		// preset 2
		pd3,		// preset 3
		psx,		// pos sgancio x
		psy,		// pos sgancio y
		psz,		// pos sgancio z
		psa,		// pos sgancio a
		psb,		// pos sgancio b
		psc);		// pos sgancio c
	Write_stringa(usb_buf,i);

	Send_Iparm(Rid_diacu, RxTx_rid);
}


// ----------------------------------------------

segment("pm_sdram") void Get_Val(void) {
int	i=0;
	Get_buf[i] = 0x00;
	while(*Get_pnt != ',' && *Get_pnt != 0x00){
		if(i < SIZE_GET_BUF-1)	// evita overflow di Get_buf
			Get_buf[i++] = *Get_pnt;
		Get_pnt++;
	}
	Get_buf[i] = 0x00;
	if(*Get_pnt != 0x00) Get_pnt++;
}

// ----------------------------------------------

segment("pm_sdram") void CheckSum(char *stringa_cmd)	{
	int	i=0, len;
	cks=0;
	len=strlen(stringa_cmd);
	for (i=0; i<len;i++) cks+=stringa_cmd[i];
}



//-------------------------------------------------------

segment	("pm_sdram") void Send_Iparm(int dato, int nro_stringa)	{

	int	i=sprintf(usb_buf,"\\%s=%i\r\n",cmd_usb_tot[nro_stringa], dato);
	Write_stringa(usb_buf,i);
}


segment	("pm_sdram") void Send_Fparm(float dato, int nro_stringa) {

	int	i=sprintf(usb_buf,"\\%s=%.3f\r\n",cmd_usb_tot[nro_stringa], dato);
	Write_stringa(usb_buf,i);
}


// ----------------------------------------------

segment("pm_sdram") void Get_Iparm(int*	parm, int cmd) {

	if(!cmd_get) *parm = (int)valore_float;
	else Send_Iparm(*parm, cmd);
}


segment("pm_sdram") void Get_Fparm(float* parm,	int cmd) {

	if(!cmd_get) *parm = valore_float;
	else Send_Fparm(*parm, cmd);
}


segment("pm_sdram") void Get_Sparm(char*stringa_cmd,char* parm, int size, int cmd) {
	if(!cmd_get){
		Get_pnt=stringa_cmd+5;
		strncpy(parm,Get_pnt,size);
		parm[size-1] = 0;
	}
	else Send_Sparm(parm, cmd);
}


segment ("pm_sdram") void Send_Sparm(char* dato, int nro_stringa) {
	int i=sprintf(usb_buf,"\\%s=%s\r\n",cmd_usb_tot[nro_stringa], dato);
	Write_stringa(usb_buf,i);
}

// ----------------------------------------------


segment("pm_sdram") void Send_Iplc(int iplc) {
	int plc_addr=PLC_MODBUS_ADDRESS;
	int	i=sprintf(usb_buf,"\\%s=%i,%i\r\n",	cmd_usb_tot[RxTx_ipl], plc_addr, iplc);
	Write_stringa(usb_buf,i);
}


segment("pm_sdram") void Send_Uplc(int uplc) {
	int plc_addr=PLC_MODBUS_ADDRESS;
	int	i=sprintf(usb_buf,"\\%s=%i,%i\r\n",	cmd_usb_tot[RxTx_upl], plc_addr, uplc);
	Write_stringa(usb_buf,i);
}


// --------------------------------------------------------------


segment("pm_sdram") void Send_Vector(void) {

	float	xrel, yrel,xrelm1=0, yrelm1=0;
	int		i, m;

	for (i=0; i<vct_in; i++) {

		xrel = SqV[i].cosx * (float)SqV[i].len * Vx[Ax].Fix;
		yrel = SqV[i].cosy * (float)SqV[i].len * Vx[Ay].Fix;

		m=sprintf(usb_buf, vct_fmt, SqV[i].nro_blocco_iso, SqV[i].Vim, SqV[i].Vfm, SqV[i].Vmt, xrel, yrel, xrel-xrelm1, yrel-yrelm1, SqV[i].cosx, SqV[i].cosy);
		usb_buf[m] = 0x0d;
		usb_buf[m+1] = 0x0a;
		Write_stringa(usb_buf,m+2);
		xrelm1= xrel;
		yrelm1= yrel;
		Delay_Msec(50);
	}
}


// ---------------------------------------------

segment("pm_sdram") void Lettura_IO(void) {

	int m=INS_port & 0xff;

	if(old_INS != m) {
		old_INS = m;
		Send_Iparm(m, RxTx_ins);
	}

	m=INA_port & 0x7f;

	if(old_INA != m) {
		old_INA = m;
		Send_Iparm(m, RxTx_ina);
	}

	m=IAX_port & 0xff;
	if(old_IAX != m) {
		old_IAX = m;
		Send_Iparm(m, RxTx_iax);
	}

	m=SAA_port & 0xff;

	if(old_SAA != m) {
		old_SAA = m;
		Send_Iparm(m, RxTx_saa);
	}

	m=IAV_port & 0xff;

	if(old_IAV != m) {
		old_IAV = m;
		Send_Iparm(m, RxTx_iav);
	}

	m=OUT1_port & 0x07ff;

	if(old_OUT1 != m) {
		old_OUT1 = m;
		Send_Iparm(m, RxTx_ou1);
	}

	m = OUTB_port & 0x07ff;

	if(old_OUTB != m) {
		old_OUTB = m;
		Send_Iparm(m, RxTx_ou2);
	}
}


// --- eof

