/* -----------------------------------------------------------------------------
def21065L.h - SYSTEM AND IOP REGISTER BIT AND ADDRESS DEFINITIONS FOR ADSP-21065L

Last Modification on: $Date: 2000/11/07 14:40:03 $

This include file contains a list of macro defines to enable the programmer to
use symbolic names for all of the system register bits for the ADSP-21065L.
It also contains macros for the IOP register addresses and some bit fields.
------------------------------------------------------------------------------*/

#ifndef SUPPORT_DEPRECATED_USAGE
#  define SUPPORT_DEPRECATED_USAGE 0
#endif

/* MODE1 register */
#define BR8     0x00000001 /* Bit  0: Bit-reverse for I8                      */
#define BR0     0x00000002 /* Bit  1: Bit-reverse for I0 (uses DMS0- only )   */
#define SRCU    0x00000004 /* Bit  2: Alt. register select for comp. units    */
#define SRD1H   0x00000008 /* Bit  3: DAG1 alt. register select (7-4)         */
#define SRD1L   0x00000010 /* Bit  4: DAG1 alt. register select (3-0)         */
#define SRD2H   0x00000020 /* Bit  5: DAG2 alt. register select (15-12)       */
#define SRD2L   0x00000040 /* Bit  6: DAG2 alt. register select (11-8)        */
#define SRRFH   0x00000080 /* Bit  7: Register file alt. select for R(15-8)   */
#define SRRFL   0x00000400 /* Bit 10: Register file alt. select for R(7-0)    */
#define NESTM   0x00000800 /* Bit 11: Interrupt nesting enable                */
#define IRPTEN  0x00001000 /* Bit 12: Global interrupt enable                 */
#define ALUSAT  0x00002000 /* Bit 13: Enable ALU fixed-pt. saturation         */
#define SSE     0x00004000 /* Bit 14: Enable short word sign extension        */
#define TRUNCATE 0x00008000 /* Bit 15: 1=fltg-pt. truncation 0=Rnd to nearest */
#define RND32   0x00010000 /* Bit 16: 1=32-bit fltg-pt.rounding 0=40-bit rnd  */
#define CSEL	0x00060000 /* Bit 17-18: CSelect: Bus Mastership	      */

/* MODE2 register */
#define IRQ0E   	0x00000001 /* Bit  0: IRQ0- 1=edge sens. 0=level sens.        */
#define IRQ1E   	0x00000002 /* Bit  1: IRQ1- 1=edge sens. 0=level sens.        */
#define IRQ2E   	0x00000004 /* Bit  2: IRQ2- 1=edge sens. 0=level sens.        */
#define PERIOD_CNT0	0x00000008 /* Bit  3: Enable Period Count                     */
#define CADIS   	0x00000010 /* Bit  4: Cache disable                           */
#define TIMEN0   	0x00000020 /* Bit  5: Timer0 enable                           */
#define BUSLK   	0x00000040 /* Bit  6: External bus lock                       */
#define PWMOUT0		0x00000080 /* Bit  7: PWMOUT/WIDTH_CNT control-Timer0         */
#define INT_HI0		0x00000100 /* Bit  8: Interrupt Vector location               */
#define PULSE_HI0	0x00000200 /* Bit  9: Pulse transition edge select            */
#define PERIOD_CNT1 0x00000400 /* Bit 10: Enable Period Count                     */
#define TIMEN1   	0x00000800 /* Bit 11: Timer0 enable                           */
#define PWMOUT1   	0x00001000 /* Bit 12: PWMOUT/WIDTH_CNT control-Timer1         */
#define INT_HI1   	0x00002000 /* Bit 13: Interrupt Vector location               */
#define PULSE_HI1	0x00004000 /* Bit 14: Pulse transition edge select            */
#define FLG0O   	0x00008000 /* Bit 15: FLAG0 1=output 0=input                  */
#define FLG1O   	0x00010000 /* Bit 16: FLAG1 1=output 0=input                  */
#define FLG2O   	0x00020000 /* Bit 17: FLAG2 1=output 0=input                  */
#define FLG3O   	0x00040000 /* Bit 18: FLAG3 1=output 0=input                  */
#define CAFRZ   	0x00080000 /* Bit 19: Cache freeze                            */

/* ASTAT register */
#ifdef SUPPORT_DEPRECATED_USAGE
/* Several of these (AV, AC, MV, SV, SZ) are assembler-reserved keywords,
   so this style is now deprecated.  If these are defined, the assembler-
   reserved keywords are still available in lowercase, e.g.,
         IF sz JUMP LABEL1.
*/
#  define AZ    0x00000001 /* Bit  0: ALU result zero or fltg-pt. underflow   */
#  define AV    0x00000002 /* Bit  1: ALU overflow                            */
#  define AN    0x00000004 /* Bit  2: ALU result negative                     */
#  define AC    0x00000008 /* Bit  3: ALU fixed-pt. carry                     */
#  define AS    0x00000010 /* Bit  4: ALU X input sign (ABS and MANT ops)     */
#  define AI    0x00000020 /* Bit  5: ALU fltg-pt. invalid operation          */
#  define MN    0x00000040 /* Bit  6: Multiplier result negative              */
#  define MV    0x00000080 /* Bit  7: Multiplier overflow                     */
#  define MU    0x00000100 /* Bit  8: Multiplier fltg-pt. underflow           */
#  define MI    0x00000200 /* Bit  9: Multiplier fltg-pt. invalid operation   */
#  define AF    0x00000400 /* Bit 10: ALU fltg-pt. operation                  */
#  define SV    0x00000800 /* Bit 11: Shifter overflow                        */
#  define SZ    0x00001000 /* Bit 12: Shifter result zero                     */
#  define SS    0x00002000 /* Bit 13: Shifter input sign                      */
#  define BTF   0x00040000 /* Bit 18: Bit test flag for system registers      */
#  define FLG0  0x00080000 /* Bit 19: FLAG0 value                             */
#  define FLG1  0x00100000 /* Bit 20: FLAG1 value                             */
#  define FLG2  0x00200000 /* Bit 21: FLAG2 value                             */
#  define FLG3  0x00400000 /* Bit 22: FLAG3 value                             */
#  define CACC0 0x01000000 /* Bit 24: Compare Accumulation Bit 0              */
#  define CACC1 0x02000000 /* Bit 25: Compare Accumulation Bit 1              */
#  define CACC2 0x04000000 /* Bit 26: Compare Accumulation Bit 2              */
#  define CACC3 0x08000000 /* Bit 27: Compare Accumulation Bit 3              */
#  define CACC4 0x10000000 /* Bit 28: Compare Accumulation Bit 4              */
#  define CACC5 0x20000000 /* Bit 29: Compare Accumulation Bit 5              */
#  define CACC6 0x40000000 /* Bit 30: Compare Accumulation Bit 6              */
#  define CACC7 0x80000000 /* Bit 31: Compare Accumulation Bit 7              */

#endif /* SUPPORT_DEPRECATED_USAGE */

#define ASTAT_AZ      0x00000001 /* Bit  0: ALU result zero or fltg-pt. u'flow*/
#define ASTAT_AV      0x00000002 /* Bit  1: ALU overflow                      */
#define ASTAT_AN      0x00000004 /* Bit  2: ALU result negative               */
#define ASTAT_AC      0x00000008 /* Bit  3: ALU fixed-pt. carry               */
#define ASTAT_AS      0x00000010 /* Bit  4: ALU X input sign(ABS and MANT ops)*/
#define ASTAT_AI      0x00000020 /* Bit  5: ALU fltg-pt. invalid operation    */
#define ASTAT_MN      0x00000040 /* Bit  6: Multiplier result negative        */
#define ASTAT_MV      0x00000080 /* Bit  7: Multiplier overflow               */
#define ASTAT_MU      0x00000100 /* Bit  8: Multiplier fltg-pt. underflow     */
#define ASTAT_MI      0x00000200 /* Bit  9: Multiplier fltg-pt. invalid op.   */
#define ASTAT_AF      0x00000400 /* Bit 10: ALU fltg-pt. operation            */
#define ASTAT_SV      0x00000800 /* Bit 11: Shifter overflow                  */
#define ASTAT_SZ      0x00001000 /* Bit 12: Shifter result zero               */
#define ASTAT_SS      0x00002000 /* Bit 13: Shifter input sign                */
#define ASTAT_BTF     0x00040000 /* Bit 18: Bit test flag for system registers*/
#define ASTAT_FLG0    0x00080000 /* Bit 19: FLAG0 value                       */
#define ASTAT_FLG1    0x00100000 /* Bit 20: FLAG1 value                       */
#define ASTAT_FLG2    0x00200000 /* Bit 21: FLAG2 value                       */
#define ASTAT_FLG3    0x00400000 /* Bit 22: FLAG3 value                       */
#define ASTAT_CACC0   0x01000000 /* Bit 24: Compare Accumulation Bit 0        */
#define ASTAT_CACC1   0x02000000 /* Bit 25: Compare Accumulation Bit 1        */
#define ASTAT_CACC2   0x04000000 /* Bit 26: Compare Accumulation Bit 2        */
#define ASTAT_CACC3   0x08000000 /* Bit 27: Compare Accumulation Bit 3        */
#define ASTAT_CACC4   0x10000000 /* Bit 28: Compare Accumulation Bit 4        */
#define ASTAT_CACC5   0x20000000 /* Bit 29: Compare Accumulation Bit 5        */
#define ASTAT_CACC6   0x40000000 /* Bit 30: Compare Accumulation Bit 6        */
#define ASTAT_CACC7   0x80000000 /* Bit 31: Compare Accumulation Bit 7        */

/* STKY register */
#define AUS     0x00000001 /* Bit  0: ALU fltg-pt. underflow                  */
#define AVS     0x00000002 /* Bit  1: ALU fltg-pt. overflow                   */
#define AOS     0x00000004 /* Bit  2: ALU fixed-pt. overflow                  */
#define AIS     0x00000020 /* Bit  5: ALU fltg-pt. invalid operation          */
#define MOS     0x00000040 /* Bit  6: Multiplier fixed-pt. overflow           */
#define MVS     0x00000080 /* Bit  7: Multiplier fltg-pt. overflow            */
#define MUS     0x00000100 /* Bit  8: Multiplier fltg-pt. underflow           */
#define MIS     0x00000200 /* Bit  9: Multiplier fltg-pt. invalid operation   */
#define CB7S    0x00020000 /* Bit 17: DAG1 circular buffer 7 overflow         */
#define CB15S   0x00040000 /* Bit 18: DAG2 circular buffer 15 overflow        */
#define PCFL    0x00200000 /* Bit 21: PC stack full                           */
#define PCEM    0x00400000 /* Bit 22: PC stack empty                          */
#define SSOV    0x00800000 /* Bit 23: Status stack overflow (MODE1 and ASTAT) */
#define SSEM    0x01000000 /* Bit 24: Status stack empty                      */
#define LSOV    0x02000000 /* Bit 25: Loop stack overflow                     */
#define LSEM    0x04000000 /* Bit 26: Loop stack empty                        */

/* IRPTL and IMASK and IMASKP registers */
#define RSTI    0x00000002 /* Bit  1: Offset: 04: Reset                       */
#define SOVFI   0x00000008 /* Bit  3: Offset: 0c: Stack overflow              */
#define TMZHI   0x00000010 /* Bit  4: Offset: 10: Timer = 0 (high priority)   */
#define VIRPTI  0x00000020 /* Bit  5: Offset: 14: Vector interrupt            */
#define IRQ2I   0x00000040 /* Bit  6: Offset: 18: IRQ2- asserted              */
#define IRQ1I   0x00000080 /* Bit  7: Offset: 1c: IRQ1- asserted              */
#define IRQ0I   0x00000100 /* Bit  8: Offset: 20: IRQ0- asserted              */
#define SPR0I	0x00000400 /* Bit 10: Offset: 28: SPORT0 receive 	      */
#define SPR1I	0x00000800 /* Bit 11: Offset: 2c: SPORT1 receive    	      */
#define SPT0I	0x00001000 /* Bit 12: Offset: 30: SPORT0 transmit  	      */
#define SPT1I	0x00002000 /* Bit 13: Offset: 34: SPORT1 transmit  	      */
#define EP0I	0x00010000 /* Bit 16: Offset: 40: External port channel 0 DMA */
#define EP1I	0x00020000 /* Bit 17: Offset: 44: External port channel 1 DMA */
#define CB7I    0x00200000 /* Bit 21: Offset: 54: Circ. buffer 7 overflow     */
#define CB15I   0x00400000 /* Bit 22: Offset: 58: Circ. buffer 15 overflow    */
#define TMZLI   0x00800000 /* Bit 23: Offset: 5c: Timer = 0 (low priority)    */
#define FIXI    0x01000000 /* Bit 24: Offset: 60: Fixed-pt. overflow          */
#define FLTOI   0x02000000 /* Bit 25: Offset: 64: fltg-pt. overflow           */
#define FLTUI   0x04000000 /* Bit 26: Offset: 68: fltg-pt. underflow          */
#define FLTII   0x08000000 /* Bit 27: Offset: 6c: fltg-pt. invalid            */
#define SFT0I   0x10000000 /* Bit 28: Offset: 70: user software int 0         */
#define SFT1I   0x20000000 /* Bit 29: Offset: 74: user software int 1         */
#define SFT2I   0x40000000 /* Bit 30: Offset: 78: user software int 2         */
#define SFT3I   0x80000000 /* Bit 31: Offset: 7c: user software int 3         */

/* SYSCON Register */
#define SYSCON 0x00	   /* Memory mapped System Configuration Register     */
#define SRST   0x00000001  /* Soft Reset				      */
#define BSO    0x00000002  /* Boot Select Override			      */
#define IIVT   0x00000004  /* Internal Interrupt Vector Table		      */
#define HBW00  0x00000000  /* Host Bus Width: 32bit			      */
#define HBW01  0x00000010  /* Host Bus Width: 16bit			      */
#define HBW10  0x00000020  /* Host Bus Width: 8bit			      */
#define HMSWF  0x00000040  /* Host packing order (0 = LSW first, 1 = MSW)     */
#define HPFLSH 0x00000080  /* Host pack flush				      */
#define IMDW0X 0x00000100  /* Internal memory block 0, extended data (40 bit) */
#define IMDW0  0x00000100  /* Internal memory block 0, extended data (40 bit) */
#define IMDW1X 0x00000200  /* Internal memory block 1, extended data (40 bit) */
#define IMDW1  0x00000200  /* Internal memory block 1, extended data (40 bit) */
#define ADREDY 0x00000400  /* Active Drive REDY */
#define BHD    0x00000800  /* Buffer Hang Disable                             */
#define EBPR00 0x00000000  /* External bus priority: Even		      */
#define EBPR01 0x00010000  /* External bus priority: Core has priority	      */
#define EBPR10 0x00020000  /* External bus priority: IO has priority	      */
#define DCPR   0x00040000  /* Select rotating access priority on DMA6 - DMA9  */

/* SYSTAT Register */
#define SYSTAT 0x03	   /* Memory mapped System Status Register	      */
#define HSTM   0x00000001  /* Host is the Bus Master			      */
#define BSYN   0x00000002  /* Bus arbitration logic is synchronized	      */
#define CRBM   0x00000030  /* Current ADSP21065L Bus Master		      */
#define IDC    0x00000300  /* ADSP21065L ID Code			      */
#define SWPD   0x00001000  /* Data Pending in Slave Write FIFO */
#define VIPD   0x00002000  /* Vector interrupt pending (1 = pending)	      */
#define HPS    0x00004000  /* Host pack status				      */

/* IOCTL register */
#define FLG4O     0x00000001
#define FLG5O     0x00000002
#define FLG6O     0x00000004
#define FLG7O     0x00000008
#define FLG8O     0x00000010
#define FLG9O     0x00000020
#define FLG10O    0x00000040
#define FLG11O    0x00000080
#define DSDCTL    0x00000400
#define DSDCK1    0x00000800
#define SDPGS256  0x00002000
#define SDPGS512  0x00001000
#define SDPGS1024 0x00000000
#define SDSFR     0x00008000
#define SDCL1     0x00010000
#define SDCL2     0x00020000
#define SDCL3     0x00030000
#define SDTRAS0   0X00000000
#define SDTRAS1   0X00040000
#define SDTRAS2   0X00080000
#define SDTRAS3   0X000C0000
#define SDTRAS4   0x00100000
#define SDTRAS5   0X00140000
#define SDTRAS6   0X00180000
#define SDTRAS7   0X001C0000
#define SDTRP0    0x00000000
#define SDTRP1    0x00200000
#define SDTRP2    0x00400000
#define SDTRP3    0x00600000
#define SDTRP4    0x00800000
#define SDTRP5    0x00A00000
#define SDTRP6    0x00C00000
#define SDTRP7    0x00E00000
#define SDPM	  0x01000000
#define SDBS0     0x08000000
#define SDBS1     0x0A000000
#define SDBS2     0x0C000000
#define SDBS3     0x0E000000
#define SDBUF     0x10000000
#define SDBN2     0x00000000
#define SDBN4     0x20000000
#define SDPSS     0x80000000


/*------------------------  SYSTEM registers  -------------------------------------*/

#define		VIRPT		0x01
#define		WAIT		0x02

/*-------------------------  DMA BUFFER registers --------------------------*/

/* These are old register names  */

#define		DMAB0		0x04
#define		DMAB1		0x05

/* These are the new register names  */

#define		EPB0		0x04
#define		EPB1		0x05

/*-------------------------  MESSAGE registers  ----------------------------*/

#define		MSGR_0		0x08
#define		MSGR_1		0x09
#define		MSGR_2		0x0a
#define		MSGR_3		0x0b
#define		MSGR_4		0x0c
#define		MSGR_5		0x0d
#define		MSGR_6		0x0e
#define		MSGR_7		0x0f

/* Real names for these registers don't have an underscore;    */
/* The previous definition left in for legacy.  Future designs */
/* should use the names below.                                 */

#define		MSGR0		0x08
#define		MSGR1		0x09
#define		MSGR2		0x0a
#define		MSGR3		0x0b
#define		MSGR4		0x0c
#define		MSGR5		0x0d
#define		MSGR6		0x0e
#define		MSGR7		0x0f

/*---------------------  MISCELLANEOUS registers  ------------------------*/

#define		BMAX		0x18
#define		BCNT		0x19
#define		ELAST		0x1b

/*---------------------  DMAC registers  ---------------------------------*/

/* These are the old register names  */

#define		DMAC6		0x1c
#define		DMAC7		0x1d

/* These are the new register names  */

#define		DMAC0		0x1c
#define		DMAC1		0x1d

/*--------------------------- 21065L registers  --------------------------*/

#define         SDRDIV          0x20
#define         SDRCNT          0x21
#define         SDADDLAT        0x22

#define         TPERIOD0        0x28
#define         TPWIDTH0        0x29
#define         TCOUNT0         0x2a
#define         TPERIOD1        0x2b
#define         TPWIDTH1        0x2c
#define         TCOUNT1         0x2d
#define         IOCTL           0x2e
#define         IOSTAT          0x2f

/*---------------------  DMA ADDRESS registers ---------------------------*/

#define		II0		0x60
#define		IM0		0x61
#define		C0		0x62
#define		CP0		0x63
#define		GP0		0x64
#define		DB0		0x65
#define		DA0		0x66

#define		II1		0x68
#define		IM1		0x69
#define		C1		0x6A
#define		CP1		0x6B
#define		GP1		0x6C
#define		DB1		0x6D
#define		DA1		0x6E

#define		II2		0x70
#define		IM2		0x71
#define		C2		0x72
#define		CP2		0x73
#define		GP2		0x74
#define		DB2		0x75
#define		DA2		0x76

#define		II3		0x78
#define		IM3		0x79
#define		C3		0x7A
#define		CP3		0x7B
#define		GP3		0x7C
#define		DB3		0x7D
#define		DA3		0x7E

#define		II4		0x30
#define		IM4		0x31
#define		C4		0x32
#define		CP4		0x33
#define		GP4		0x34
#define		DB4		0x35
#define		DA4		0x36
#define		DMASTAT		0x37

#define		II5		0x38
#define		IM5		0x39
#define		C5		0x3A
#define		CP5		0x3B
#define		GP5		0x3C
#define		DB5		0x3D
#define		DA5		0x3E

#define		II6		0x40
#define		IM6		0x41
#define		C6		0x42
#define		CP6		0x43
#define		GP6		0x44
#define		EI6		0x45
#define		EM6		0x46
#define		EC6		0x47

#define		II7		0x48
#define		IM7		0x49
#define		C7		0x4A
#define		CP7		0x4B
#define		GP7		0x4C
#define		EI7		0x4D
#define		EM7		0x4E
#define		EC7		0x4F

#define		II8		0x50
#define		IM8		0x51
#define		C8		0x52
#define		CP8		0x53
#define		GP8		0x54
#define		EI8		0x55
#define		EM8		0x56
#define		EC8		0x57

#define		II9		0x58
#define		IM9		0x59
#define		C9		0x5A
#define		CP9		0x5B
#define		GP9		0x5C
#define		EI9		0x5D
#define		EM9		0x5E
#define		EC9		0x5F


/*---------------------  DMA ADDRESS registers **** NEW Names **** ---------*/

#define		IIR0A		0x60
#define		IMR0A		0x61
#define		CR0A		0x62
#define		CPR0A		0x63
#define		GPR0A		0x64

#define		IIR0B		0x30
#define		IMR0B		0x31
#define		CR0B		0x32
#define		CPR0B		0x33
#define		GPR0B		0x34

#define		IIR1A		0x68
#define		IMR1A		0x69
#define		CR1A		0x6A
#define		CPR1A		0x6B
#define		GPR1A		0x6C

#define		IIR1B		0x38
#define		IMR1B		0x39
#define		CR1B		0x3A
#define		CPR1B		0x3B
#define		GPR1B		0x3C

#define		IIT0A		0x70
#define		IMT0A		0x71
#define		CT0A		0x72
#define		CPT0A		0x73
#define		GPT0A		0x74

#define		IIT0B		0x50
#define		IMT0B		0x51
#define		CT0B		0x52
#define		CPT0B		0x53
#define		GPT0B		0x54


#define		IIT1A		0x78
#define		IMT1A		0x79
#define		CT1A		0x7A
#define		CPT1A		0x7B
#define		GPT1A		0x7C

#define		IIT1B		0x58
#define		IMT1B		0x59
#define		CT1B		0x5A
#define		CPT1B		0x5B
#define		GPT1B		0x5C


#define		IIEP0		0x40
#define		IMEP0		0x41
#define		CEP0		0x42
#define		CPEP0		0x43
#define		GPEP0		0x44
#define		EIEP0		0x45
#define		EMEP0		0x46
#define		ECEP0		0x47

#define		IIEP1		0x48
#define		IMEP1		0x49
#define		CEP1		0x4A
#define		CPEP1		0x4B
#define		GPEP1		0x4C
#define		EIEP1		0x4D
#define		EMEP1		0x4E
#define		ECEP1		0x4F


/*-------------------  MSP BOUNDS CHECKING registers  ---------------------*/

#define		DMAUB		0xa0
#define		DMALB		0xa1
#define		PMAUB		0xa2
#define		PMALB		0xa3
#define		IOAUB		0xa4
#define		IOALB		0xa5
#define		EPAUB		0xa6
#define		EPALB		0xa7

/*---------------  Emulation BOUNDS CHECKING registers  -------------------*/

#define		IOAS		0xac
#define		IOAE		0xad
#define		EPAS		0xae
#define		EPAE		0xaf


/*---------------------------  LINK PORT registers  -----------------------*/

#define		LBUF0		0xc0
#define		LBUF1		0xc1
#define		LBUF2		0xc2
#define		LBUF3		0xc3
#define		LBUF4		0xc4
#define		LBUF5		0xc5
#define		LCTL		0xc6
#define		LCOM		0xc7
#define         LAR             0xc8
#define         LSRQ            0xc9
#define		LPATH1		0xca
#define		LPATH2		0xcb
#define		LPATH3		0xcc
#define		LPCNT		0xcd
#define		CNST1		0xce
#define		CNST2		0xcf


/*---------------------  SPORT registers --------------------------------*/

#define         STCTL0          0xe0
#define         SRCTL0          0xe1
#define         TX0             0xe2
#define         RX0             0xe3
#define         TDIV0           0xe4
#define         TCNT0           0xe5
#define         RDIV0           0xe6
#define         RCNT0           0xe7
#define         MTCS0           0xe8
#define         MRCS0           0xe9
#define         MTCCS0          0xea
#define         MRCCS0          0xeb
#define         KEYWD0          0xec
#define         IMASK0          0xed

#define         STCTL1          0xf0
#define         SRCTL1          0xf1
#define         TX1             0xf2
#define         RX1             0xf3
#define         TDIV1           0xf4
#define         TCNT1           0xf5
#define         RDIV1           0xf6
#define         RCNT1           0xf7
#define         MTCS1           0xf8
#define         MRCS1           0xf9
#define         MTCCS1          0xfa
#define         MRCCS1          0xfb
#define         KEYWD1          0xfc
#define         IMASK1          0xfd


/* -----------  Aliases for TX and Rx ------------- */

#define         TX0_A           0xe2
#define         RX0_A           0xe3
#define         TX1_A           0xf2
#define         RX1_A           0xf3

/* ------------ New regs for 21065L ------------------ */

#define         TX0_B           0xee
#define         RX0_B           0xef
#define         TX1_B           0xfe
#define         RX1_B           0xff
