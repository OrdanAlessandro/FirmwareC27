//-------------------------------------------------------------------
// Routines per la programmazione della memoria flash
//-------------------------------------------------------------------


.GLOBAL _ERASE_BLOCK;
.GLOBAL _ERASE_CHIP;
.GLOBAL ERASE_CHECK;
.GLOBAL _Write_flash,_Read_flash;
.GLOBAL _End_program_chip;
.GLOBAL _Autoselect;

//-------------------------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Flash(H2).h"
#include "Define.h"
#include "Extern.asm"

//--------------------------------------------------------------------------

.SEGMENT/DM seg_dmda1;

.VAR usb_save_M1;
.VAR usb_save_I0;
.VAR usb_save_I1;
.VAR usb_tmp_R1;
.VAR usb_tmp_R2;
.VAR usb_save_R3;
.VAR usb_save_R4;
.VAR usb_save_R5;
.VAR usb_save_R6;
.VAR usb_save_R7;
.VAR ncicli;
.VAR n_block;
.VAR Type_prg;
.VAR _Flash_error_unprotect;
.VAR _Flash_error_protect;
.VAR _addr_init_prg;
.VAR _addr_end_prg;
.VAR _addr_prg;
.VAR _end_prg;
.VAR _nro_blk_init;
.VAR _nro_blk_erase;
.VAR blk_erase;
.VAR _error_program;
.GLOBAL ncicli, n_block, Type_prg, _Flash_error_unprotect, _Flash_error_protect;
.GLOBAL _addr_init_prg, _addr_end_prg, _error_program;
.GLOBAL _addr_prg, _end_prg;
.GLOBAL _nro_blk_init, _nro_blk_erase, blk_erase;
.GLOBAL usb_save_I0, usb_save_I1, usb_save_M1;
.GLOBAL usb_tmp_R2, usb_tmp_R1, usb_save_R3, usb_save_R4, usb_save_R5, usb_save_R6, usb_save_R7;

.VAR _Rd_manfact, _Rd_dev_cod, _Block_prt;
.GLOBAL _Rd_manfact, _Rd_dev_cod, _Block_prt;

.VAR    _erase_ok;
.GLOBAL _erase_ok;

.ENDSEG;

//--------------------------------------------------------------------------

.SEGMENT/PM  pm_sdram;

DELAY_K:
	R0 = DM(_time_counter);
loop_delay:
	R1 = DM(_time_counter);
	comp(R1,R0);
	if lt jump loop_delay;			// se no, aspetta
	rts;
	nop;
	nop;
DELAY_K.END:

//--------------------------------
// Autoselect
// R4 valore indirizzo dato da leggere
// R2 valore dato di ritorno
_Autoselect:
	FlashAutoSelect;
	M1 = R4;
	I1 = INFLASH;
	R1 = DM(M1,I1);
	R2 = 0x00;
	comp(R2,R4);
	if ne jump Auto1;
	DM(_Rd_manfact) = R1;
Auto1:
	R2 = 0x02;
	comp(R2,R4);
	if ne jump Auto2;
	DM(_Rd_dev_cod) = R1;
Auto2:
	R2 = 0x04;
	comp(R2,R4);
	if ne jump Auto3;
	DM(_Block_prt) = R1;
Auto3:
	FlashWrite(ANY_ADDR, 0xF0);
	rts;
	nop;
	nop;
	nop;
_Autoselect.END:


//---------------------------------
// erase blocchi
_ERASE_BLOCK:
	nop;
	DM(usb_save_M1) = M1;
	DM(usb_save_I1) = I1;
	DM(usb_tmp_R1) = R1;
	DM(usb_tmp_R2) = R2;
	DM(usb_save_R3) = R3;
	DM(usb_save_R4) = R4;
	DM(usb_save_R5) = R5;
	DM(usb_save_R6) = R6;

	R1 = 0;
	DM(_erase_ok) = R1;
	// carico n° primo blocco
	R5 = DM(_nro_blk_init);
	// impostazione indirizzo blocco da cancellare
	// in base al numero blocco
	R2 = 1;
	R1 = Addr_BLK0;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 2;
	R1 = Addr_BLK1;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 3;
	R1 = Addr_BLK2;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 4;
	R1 = Addr_BLK3;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 5;
	R1 = Addr_BLK4;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 6;
	R1 = Addr_BLK5;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 7;
	R1 = Addr_BLK6;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 8;
	R1 = Addr_BLK7;
	comp(R2,R5);
	if eq R3 = R1;
	R2 = 9;
	R1 = Addr_BLK8;
	comp(R2,R5);
	if eq R3 = R1;
	if gt jump erase_blk0;	// se R5 < 5 allora passo a erase_blk0
	// altrimenti calcolo il nuovo indirizzo come R3 = (R5 - R2 + 1) * DIM_BLK4_18
	R2 = R5 - R2;
	R2 = R2 + 1;
	R4 = DIM_BLK8_70;
	R3 = R2 * R4 (SSI);
erase_blk0:
	// autoselect per id manifactured
	R4 = 0x00;
	call _Autoselect;
	// autoselect per id device
	R4 = 0x02;
	call _Autoselect;
	// autoselect per block protect
	R4 = 0x04;
	R4 = R4 + R3;
	call _Autoselect;
	// carico n° blocchi da cancellare
	R4 = DM(_nro_blk_erase);
	R6 = 1;
erase_blk1:
	//FlashBlockErase
	FlashWrite(0xAAA, 0xAA);
	FlashWrite(0x555, 0x55);
	FlashWrite(0xAAA, 0x80);
	FlashWrite(0xAAA, 0xAA);
	FlashWrite(0x555, 0x55);
	M1 = R3;
	FlashWriteV(0x30);
	CALL ERASE_CHECK;
	//wait
	CALL DELAY_K;
	R5 = DM(_nro_blk_init);
	R5 = R6 + R5;
	//incremento n° blocco da sproteggere se no fine blocchi
	R6 = R6 + 1;
	comp(R6,R4);
	if gt jump end_erase_blk;
	//calcolo indirizzo iniziale nuovo blocco
	//in base al numero blocco
	R1 = 2;
	R2 = Addr_BLK1;
	comp(R1,R5);
	if eq R3 = R2;
	R1 = 3;
	R2 = Addr_BLK2;
	comp(R1,R5);
	if eq R3 = R2;
	R1 = 4;
	R2 = Addr_BLK3;
	comp(R1,R5);
	if eq R3 = R2;
	R1 = 5;
	R2 = Addr_BLK4;
	comp(R1,R5);
		if eq R3 = R2;
	R1 = 6;
	R2 = Addr_BLK5;
	comp(R1,R5);
		if eq R3 = R2;
	R1 = 7;
	R2 = Addr_BLK6;
	comp(R1,R5);
		if eq R3 = R2;
	R1 = 8;
	R2 = Addr_BLK7;
	comp(R1,R5);
		if eq R3 = R2;
	R1 = 9;
	R2 = Addr_BLK8;
	comp(R1,R5);
	if gt jump erase_blk1;
	R1 = 8;
	R1 = R5 - R1;
	R3 = R1 * R2 (SSI);
	jump erase_blk1;
end_erase_blk:
	FlashReadReset;
	R3 = 0;
	R1 = 1;
	R2 = DM(_erase_ok);
	comp(R1,R2);
	if ne R1 = R3;
	DM(_erase_ok) = R1;
	M1 = DM(usb_save_M1);
	I1 = DM(usb_save_I1);
	R1 = DM(usb_tmp_R1);
	R2 = DM(usb_tmp_R2);
	R3 = DM(usb_save_R3);
	R4 = DM(usb_save_R4);
	R5 = DM(usb_save_R5);
	R6 = DM(usb_save_R6);
	nop;
	nop;
	leaf_exit;
	nop;
	nop;
	nop;
_ERASE_BLOCK.END:

//---------------------------------
ERASE_CHECK:
	I1 = INFLASH;			// READ POLLING BITS FROM SECTOR
	M1 = R3;
	R1 = DM(M1,I1);

	BTST R1 BY 7;			/*Test Erase polling bit*/
	IF not sz JUMP ERASE_COMPLETE;
	BTST R1 BY 5;			/*Test Error bit*/
	nop;
	IF sz JUMP ERASE_CHECK;
ERASE_COMPLETE:
	R1 = 1;
	DM(_erase_ok) = R1;
	rts;
	nop;
	nop;
ERASE_CHECK.END:

//------------------------------------
// Lettura flash

_Read_flash:
						
	R1 = DM(_addr_prg);
	I1 = R1;
	R0 = DM(I1,1);
	r2 = 0xff;
	r0 = r0 and r2;
	R1 = R1 +1;
	DM(_addr_prg) = R1;
	
	leaf_exit;
	nop;
	nop;
_Read_flash.END:

//------------------------------------
// Programmazione flash e verifica
_Write_flash:
//	bit clr imask TMZLI;
	DM(usb_save_I0) = I0;
	DM(usb_save_I1) = I1;
	FlashWrite(0xAAA, 0xAA);
	FlashWrite(0x555, 0x55);
	FlashWrite(0xAAA, 0xA0);
	//dato da scrivere byte_prg in R4
	R0 = DM(_addr_prg);
	I0 = R0;
	R4 = FEXT R4 BY 0:8;
	DM(I0,1) = R4;
	//aggiorno addr_prg
	R0 = I0;
	DM(_addr_prg) = R0;
	//delay
	CALL DELAY_K;
	//data polling
write_l1:
	R2 = DM(-1,I0);		 //dato letto da flash
	R2 = FEXT R2 BY 0:8; //filtro primi 8 bit
	comp(R2,R4);
	IF eq JUMP exit_program_chip;
	BTST R2 BY 5;		 /*Test Error bit*/
	nop;
	IF sz JUMP write_l1; //se bit5 = 0 allora jump write_l1
	R2 = DM(-1,I0);		 //dato letto da flash
	R2 = FEXT R2 BY 0:8; //filtro primi 8 bit
	comp(R2,R4);
	IF eq JUMP exit_program_chip;
	R2 = 1;
	DM(_error_program) = R2;
exit_program_chip:
	R1 = INFLASH;
	I0 = DM(usb_save_I0);
	I1 = DM(usb_save_I1);
	nop;
//	bit set imask TMZLI;
	leaf_exit;
	nop;
	nop;
_Write_flash.END:

//-----------------------------------
_End_program_chip:
	DM(usb_save_I0) = I0;
	DM(usb_save_I1) = I1;
	FlashReadReset;
	I0 = DM(usb_save_I0);
	I1 = DM(usb_save_I1);
	nop;
	leaf_exit;
	nop;
	nop;
_End_program_chip.END:


//------------------------------
.ENDSEG;


