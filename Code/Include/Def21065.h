/******************************************************************************
$Id: DEF21065.H 1.2 1998/09/03 16:21:42 trey Exp $
*****************************************************************************
** Copyright (c) 1998   Analog Devices, Inc.  All Rights Reserved
*****************************************************************************
**                                               $DOCNUM:1125-01-01-001-8201$
** Revision History
** ----------------
** $Log: /User/AMehta/65LMonitor/Projects/ADSP-21065L/kernel/DEF21065.H $
 *
 * 1     10/20/00 9:47a Amehta
 *
 * 1     3/30/99 9:47a Nyee
 *
 * 5     2/08/99 1:36p Kitbuilder
 * nmw: check in from build w90208a
 *
 * 4     2/03/99 10:20a Kitbuilder
 * nmw: check in from doing  build w90203a
 *
 * 3     1/25/99 2:15p Kitbuilder
 *
 * 2     1/20/99 2:56p Nconlif
 * Paragom V1.0 stuff
** Revision 1.2  1998/09/03 16:21:42  trey
** Added more defines to bring up to standards
** Revision 1.1  1998/09/24 15:57:48  trey
** Initial revision
**
*****************************************************************************
** DEF21065.H          $TITLE: IOP Registers$
** ---------
** Description ...
**   Contains the register and bit definitions for the 2106x and 21065
**   DSPs.  The def2106x.h file was modified for its original use as
**   well as specifically for the 21065.
**
****************************************************************************/
#define ADSP21065 1    /* Flag to compile 21065-specific registers  */


/* I/O Processor Register Bit Defs */
/*IOCTL*/
#define FLG4O   0x00000001 /* Bit  0: FLAG4 1=output 0=input     */
#define FLG5O   0x00000002 /* Bit  1: FLAG5 1=output 0=input     */
#define FLG6O   0x00000004 /* Bit  2: FLAG6 1=output 0=input     */
#define FLG7O   0x00000008 /* Bit  3: FLAG7 1=output 0=input     */
#define FLG8O   0x00000010 /* Bit  4: FLAG8 1=output 0=input     */
#define FLG9O   0x00000020 /* Bit  5: FLAG9 1=output 0=input     */
#define FLG10O  0x00000040 /* Bit  6: FLAG10 1=output 0=input     */
#define FLG11O  0x00000080 /* Bit  7: FLAG11 1=output 0=input     */

/*IOSTAT*/
#define FLG4    0x00000001 /* Bit  0: FLAG4 value     */
#define FLG5    0x00000002 /* Bit  1: FLAG5 value     */
#define FLG6    0x00000004 /* Bit  2: FLAG6 value     */
#define FLG7    0x00000008 /* Bit  3: FLAG7 value     */
#define FLG8    0x00000010 /* Bit  4: FLAG8 value     */
#define FLG9    0x00000020 /* Bit  5: FLAG9 value     */
#define FLG10   0x00000040 /* Bit  6: FLAG10 value    */
#define FLG11   0x00000080 /* Bit  7: FLAG11 value    */

/* High 32 bits of RTI opcode  */
#define HIGH32_OF_RTI_OP        0x0B3E0000

/* High 32 bits of JUMP opcode *This assumes that bits 16 - 23 of the
                                jump-to address are 0 */
#define HIGH32_OF_JUMP_OP       0x063e0000

/* This is the size of the body of the packets (48 bits wide) */
#define KERN_BUF_SIZE           512





