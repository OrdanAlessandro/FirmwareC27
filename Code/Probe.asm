//--------------------------------------------------
//
//			Aux.asm	funzioni accessorie
//
//--------------------------------------------------

#include "def21065l.h"
#include "Sig_glob.h"
#include "asm_sprt.h"
#include "Def21065.h"
#include "asm_sprt.h"
#include "Bolina.h"
#include "Define.h"
#include "Extern.asm"

.GLOBAL _CalData_MinMax;
.GLOBAL _CalData_DerivativeMinMax;
.GLOBAL	UpdateCalReadData;

.SEGMENT/PM  seg_pmco1;


UpdateCalReadData:

	//Inizio gestione lettura runtime:
	r1 = dm(_time_counter);
	r3 = dm(_calReadDataTime);
	//Numero di interrupt dall'ultimo inserimento calReadData
	r2 = r1-r3;
	r3 = CAL_READ_PERIOD;
	comp(r2,r3);
	if lt jump UpdateCalReadData_end;
	
	//Trascorso 0.5ms dall'ultimo aggiornamento!
	dm(_calReadDataTime) = r1;

	r0 = dm(_calReadDataSize);
	R0 = pass r0;
	//Se non c'è bisogno di bufferizzare, scrive direttamente nel buffer di scrittura
	if eq jump UpdateCalReadData_direct_write_data;
	
		
	//_calReadDataIndex punta al prossimo indice di aggiornamento/inserimento
	r1 = dm(_calReadDataIndex);
	//Calcola elemento corrente del buffer di lettura
	r2 = crd_size;
	r1 = r1 * r2(SSI);
	r2 = _calReadData;
	r1 = r1+r2;
	i1 = r1;
	
	//Carica elemento corrente del buffer di scrittura
	r1 = dm(_calDataIndex);
	r2 = cd_size;
	r1 = r1 * r2(SSI);
	r2 = _calData;
	r1 = r1+r2;
	i0 = r1;
	
//Trasferisce il dato dal buffer di lettura a quello di scrittura
	//Salva tempo in interrupts
	r1 = dm(crd_time, i1);
	dm(cd_time, i0) = r1;	
	//Salva posizione X
	f1 = dm(crd_x, i1);
	dm(cd_x, i0) = f1;
	//Salva posizione Y
	f1 = dm(crd_y, i1);
	dm(cd_y, i0) = f1;
	//Salva posizione Z netta (scorporata della compressione)
	f1 = dm(crd_z, i1);
	f2 = dm(_pos_corrente_mm_cage);
	f1 = f1-f2;
	dm(cd_net_z, i0) = f1;

//Inserisce un nuovo dato nel buffer di lettura
	r1 = dm(_time_counter);
	dm(crd_time, i1) = r1;
	
	i0 = _Vx;
	r1 = dm(v_Cpos, i0);
	f1 = float r1;
	f2 = dm(v_Fix, i0);
	f1 = f1 * f2;
	dm(crd_x, i1) = f1;
	
	i0 = _Vx+AVL;
	r1 = dm(v_Cpos, i0);
	f1 = float r1;
	f2 = dm(v_Fix, i0);
	f1 = f1 * f2;
	dm(crd_y, i1) = f1;
	
	i0 = _Vx+2*AVL;
	r1 = dm(v_Cpos, i0);
	f1 = float r1;
	f2 = dm(v_Fix, i0);
	f1 = f1 * f2;
	dm(crd_z, i1) = f1;
	

//Incrementa il puntatore in lettura
	r0 = dm(_calReadDataSize);
	r1 = dm(_calReadDataIndex);
	r1 = r1+1;
	r2 = 0;
	comp(r1,r0);
	//Resetta l'indice se superata la dimensione
	if ge r1 = r2;
	dm(_calReadDataIndex) = r1;

	jump UpdateCalReadData_write;
	
UpdateCalReadData_direct_write_data:
	//Scrittura diretta nel buffer di scrittura
	
	r1 = dm(_calDataIndex);
	r2 = cd_size;
	r1 = r1 * r2(SSI);
	r2 = _calData;
	r1 = r1+r2;
	i1 = r1;
	
	//Salva tempo in interrupts
	r1 = dm(_time_counter);
	dm(cd_time, i1) = r1;	
	//Salva posizione X
	i0 = _Vx;
	r1 = dm(v_Cpos, i0);
	f1 = float r1;
	f2 = dm(v_Fix, i0);
	f1 = f1 * f2;
	dm(cd_x, i1) = f1;
	//Posizione Y
	i0 = _Vx+AVL;
	r1 = dm(v_Cpos, i0);
	f1 = float r1;
	f2 = dm(v_Fix, i0);
	f1 = f1 * f2;
	dm(cd_y, i1) = f1;
	//Posizione Z netta
	i0 = _Vx+2*AVL;
	r1 = dm(v_Cpos, i0);
	f1 = float r1;
	f2 = dm(v_Fix, i0);
	f1 = f1 * f2;
	
	f2 = dm(_pos_corrente_mm_cage);
	f1 = f1-f2;
	dm(cd_net_z, i1) = f1;

	
UpdateCalReadData_write:
	
//Incrementa puntatore di scrittura
	r0 = CAL_DATA_SIZE;
	r1 = dm(_calDataIndex);
	r2 = r1+1;
	r3 = 0;
	comp(r2,r0);
	if ge r2 = r3;
	dm(_calDataIndex) = r2;
	
	r2 = dm(_calDataWritten);
	r2=r2+1;
	dm(_calDataWritten) = r2;
	
	//Ad ogni passaggio inserisce un nuovo dato ed estrae una lettura del buffer di lettura.
	//I primi _calReadDataSize dati però non sono validi perchè il buffer è inizialmente vuoto
	//Inoltre per poter calcolare la derivata centrata ha bisogno di almeno 3 dati validi nel buffer di scrittura
	r3 = dm(_calReadDataSize);
	r0 = 3;
	r3 = r3+r0;
	
	comp(r2,r3);
	if lt jump UpdateCalReadData_end;
	
//Utilizza il dato: r1 è il puntatore all'ultimo dato inserito -------------------
	
	M12 = 0;
	I12 = DM(_calDataFunction);
	r0 = I12;
	r0 = pass r0;
	if ne call(M12,I12);
	nop;
	nop;	
//Fine utilizza dato-----------------

UpdateCalReadData_end:

	rts;
	nop;
	nop;

UpdateCalReadData.END:

//Funzione per individuare il valore minimo/massimo: R1 contiene l'indice dell'elemento
_CalData_MinMax:
	
	r2 = cd_size;
	r1 = r1 * r2(SSI);
	r2 = _calData;
	r1 = r1+r2;
	i1 = r1;
	
	r3 = _calDataMin;
	i0 = r3;
	//Minimo attuale
	f1 = dm(cm_data, i0);
	//Valore misurato
	f2 = dm(cd_net_z, i1);
	
	//Nota bene salva il valore di DISCESA (discesa massima ==> Z minima)
	comp(f1,f2);
	if le jump test_max;
	
	//Aggiorna il minimo
	dm(cm_z, i0)=f2;
	dm(cm_data, i0)=f2;
	r1 = dm(cd_time, i1);
	dm(cm_time, i0)=r1;
	f1 = dm(cd_x, i1);
	dm(cm_x, i0)=f1;
	f1 = dm(cd_y, i1);
	dm(cm_y, i0)=f1;
	
test_max:
	r3 = _calDataMax;
	i0 = r3;
	//Massimo attuale
	f1 = dm(cm_data, i0);
	
	//Nota bene salva il valore di DISCESA (discesa minima ==> Z massima)
	comp(f1,f2);
	if ge jump CalData_MinMax_end;
	
	//Aggiorna il massimo
	dm(cm_z, i0)=f2;
	dm(cm_data, i0)=f2;
	r1 = dm(cd_time, i1);
	dm(cm_time, i0)=r1;
	f1 = dm(cd_x, i1);
	dm(cm_x, i0)=f1;
	f1 = dm(cd_y, i1);
	dm(cm_y, i0)=f1;
	
CalData_MinMax_end:
	rts;
	nop;
	nop;
	nop;
_CalData_MinMax.END:

/*	Funzione per individuare la derivata minima/massima centrata:
*	dato l'indice i dell'ultimo elemento inserito, calcola la derivata
*	Z'(i-1) = (Z(i)-Z(i-2))/(T_i - T_i-2), tuttavia, poichè a me interessa solo
*	valutra minimo e massimo e la base dei tempi è uniforme, non effettuo
*	la divisione ma valuto il minimo e massimo del numeratore
*/
_CalData_DerivativeMinMax:	
	//Indice i
	r0 = r1;
	
	//Calcola indice i-1 valutando eventuale ricircolo
	r3 = CAL_DATA_SIZE-1;
	r1 = r1-1;
	r1 = pass r1;
	if lt r1=r3;
	
	//Calcola indice i-2 valutando eventuale ricircolo
	r2 = r1;
	r2 = r2-1;
	r2 = pass r2;
	if lt r2=r3;
	
	//R0=indice i
	//R1=indice i-1
	//R2=indice i-2

	//Calcola puntatori
	r3 = cd_size;
	r4 = _calData;
	
	//Calcola i0, puntatore a calData[i]
	r0 = r0 * r3(SSI);
	r0 = r0+r4;
	i0 = r0;
	
	//Calcola i1, puntatore a calData[i-1]
	r1 = r1 * r3(SSI);
	r1 = r1+r4;
	i1 = r1;
	
	//Calcola i2, puntatore a calData[i-2]
	r2 = r2 * r3(SSI);
	r2 = r2+r4;
	i2 = r2;
	
	//i0 punta a calData[i]
	//i1 punta a calData[i-1]
	//i2 punta a calData[i-2]
	
	//Calcola i3, puntatore al minimo
	r3 = _calDataMin;
	i3 = r3;
	
	//Z[i]
	f0 = dm(cd_net_z, i0);
	//Z[i-2]
	f2 = dm(cd_net_z, i2);
	
	//Z[i]-Z[i-2]
	f0 = f0-f2;
	
	//DZmin corrente
	f2 = dm(cm_data, i3);
	
	comp(f0,f2);
	if ge jump test_max1;
	
	//Aggiorna il minimo
	dm(cm_data, i3) = f0;
	r1 = dm(cd_time, i1);
	dm(cm_time, i3)=r1;
	f1 = dm(cd_x, i1);
	dm(cm_x, i3)=f1;
	f1 = dm(cd_y, i1);
	dm(cm_y, i3)=f1;
	f1 = dm(cd_net_z, i1);
	dm(cm_z, i3)=f1;

	
test_max1:

	//Calcola i3, puntatore al massimo
	r3 = _calDataMax;
	i3 = r3;
	
	//DZmax corrente
	f2 = dm(cm_data, i3);
	
	comp(f0,f2);
	if le jump CalData_DerivativeMinMax_end;
	
	//Aggiorna il massimo
	dm(cm_data, i3)=f0;
	r1 = dm(cd_time, i1);
	dm(cm_time, i3)=r1;
	f1 = dm(cd_x, i1);
	dm(cm_x, i3)=f1;
	f1 = dm(cd_y, i1);
	dm(cm_y, i3)=f1;
	f1 = dm(cd_net_z, i1);
	dm(cm_z, i3)=f1;
	
CalData_DerivativeMinMax_end:
	
	rts;
	nop;
	nop;
	nop;
_CalData_DerivativeMinMax.END:



.ENDSEG;  // End of segment seg_pmco1.


