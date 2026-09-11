// ----------------------------------------------------------------------------
//
//	Flash_pr.c
//
// ----------------------------------------------------------------------------

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Bolina.h"
#include "Flash(H2).h"
#include "Define.h"
#include "Structure.h"
#include "Extern.h"
#include "Prototype.h"

#define CHECK_TABELLA			0x4641524F	//Ascii per FARO

void Write_32(unsigned int val);
unsigned int Read_32(void);

// ----------------------------------------------------------------------------
//
// void EraseFlash()		Erase flash on board
// routine erase blocchi flash indicati e blocco dati se area programmi
// inizializzazione indirizzi di destinazione flash iniziale e finale
//				
// ----------------------------------------------------------------------------
segment("pm_sdram") int EraseFlashMemory(int flash_area) {
	int i;
	erase_blk = 0;
	
	//Sequenza di caricamento legacy:
	
	//	\flash=1
	//	... caricamento file
	//	\erase_blk=1 ==> cancellazione
	//	\flash=0 ==> programmazione
	
	
	//Sequenza di caricamento nuova
	
	//	\flash=1
	//	... caricamento file
	//	\flash=2 ==> cancellazione e programmazione
	
	switch(flash_area){
		
	case AREA_LOADER:
		//Abilito programmazione loader
		nro_blk_init = BLK_INIT_LOADER;
		nro_blk_erase = NBLK_LOADER;
		break;
		
	case AREA_FIRMWARE:{
		nro_blk_init = BLK_INIT_PRG_OLD;
		nro_blk_erase = NBLK_PRG_OLD;
		
		//Programmazione standard su memoria non estesa		
		
		//Evita cancellazione se memoria insufficiente!
		if(flash_prg==1){
			//Verifica spazio disponibile
			int available_memory = END_PRG_OLD-INIT_PRG_OLD;
			int required_memory = (int)isof_pnt_in - (int)init_addr_iso_flash;
	
			//Verifica dimensione flash
			if(available_memory-20<required_memory){
				
				
				//Dimensione flash STD insufficiente, verifica la flash estesa
				available_memory = END_PRG_EXT-INIT_PRG_EXT;
				
				if(available_memory-20<required_memory){
					End_program_chip();
					flash_write = 0;
					Fault = msg_errore_dimensione_flash;
					msg_send = 1;
					Msg_to_User(Fault,1,0);
					Write_Video();
					return Fault;
				}
				
				//Compatibile con versione estesa, imposta modalità nuova di programmazione
				//quindi fa gestire la cancellazione alla programmazione
				flash_prg = 0;
				flash_write = 2;	//Verifica dimensione, quindi cancella e riprogramma flash
				last_addr_iso_flash = isof_pnt_in;	//salva	indirizzo attuale fifo iso
				return 0;

			}
		}
		
		break;}
		
	case AREA_PARAMETRI_OLD:
		nro_blk_init = BLK_DATA_OLD;
		nro_blk_erase = NBLK_DATA_OLD;
		break;
		
	case AREA_RESIDENTI_OLD:
		nro_blk_init = BLK_RESIDENTI_OLD;
		nro_blk_erase = NBLK_RESIDENTI_OLD;
		break;
		
	case AREA_FIRMWARE_EXT:
		nro_blk_init = BLK_INIT_PRG_EXT;
		nro_blk_erase = NBLK_PRG_EXT;
		break;
		
	default:
		{
		int i=sprintf(usb_buf,"Wrong area!\r\n", flash_area);
		Write_stringa(usb_buf,i);
		flash_write = 0;
		return 1;
		}
	}
	
	i=sprintf(usb_buf,"Erasing block group %i...\r\n", flash_area);
	Write_stringa(usb_buf,i);
	
	ERASE_BLOCK();

	if (!erase_ok){
		Msg_to_User(msg_erase_flash_err,1,0);// erase flash error
		flash_write = 0;
		return 1;
	}
	
	erase_ok = 0;
	i=sprintf(usb_buf,"Erase OK\r\n");
	Write_stringa(usb_buf,i);
	return 0;
}


// ----------------------------------------------------------------------------
// funzione:   	int ProgrammazioneFlash(int flash_area)
//
//				Programmazione flash on board
// ----------------------------------------------------------------------------
segment("pm_sdram") int ProgrammazioneFlash(int flash_area) {

	char byte_prg;

	
	switch(flash_area){
	case AREA_LOADER:
		addr_prg = INFLASH;
		end_prg = END_LOADER;
		break;
	case AREA_FIRMWARE:
		addr_prg = INIT_PRG_OLD;
		end_prg = END_PRG_OLD;
		break;
	case AREA_FIRMWARE_EXT:
		addr_prg = INIT_PRG_EXT;
		end_prg = END_PRG_EXT;
		break;
		
	default:
		{
		int i=sprintf(usb_buf,"Wrong area!\r\n", flash_area);
		Write_stringa(usb_buf,i);
		flash_write = 0;
		return 1;
		}	
	}

	int i=sprintf(usb_buf,"Start programming flash group %i...\r\n", flash_area);
	Write_stringa(usb_buf,i);
	
	// programmazione buffer iso in flash
	error_program = 0;
	addr_init_prg = init_addr_iso_flash;
	
	
	//Verifica spazio disponibile
	int available_memory = end_prg-addr_prg;
	int required_memory = (int)last_addr_iso_flash - (int)init_addr_iso_flash;
	
	//Tengo un po' di margine
	if(available_memory-20<required_memory){
		End_program_chip();
		flash_write = 0;
		Fault = msg_errore_dimensione_flash;
		msg_send = 1;
		Msg_to_User(Fault,1,0);
		Write_Video();
		return Fault;
	}
	
	int start_addr = addr_prg;
	int size = required_memory+1;
	int cur_perc = 0;
	
	// ciclo di scrittura e verifica
	while (addr_init_prg <= last_addr_iso_flash) {
		
		int perc = (addr_init_prg-init_addr_iso_flash)*100/size;
		if(perc-cur_perc>=5){
			cur_perc = perc;
			i=sprintf(usb_buf,"Programming %d%%\r\n", cur_perc);
			Write_stringa(usb_buf,i);
		}

		// estraggo dato da iso fifo
		byte_prg = *addr_init_prg;
		addr_init_prg++;
	
		
		Write_flash(byte_prg);
		
		if (error_program == 1) {
			Fault = msg_write_flash_err;
			End_program_chip();
			flash_write = 0;
			Msg_to_User(msg_write_flash_err,1,0);	// errore di scrittura
			Write_Video();
			return Fault;
		}
	}
	
	//Scrive 10 valori a 0 dopo la fine della memoria programmata
	for(i=0;i<10;i++){
		if(addr_prg < end_prg-10){
			byte_prg = 0x00;
			Write_flash(byte_prg);
		}
	}
	
	//Valori speciali a fine memoria, vengono usati dal loader per discriminare
	//la presenza di un firmware da caricare oppure no
	addr_prg = end_prg-10;
	while (addr_prg <= end_prg) {
		//valuto il resto della divisione intera tra (addr_prg-end_prg+10) e 2
		//se resto=1 allora addr_prg dispari e byte_prg = 0xAA
		//se resto=0 allora addr_prg pari e byte_prg = 0x55
		if ((addr_prg-end_prg+10)%2)
			byte_prg = 0xAA;
		else
			byte_prg = 0x55;
			
		Write_flash(byte_prg);
	}
	

	End_program_chip();
	
	i=sprintf(usb_buf,"Flash programming completed\r\nBytes written = %i\r\n", flash_fifo_char_cnt);
	Write_stringa(usb_buf,i);
	
	flash_write = 0;
	Msg_to_User(msg_fine_agg_fw,1,0);
	Write_Video();
	
	return 0;
}


// ----------------------------------------------------
// funzione:   	void SalvaParametri(int flash_area,bool saveall)
// ----------------------------------------------------
segment("pm_sdram") int SalvaParametri(int flash_area,bool saveall) {
	
	if(blocca_flash)
		return Fault=msg_errore_flash_bloccata;

	int  i, l, t;
	char parm_tmp, byte_prg;
	char *addr;

	if (saveall) memmove((char*)&xpi_R, (char*)&xpi, Npar);
	
	cksumm_R = 0;
	addr = (char*)&xpi_R;
	for (i = 0; i< (Npar-1); i++) {
		cksumm_R += *addr;
		addr++;
	}
	
	switch(flash_area){
	case AREA_PARAMETRI_OLD:
		addr_prg = START_ADDR_DATA_OLD;
		end_prg = END_ADDR_DATA_OLD;
		nro_blk_init = BLK_DATA_OLD;
		nro_blk_erase = NBLK_DATA_OLD;
		break;
	case AREA_PARAMETRI_EXT:
		addr_prg = START_ADDR_DATA_EXT;
		end_prg = END_ADDR_DATA_EXT;
		nro_blk_init = BLK_DATA_EXT;
		nro_blk_erase = NBLK_DATA_EXT;
		break;
	default:
		return 1;
	}
	
	int save_end_prg = end_prg;
	int address_tabella = end_prg - SIZE_TABELLA_OFFSET_PARAMETRI*4;
	int nuovo_offset = offset_parametri+4*(Npar+1);
	
	
	if(offset_parametri<0 || (addr_prg+nuovo_offset+(4*(Npar+1)))>=address_tabella){
		//Tabella non inizializzata oppure tabella completata: cancella la tabella e cancella la flash
	CLEAR_TABELLA:
		offset_parametri = 0;
		for(i=1;i<SIZE_TABELLA_OFFSET_PARAMETRI;i++)
			tabella_offset_parametri[i] = 0xFFFFFFFF;
			
		tabella_offset_parametri[0] = CHECK_TABELLA;
		tabella_offset_parametri[1] = 0;
		
		
		error_program = 0;
		ERASE_BLOCK();
	
		if (!erase_ok) {
			Msg_to_User(msg_erase_flash_err,1,0);	// erase flash error
			return Fault = msg_erase_flash_err;
		}
		
	}
	else{
		//Tabella valida, scrive all'offset successivo
		offset_parametri=nuovo_offset;
		i=0;
		for(i=1;i<SIZE_TABELLA_OFFSET_PARAMETRI;i++){
			if(tabella_offset_parametri[i]==0xFFFFFFFF)
				break;
		}
		if(i>=SIZE_TABELLA_OFFSET_PARAMETRI)
			//Non dovrebbe capitare perchè nella tabella ci sono righe a sufficienza
			goto CLEAR_TABELLA;
			
		tabella_offset_parametri[i]=offset_parametri;
	}
	
	//Scrive la tabella
	
	addr_prg = address_tabella;
	end_prg = save_end_prg;
	
	for (t = 0; t < SIZE_TABELLA_OFFSET_PARAMETRI; t++) {
		Write_32(tabella_offset_parametri[t]);
		if (error_program) {
			End_program_chip();
			Msg_to_User(msg_write_flash_err,1,0);		// write flash error
			return Fault = msg_write_flash_err;
		}
	}
	
	switch(flash_area){
	case AREA_PARAMETRI_OLD:
		addr_prg = START_ADDR_DATA_OLD;
		end_prg = END_ADDR_DATA_OLD;
		nro_blk_init = BLK_DATA_OLD;
		nro_blk_erase = NBLK_DATA_OLD;
		break;
	case AREA_PARAMETRI_EXT:
		addr_prg = START_ADDR_DATA_EXT;
		end_prg = END_ADDR_DATA_EXT;
		nro_blk_init = BLK_DATA_EXT;
		nro_blk_erase = NBLK_DATA_EXT;
		break;
	default:
		return 1;
	}
	
	// Ciclo di scrittura e verifica dei parametri dall'offset corrente
	addr_prg += offset_parametri;
	
	addr = (char*)&xpi_R;
	for (t = 0; t < Npar; t++) {
		parm_tmp = *addr;
		addr++;

		for (l = 0; l < 4; l++) {
			byte_prg = parm_tmp & 0xFF;     // filtro primi 8 bit
			Write_flash(byte_prg);
			parm_tmp >>= 8;					// shift di t bit

			if (error_program) {
				End_program_chip();
				Msg_to_User(msg_write_flash_err,1,0);		// write flash error
				return Fault = msg_write_flash_err;;
			}
		}
	}
	req_agg_flash=0;

	return VerificaParametri(flash_area,offset_parametri);
}


// ----------------------------------------------------
// funzione:   	void SalvaParametri()
// se saveall = 1 prima copia i parametri correnti in R
// ----------------------------------------------------
segment("pm_sdram") int CancellaParametri() {
	
	addr_prg = START_ADDR_DATA_EXT;
	end_prg = END_ADDR_DATA_EXT;
	nro_blk_init = BLK_DATA_EXT;
	nro_blk_erase = NBLK_DATA_EXT;
	
	int address_tabella = end_prg - SIZE_TABELLA_OFFSET_PARAMETRI*4;
	int nuovo_offset = offset_parametri+4*(Npar+1);
	int i;
	
	offset_parametri = 0;
	for(i=1;i<SIZE_TABELLA_OFFSET_PARAMETRI;i++)
		tabella_offset_parametri[i] = 0xFFFFFFFF;
		
	tabella_offset_parametri[0] = CHECK_TABELLA;
	tabella_offset_parametri[1] = 0;
	
	
	error_program = 0;
	ERASE_BLOCK();

	if (!erase_ok) {
		Msg_to_User(msg_erase_flash_err,1,0);	// erase flash error
		return Fault = msg_erase_flash_err;
	}
	
	return Fault;
}

segment("pm_sdram") int CalcoloChecksumParametri(int num_par){
	char    *addr = (char*)&xpi;
	int summ = 0, i=0;
	//Non considero l'ultimo parametro (il checksum) nel calcolo del checksum
	for (i = 0; i< num_par-1; i++) {
		summ += *addr;
		addr++;
	}
	return summ;
}

segment("pm_sdram") int LeggiParametri(void) {
	
	char	byte1, byte2, byte3, byte4, parm, *caddr;	
	float	*addr, ftmp;	
	int  	i, summ;
	int size_tabella_offset_parametri = 0;
	int	*ptr_tabella_offset_parametri;
	
	
	//Legge tabella offset
	addr_prg = END_ADDR_DATA_EXT - SIZE_TABELLA_OFFSET_PARAMETRI*4;

	for (i = 0; i < SIZE_TABELLA_OFFSET_PARAMETRI; i++)
		tabella_offset_parametri[i] = Read_32();
	
	//offset==-1 ==> area parametri non ancora tabellata
	offset_parametri=-1;
	
	//Cerca offset
	if(tabella_offset_parametri[0] == CHECK_TABELLA){
		//Tabella valida, cerca l'offset
		for(i=1;i<SIZE_TABELLA_OFFSET_PARAMETRI;i++){
			if(tabella_offset_parametri[i]==0xFFFFFFFF)
			break;
		}
		i--;
	
		if(i>=0 && tabella_offset_parametri[i] != 0xFFFFFFFF)
			offset_parametri = tabella_offset_parametri[i];
	}
	
	addr_prg = START_ADDR_DATA_EXT;
	end_prg = END_ADDR_DATA_EXT;

	addr = (float*)&xpi;
	
	//Se l'offset è valido ==> legge dalla posizione di offset corrente
	if(offset_parametri>0)
		addr_prg+=offset_parametri;
		
	for (i = 0; i < Npar; i++) {
		parm = Read_32();
		ftmp = *(float*)&parm;
		*addr = ftmp;
		addr++;
	}

	summ = CalcoloChecksumParametri(Npar);
	
	memmove((char*)&xpi_R, (char*)&xpi, Npar);

	if (summ != cksumm && offset_parametri>=0){
		
		//Checksum errato, memoria nel formato C17/C27, verifica se può gestire in maniera automatica eventuali parametri nuovi
		if(fvrs>=20241211){
			int test_summ = -1;
			int test_cksumm = 0;
			int offs = 0;
		
			//Specificare il numero di parametri aggiunti nella specifica release
			if(fvrs<20241215) 
				offs+=1;
			if(fvrs<20251003) 
				offs+=1;//probe_massima_ricerca
			if(fvrs<20260302) 
				offs+=sizeof(safety_position); //20260302 aggiunto safety_position
			if(fvrs<20260807)
				offs+=NUM_COLLISION_BOX*sizeof(COLLISION_BOX);
			
			//Se ho trovato un offset valido per il ricalcolo del checksum, lo effettuo
			if(offs>0){
				test_summ = CalcoloChecksumParametri(Npar-offs);
				int *ptr = &cksumm;
				ptr-=offs;
				test_cksumm = *ptr;
		
				if(test_summ == test_cksumm){
					//Il checksum aggiustato è corretto
					cksumm = summ = test_cksumm;
					//Prenota il salvataggio flash
					req_agg_flash=1;
				}
			}
		}
	}
	
	
	if (summ != cksumm){
		
		//Checksum errato, la tabella almeno era giusta?
		if(offset_parametri>=0) {
			return 2;
		}
			
		return 1;
	}
	
	return 0;
}


// ----------------------------------------------------------------------------
//				Verifica parametri da flash blocco BLK_DATA
// ----------------------------------------------------------------------------

segment("pm_sdram") int VerificaParametri(int flash_area,int offset) {
	
	char	byte1, byte2, byte3, byte4, parm;	
	unsigned int	*addr, ftmp;	
	int  	i;

	switch(flash_area){
	case AREA_PARAMETRI_OLD:
		addr_prg = START_ADDR_DATA_OLD;
		end_prg = END_ADDR_DATA_OLD;
		break;
	case AREA_PARAMETRI_EXT:
		addr_prg = START_ADDR_DATA_EXT;
		end_prg = END_ADDR_DATA_EXT;
		break;
	default:
		return 1;
	}
	
	addr_prg +=offset;
	
	addr = (unsigned int*)&xpi_R;
		
	for (i = 0; i < Npar; i++) {

		parm = Read_32();

		ftmp = *(unsigned int*)&parm;
		if (*addr != ftmp) {
			Msg_to_User(msg_err_lettura_parm,0,0);
			return Fault = msg_err_lettura_parm;;			
		}
		addr++;
	}

	return Fault;
}


// ---------------------------------------------


segment("pm_sdram") void Aggiornamento_FW(void) {
	int i;

	if(erase_blk==0 && flash_write==0)
		return;
	
	
	if(erase_blk){
		int blocco,dimensione;
		
		if(addr_flash!=AREA_LOADER && addr_flash!=AREA_FIRMWARE){
			Fault = msg_errore_area_flash;
			ClearFifoIso(true);
			return;	
		}

		blocca_flash = false;
		EraseFlashMemory(addr_flash);
	}
	
	if(flash_write == 1){
		
		if(addr_flash!=AREA_LOADER && addr_flash!=AREA_FIRMWARE){
			Fault = msg_errore_area_flash;
			ClearFifoIso(true);
			return;	
		}
		
		blocca_flash = false;
		ProgrammazioneFlash(addr_flash);
		ClearFifoIso(true);
	}
	else if(flash_write == 2){
		flash_write = 0;
		
		//Gestione integrata di cancellazione e programmazione flash. Questo consente di cancellare la sola parte necessaria alla scrittura
		//per velocizzare accesso a memorie di grandi dimensioni!
		if(addr_flash!=AREA_LOADER && addr_flash!=AREA_FIRMWARE){
			Fault = msg_errore_area_flash;
			ClearFifoIso(true);
			return;	
		}
		
		blocca_flash = false;
		
		//Verifica dimensione 
		int dimensione_erase = last_addr_iso_flash-init_addr_iso_flash;
		
		
		if(addr_flash==AREA_FIRMWARE){
			
			//ricalcola la dimensione allineandosi ad un settore, tanto meno di un settore non può cancellare
			dimensione_erase = DIM_BLK8_70 * ceil((float)dimensione_erase/DIM_BLK8_70);
	
			//Se il nuovo firmware non ci sta nella flash estesa ==> non può programmare
			if(dimensione_erase>DIMENSIONE_AREA_FIRMWARE_EXT){
				Fault = msg_errore_dimensione_flash;
				ClearFifoIso(true);
				return;
			}
		
		
			if(dimensione_erase<=DIMENSIONE_AREA_FIRMWARE_OLD){

				//Programmazione di un firmware non esteso su flash estesa, riconfigura la flash nella forma non estesa
				i=snprintf(usb_buf,SIZEOF_USB_BUF,"Remapping flash memory: EXT to STD...\r\n");
				Write_stringa(usb_buf,i);
				
				//Procede alla cancellazione dell'area FW
				//Procede alla cancellazione dell'area FW standard
				if(!EraseFlashMemory(AREA_FIRMWARE)){
					//Cancellazione Ok, effettua programmazione
					if(!ProgrammazioneFlash(AREA_FIRMWARE)){
						//Trasferisce parametri e residenti alla nuova locazione
						offset_parametri = -1;
						SalvaParametri(AREA_PARAMETRI_OLD,true);
						SalvaResidenti(AREA_RESIDENTI_OLD);
						//Protegge la flash da scritture fino al riavvio
						blocca_flash = true;
					}
				}
			}
			else{
				//Programmazione di firmware esteso su memoria estesa	
			
				//Programmazione di un firmware esteso con ridistribuzione dei blocchi di memoria
				i=snprintf(usb_buf,SIZEOF_USB_BUF,"Programming EXT flash memory:\r\n");
				Write_stringa(usb_buf,i);

				//Procede alla cancellazione dell'area FW
				if(!EraseFlashMemory(AREA_FIRMWARE_EXT))
					//Cancellazione Ok, effettua programmazione
					ProgrammazioneFlash(AREA_FIRMWARE_EXT);
			}
		}
		else{ //AREA_LOADER
		
			//La dimensione di cancellazione per il loder è automatica
			if(!EraseFlashMemory(AREA_LOADER))
				ProgrammazioneFlash(AREA_LOADER);
		}
		

		ClearFifoIso(true);
	}
}


// --------------------------------------------
// SalvaResidenti(int flash_area)
//
// return 	0 ok
//			1 errore erase block
//			2 errore Write_flash


segment("pm_sdram") void Write_32(unsigned int val){
	Write_flash((val & 0xFF));
	val = val>>8;
	Write_flash((val & 0xFF));
	val = val>>8;
	Write_flash((val & 0xFF));
	val = val>>8;
	Write_flash((val & 0xFF));
}

segment("pm_sdram") void Write_16(unsigned int val){
	Write_flash((val & 0xFF));
	val = val>>8;
	Write_flash((val & 0xFF));
}

segment("pm_sdram") void Write_8(unsigned char val){
	Write_flash((val & 0xFF));
}


segment("pm_sdram") unsigned int Read_32(void){
	unsigned int val = Read_flash() & 0xFF;
	val += (Read_flash() & 0xFF)<<8;
	val += (Read_flash() & 0xFF)<<16;
	val += (Read_flash() & 0xFF)<<24;
	return val;
}

segment("pm_sdram") unsigned short Read_16(void){
	unsigned int val = Read_flash() & 0xFF;
	val += (Read_flash() & 0xFF)<<8;
	return val;
}

segment("pm_sdram") unsigned char Read_8(void){
	unsigned char val = Read_flash() & 0xFF;
	return val;
}


segment("pm_sdram") int SalvaResidenti(int flash_area) {
	
	if(blocca_flash)
		return Fault=msg_errore_flash_bloccata;

	int  err, i;
	int  j, t;
	char parm_tmp, byte_prg;
	
	switch(flash_area){
	case AREA_RESIDENTI_OLD:
		addr_prg = START_ADDR_RESIDENTI_OLD;
		end_prg = END_ADDR_RESIDENTI_OLD;
		nro_blk_init = BLK_RESIDENTI_OLD;
		nro_blk_erase = NBLK_RESIDENTI_OLD;
		break;
	case AREA_RESIDENTI_EXT:
		addr_prg = START_ADDR_RESIDENTI_EXT;
		end_prg = END_ADDR_RESIDENTI_EXT;
		nro_blk_init = BLK_RESIDENTI_EXT;
		nro_blk_erase = NBLK_RESIDENTI_EXT;
		break;
	default:
		return 1;
	}
	
	error_program = 0;
	ERASE_BLOCK();
	
	if (!erase_ok) {
		Msg_to_User(msg_erase_flash_err,1,0);	// erase flash error
		return 1;
	}

	for(t=0;t<MAX_SOTTOPROGRAMMI;t++){
		Write_8(sottoprogrammi[t].numero_sottoprogramma);
		Write_16(sottoprogrammi[t].numero_byte);
		Write_32(sottoprogrammi[t].checksum);
		
		for(j=0;j<SIZE_COMANDI_SOTTOPROGRAMMA;j++)
			Write_8(sottoprogrammi[t].buffer[j]);
	}
	
	
	for(t=0;t<MAX_REFERENCE;t++){
		Write_16(reference[t].codice);
		Write_8(reference[t].scheda);
		Write_16(reference[t].bit);
		Write_8(reference[t].stato);
	}
	
	
	
	
	return 0;
}


// ---------------------------------------------
// Leggi_Residenti()

segment("pm_sdram") void Leggi_Residenti(void) {

	char	*addr;	
	int  	t,j;

	addr_prg = START_ADDR_RESIDENTI_EXT;
	end_prg = END_ADDR_RESIDENTI_EXT;

	
	for(t=0;t<MAX_SOTTOPROGRAMMI;t++){
		sottoprogrammi[t].numero_sottoprogramma=Read_8();
		sottoprogrammi[t].numero_byte=Read_16();
		sottoprogrammi[t].checksum=Read_32();
		
		for(j=0;j<SIZE_COMANDI_SOTTOPROGRAMMA;j++)
			sottoprogrammi[t].buffer[j] = Read_8();
	}
	
	for(t=0;t<MAX_REFERENCE;t++){
		reference[t].codice = Read_16();
		reference[t].scheda = Read_8();
		reference[t].bit = Read_16();
		reference[t].stato = Read_8();
	}
	
}

// eof



