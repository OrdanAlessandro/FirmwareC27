// Macro per memoria flash


#define AREA_LOADER		1
#define AREA_FIRMWARE	2

#define AREA_FIRMWARE_OLD	2
#define AREA_PARAMETRI_OLD	3
#define AREA_RESIDENTI_OLD	4

#define AREA_FIRMWARE_EXT	5
#define AREA_PARAMETRI_EXT	6
#define AREA_RESIDENTI_EXT	7

/*Inizio memoria Flash*/
//sezione Loader


//dati blocchi flash
#define ANY_ADDR		0x000
#define KBYTE			0x400
#define DIM_BLK0		0x2000	//8k
#define Addr_BLK0		0x0000	//indirizzo iniziale blocco n°0

#define DIM_BLK1		0x2000	//8k
#define Addr_BLK1		0x2000	//indirizzo iniziale blocco n°1

#define DIM_BLK2		0x2000	//8k
#define Addr_BLK2		0x4000	//indirizzo iniziale blocco n°2

#define DIM_BLK3		0x2000	//8k
#define Addr_BLK3		0x6000	//indirizzo iniziale blocco n°3

#define DIM_BLK4		0x2000	//8k
#define Addr_BLK4		0x8000	//indirizzo iniziale blocco n°4

#define DIM_BLK5		0x2000	//8k
#define Addr_BLK5		0xA000	//indirizzo iniziale blocco n°5

#define DIM_BLK6		0x2000	//8k
#define Addr_BLK6		0xC000	//indirizzo iniziale blocco n°6

#define DIM_BLK7		0x2000	//8k
#define Addr_BLK7		0xE000	//indirizzo iniziale blocco n°7

//A partire dal settore 8 (010000-01FFFF) e fino al settore 70 (3F0000-3FFFFF) i settori sono tutti da 64KB
#define DIM_BLK8_70		0x10000	//64k
#define Addr_BLK8		0x10000	//indirizzo iniziale blocco n°8

//-------------------------------

#define BLK_INIT_LOADER	1
#define NBLK_LOADER		0x8		//n° blocchi per programma loader

//Qui gli indici dei blocchi sono il #settore+1
#define BLK_INIT_PRG_EXT	9
#define NBLK_PRG_EXT		24		//24 blocchi per programma 

#define BLK_DATA_EXT		51		// parametri
#define NBLK_DATA_EXT		2

#define BLK_RESIDENTI_EXT	61		// residenti
#define NBLK_RESIDENTI_EXT	1


//------------------------------- Bottom Boot Sector Address Tables (EN29LV320B)

#define INFLASH		    		0x02000000	// indirizzo iniziale memoria flash, inizio loader
#define END_LOADER	    		0x0200FFFF	// indirizzo finale loader

//Indirizzi area programma: da settore 8 a settore 31 compreso: 
#define INIT_PRG_EXT    		0x02010000
#define END_PRG_EXT        		0x0218FFFF

//Settori da 33 a 49 liberi per lasciare spazio

//Area parametri: da settore 50 a 51
#define START_ADDR_DATA_EXT		0x022B0000
#define END_ADDR_DATA_EXT		0x022CFFFF

//Settori da 52 a 59 liberi per lasciare spazio

//sezione dati residenti (reference e sottoprogrammi): settore 60
#define START_ADDR_RESIDENTI_EXT	0x02350000	// residenti
#define END_ADDR_RESIDENTI_EXT	    0x0235FFFF

//blocchi liberi dal 61 al 70

#define ENDFLASH	    		0x023FFFFF


#define DIMENSIONE_AREA_FIRMWARE_EXT (END_PRG_EXT-INIT_PRG_EXT+1)

//Organizzazione memoria flash non estesa -------------------------------------------------------------


//Qui gli indici dei blocchi sono il #settore+1
#define BLK_INIT_PRG_OLD	9
#define NBLK_PRG_OLD		24		//24 blocchi per programma 

#define BLK_DATA_OLD		21		// parametri
#define NBLK_DATA_OLD		0x2

#define BLK_RESIDENTI_OLD	23		// residenti
#define NBLK_RESIDENTI_OLD	0x1


#define INFLASH_OLD	    		0x02000000	// indirizzo iniziale memoria flash, inizio loader
#define END_LOADER_OLD    		0x0200FFFF	// indirizzo finale loader

#define INIT_PRG_OLD    		0x02010000	// indirizzo iniziale area firmware
#define END_PRG_OLD       		0x020CFFFF	// indirizzo finale area firmware

#define START_ADDR_DATA_OLD		0x020d0000	// dati
#define END_ADDR_DATA_OLD		0x020eFFFF

#define START_ADDR_RESIDENTI_OLD	0x020F0000	// residenti
#define END_ADDR_RESIDENTI_OLD	    0x020FFFFF

#define DIMENSIONE_AREA_FIRMWARE_OLD (END_PRG_OLD-INIT_PRG_OLD+1)

//-----------------------------------------------------------------------------


#define ADDR_CMD		0x84	//codice indirizzo per sprotezione flash
#define ADDR_CMD_P		0x4		//codice indirizzo per protezione flash

#define FLASH_READ_MANUFACTURED  	-2
#define FLASH_READ_DEVICE CODE		-1

#define FLASH_BLOCK_PROTECTED 	0x01
#define FLASH_BLOCK_UNPROTECTED  	0x00
#define FLASH_BLOCK_NOT_ERASED 	0xFF
#define FLASH_BLOCK_ERASE_FAILURE   0xFE
#define FLASH_BLOCK_ERASED		0xFD

#define FLASH_SUCCESS				-1
#define FLASH_POLL_FAIL				-2
#define FLASH_TOO_MANY_BLOCKS		-3
#define FLASH_MPU_TOO_SLOW			-4
#define FLASH_BLOCK_INVALID			-5
#define FLASH_PROGRAM_FAIL			-6
#define FLASH_OFFSET_OUT_OF_RANGE   -7
#define FLASH_WRONG_TYPE			-8
#define FLASH_BLOCK_FAILED_ERASE    -9
#define FLASH_ERASE_FAIL			-14
#define FLASH_TOGGLE_FAIL			-15

#define DEVICE_M29W800DB		0x5B

/***** MACROS Flash ****/
#define FlashWrite(addrw, value) R1 = value;\
	  I1 = INFLASH;\
	  M1 = addrw;\
	  R1 = value;\
	  DM(M1,I1) = R1;

#define FlashWriteV(value) R1 = value;\
	  I1 = INFLASH;\
	  R1 = value;\
	  DM(M1,I1) = R1;

#define FlashRead(addri)\
	  I1 = INFLASH;\
	  M1 = addri;\
	  R1 = DM(M1,I1);

#define FlashReadV(addrV)\
	  M1 = addrV;\
	  R1 = DM(I1,M1);

#define FlashAutoSelect \
	  FlashWrite(0xAAA, 0xAA);\
	  FlashWrite(0x555, 0x55);\
	  FlashWrite(0xAAA, 0x90);

#define FlashReadReset \
	  FlashWrite(0xAAAA, 0xAA);\
	  FlashWrite(0x5555, 0x55);\
	  FlashWrite(0xAAAA, 0xF0);

///////////////////////////////////////////////////////////////////////



