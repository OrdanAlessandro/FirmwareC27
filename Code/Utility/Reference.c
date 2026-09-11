#include "Prototype.h"
#include "Extern.h"
#include "Reference.h"
#include <sysreg.h>
#include <def21065l.h>

/*
	La funzione ritorna il valore logico calcolato dal reference
	scheda: indice della scheda di cui valutare gli ingressi
	bit: configurazione dei bit da valutare (uno o più bit)
	stato:  se 0 ==> operatore NOR
			se 1 ==> operatore OR
			se 2 ==> operatore NAND
			se 3 ==> operatore AND
			se 4 ==> operatore NXOR (numero pari di ingressi a 1)
		    se 5 ==> operatore XOR (numero dispari di ingressi a 1)
*/
segment("pm_sdram") int Read_IO(int nro_io) {
	
	int scheda 	= reference[nro_io].scheda;
    int bit 	= reference[nro_io].bit;
    int stato  	= reference[nro_io].stato;
  
    if(bit == 0 || scheda<=0)
    	//Bit a 0 ==> ingresso non gestito, ritorna il valore indicato in stato	
    	return stato!=0;
    	
    int indice_scheda = scheda-1;
	
    unsigned int in_port = 0;
    
    if(0<=indice_scheda && indice_scheda<NUM_IN_REG)
    	in_port=*(reg_in[indice_scheda]);
    else if(scheda>=200 && scheda<200+NUM_SW_REGISTER)
    	in_port=sw_register[scheda-200];
    else if(scheda>=400 && scheda<400+NUM_CUSTOM_PAR)
    	in_port=(unsigned int)custom_par[scheda-400].value;
    else
    	return 0;
    	
    int ret = 0;
    switch(stato){
	case 0: //NOR
		ret = ((in_port & bit) == 0);
		break;
	case 1: //OR
		ret = ((in_port & bit) != 0);
		break;
	case 2: //NAND
		ret = ((in_port & bit) != bit);
		break;
	case 3: //AND
		ret = ((in_port & bit) == bit);
		break;
	case 4: //NXOR
		{
		int c=0;
		in_port = in_port & bit;
		while(in_port!=0){
			if(in_port & 0x1) c++;
			in_port = in_port>>1;
		}
		ret = (c%2)==0;
		break;}
	case 5: //XOR
		{
		int c=0;
		in_port = in_port & bit;
		while(in_port!=0){
			if(in_port & 0x1) c++;
			in_port = in_port>>1;
		}
		ret = (c%2)==1;
		break;}
    }
    
  	return ret;
}


segment("pm_sdram") bool Check_Reference_Valido(int nro_io) {
	//Un reference è valido se è assegnata una scheda e un bit!
	return reference[nro_io].bit != 0 && reference[nro_io].scheda>0;
}


//Ritorna se un reference di tipo OUT è attualmente attivo, ovvero se
//tutti i bit che definisce sono nello stato previsto!
segment("pm_sdram") int Check_IO(int nro_io) {
	
	int scheda 	= reference[nro_io].scheda;
    int bit 	= reference[nro_io].bit;
    int stato  	= reference[nro_io].stato;
  
    if(!Check_Reference_Valido(nro_io))
    	return 0;
    		
	if(scheda==1) {
		if(!stato)
			//Reference attivo a 0
			return (OUT1_port & bit)==0;
		else if(stato==1)
			//Reference attivo a 1
			return (OUT1_port & bit)==bit;
	}
	else if(scheda==2){
		if(!stato)
			//Reference attivo a 0
			return (OUTB_port & bit)==0;
		else if(stato==1)
			//Reference attivo a 1
			return (OUTB_port & bit)==bit;
	}
	else if(scheda==3){
		if(!stato)
			//Reference attivo a 0
			return (plc_uscite & bit)==0;
		else if(stato==1)
			//Reference attivo a 1
			return (plc_uscite & bit)==bit;
	}
	else if(scheda>=200 && scheda<200+NUM_SW_REGISTER){
		if(!stato)
			//Reference attivo a 0
			return ((sw_register[scheda-200]) & bit)==0;
		else if(stato==1)
			//Reference attivo a 1
			return ((sw_register[scheda-200]) & bit)==bit;
	}
		
 	//Else, stato 2, reference toggle, non ha senso il check...
 	return 0;	 	 		
}

segment("pm_sdram") int Write_IO(int nro_io) {
	
 	int scheda 	= reference[nro_io].scheda;
    int bit 	= reference[nro_io].bit;
    int stato  	= reference[nro_io].stato;

    if(bit==0 || scheda<=0)
    	return 0;
    	
    //Memorizza in ret lo stato finale dell'uscita
    int ret = (stato!=0);
    if(0<scheda && scheda<=NUM_OUT_REG){
		if(!stato) *(reg_out[scheda-1]) &= ~bit;
		else {
			if(stato == 1) *(reg_out[scheda-1]) |= bit;
			else{
				*(reg_out[scheda-1]) ^= bit;
				ret = (*(reg_out[scheda-1]) & bit)!=0;
			}
		}
    }
    else if(scheda>=200 && scheda<200+NUM_SW_REGISTER){
    	if(stato==0)
    		//Set 0
			sw_register[scheda-200] &= ~bit;
		else if(stato == 1)
			//Set 1
			sw_register[scheda-200] |= bit;
		else{
			//Toggle
			sw_register[scheda-200] ^= bit;
			ret = (sw_register[scheda-200] & bit)!=0;
		}
	}
	return ret;
}

segment("pm_sdram") int Write_NOT_IO(int nro_io) {

 	int scheda 	= reference[nro_io].scheda;
    int bit 	= reference[nro_io].bit;
    int stato  	= reference[nro_io].stato;

    //Inverte lo stato mantenendo il toggle
    if(stato == 0) stato = 1;
    else if(stato==1) stato = 0;
    
    if(bit==0 || scheda<=0)
    	return 0;
    	
    //Memorizza in ret lo stato finale dell'uscita
    int ret = (stato!=0);
    if(0<scheda && scheda<=NUM_OUT_REG){
		if(!stato) *(reg_out[scheda-1]) &= ~bit;
		else {
			if(stato == 1) *(reg_out[scheda-1]) |= bit;
			else{
				*(reg_out[scheda-1]) ^= bit;
				ret = (*(reg_out[scheda-1]) & bit)!=0;
			}
		}
    }
	else if(scheda>=200 && scheda<200+NUM_SW_REGISTER){
		if(stato==0)
    		//Set 0
			sw_register[scheda-200] &= ~bit;
		else if(stato == 1)
			//Set 1
			sw_register[scheda-200] |= bit;
		else{
			//Toggle
			sw_register[scheda-200] ^= bit;
			ret = (sw_register[scheda-200] & bit)!=0;
		}
	}
	return ret;
}


segment("pm_sdram") int Toggle_IO2(int on_reference,int off_reference) { 
	if(Check_IO(on_reference)){
		Write_IO(off_reference);
		return 0;
	}
	Write_IO(on_reference);
	return 1;
}

segment("pm_sdram") int Toggle_IO(int on_reference) { 
	if(Check_IO(on_reference)){
		Write_NOT_IO(on_reference);
		return 0;
	}
	Write_IO(on_reference);
	return 1;
}


segment("pm_sdram") void Write_Analog(int nro_io,int value){
	int scheda 	= reference[nro_io].scheda;
    int bit 	= reference[nro_io].bit;
    int stato  	= reference[nro_io].stato;
  
  
    if(bit==0 || scheda==0){
    	//Scheda SCNC
    	int freq = value;
    	freq = freq<<4;
    	freq|=0x4000;
    	set_reg(TX1_B,freq);
    	return ;	
    }
/*
    
    int indice_scheda = scheda-1;
	
	if(indice_scheda<0 || indice_scheda>=num_schede_io)
    	return;
    
    switch(bit){
    	case 0x1:
    	VSchedeIO[indice_scheda].Uscite.Uscita_Analogica1 = value;
    	break;
    	case 0x2:
    	VSchedeIO[indice_scheda].Uscite.Uscita_Analogica2 = value;
    	break;
    } 	*/	
}
