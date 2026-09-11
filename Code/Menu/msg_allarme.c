//
// MESSAGGI DI ALLARME
//
//--------------------------------------------------------------------------
//									  1234567890123456
segment("seg_msg") char  msg_01_it[]="STOP OPERATORE";
segment("seg_msg") char  msg_01_in[]="STOP BY OPERATOR";
segment("seg_msg") char  msg_01_sp[]="PARADA POR EL   OPERADOR";
segment("seg_msg") char  msg_01_td[]="";
segment("seg_msg") char* msg_01[]={msg_01_it,msg_01_in,msg_01_sp,msg_01_td};

segment("seg_msg") char  msg_02_it[]="POS. INIZIALE   AGGIORNATA";
segment("seg_msg") char  msg_02_in[]="INITIAL POSITIONUPDATED";
segment("seg_msg") char  msg_02_sp[]="EYE ACTUALIZADO";
segment("seg_msg") char  msg_02_td[]="";
segment("seg_msg") char* msg_02[]={msg_02_it,msg_02_in,msg_02_sp,msg_02_td};
//											1234567890123456
segment("seg_msg") char  msg_03_it[]="MULTILAVORAZIONECOMPLETATA";
segment("seg_msg") char  msg_03_in[]="MULTIPLE JOBS   COMPLETED";
segment("seg_msg") char  msg_03_sp[]="MULTI GRABADO   TERMINADO";
segment("seg_msg") char  msg_03_td[]="";
segment("seg_msg") char* msg_03[]={msg_03_it,msg_03_in,msg_03_sp,msg_03_td};

segment("seg_msg") char  msg_04_it[]="ASSE N ALLARME  AZIONAMENTI";
segment("seg_msg") char  msg_04_in[]="AXIS N DRIVES   ALARM      ";
segment("seg_msg") char  msg_04_sp[]="EJE  N ALARMA   DRIVES     ";
segment("seg_msg") char  msg_04_td[]="";
segment("seg_msg") char* msg_04[]={msg_04_it,msg_04_in,msg_04_sp,msg_04_td};
//											1234567890123456
segment("seg_msg") char  msg_05_it[]="POS. DI PRELIEVOCONO AGGIORNATA";
segment("seg_msg") char  msg_05_in[]="TH WITHDRAW POS UPDATED";
segment("seg_msg") char  msg_05_sp[]="Posición de torreta actualizada";
segment("seg_msg") char  msg_05_td[]="";
segment("seg_msg") char* msg_05[]={msg_05_it,msg_05_in,msg_05_sp,msg_05_td};
//								      1234567890123456
segment("seg_msg") char  msg_06_it[]="ASSE Y:PERICOLO DI COLLISIONE";
segment("seg_msg") char  msg_06_in[]="Y AXIS:COLLISIONPOSSIBLE";
segment("seg_msg") char  msg_06_sp[]="EYE Y: POSIBLE  COLISION";
segment("seg_msg") char  msg_06_td[]="";
segment("seg_msg") char* msg_06[]={msg_06_it,msg_06_in,msg_06_sp,msg_06_td};

segment("seg_msg") char  msg_07_it[]="PAR. REGISTRATI";
segment("seg_msg") char  msg_07_in[]="SETTINGS SAVED";
segment("seg_msg") char  msg_07_sp[]="Parámetros guardados";
segment("seg_msg") char  msg_07_td[]="";
segment("seg_msg") char* msg_07[]={msg_07_it,msg_07_in,msg_07_sp,msg_07_td};
//											1234567890123456
segment("seg_msg") char  msg_08_it[]="PAR.RIPRISTINATI";
segment("seg_msg") char  msg_08_in[]="SETTINGS RESTORED";
segment("seg_msg") char  msg_08_sp[]="Parámetros restaurados";
segment("seg_msg") char  msg_08_td[]="";
segment("seg_msg") char* msg_08[]={msg_08_it,msg_08_in,msg_08_sp,msg_08_td};
//											1234567890123456
segment("seg_msg") char  msg_09_it[]="ALLARME         SICUREZZA";
segment("seg_msg") char  msg_09_in[]="SAFETY ALARM";
segment("seg_msg") char  msg_09_sp[]="Alarma de seguridad";
segment("seg_msg") char  msg_09_td[]="";
segment("seg_msg") char* msg_09[]={msg_09_it,msg_09_in,msg_09_sp,msg_09_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_10_it[]="";
segment("seg_msg") char  msg_10_in[]="";
segment("seg_msg") char  msg_10_sp[]="";
segment("seg_msg") char  msg_10_td[]="";
segment("seg_msg") char* msg_10[]={msg_10_it,msg_10_in,msg_10_sp,msg_10_td};

segment("seg_msg") char  msg_11_it[]="PARAMETRO H     AGGIORNATO";
segment("seg_msg") char  msg_11_in[]="SETTING H       UPDATED";
segment("seg_msg") char  msg_11_sp[]="Parámetro H     actualizado";
segment("seg_msg") char  msg_11_td[]="";
segment("seg_msg") char* msg_11[]={msg_11_it,msg_11_in,msg_11_sp,msg_11_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_12_it[]="PROBLEMA ARRESTOMANDRINO";
segment("seg_msg") char  msg_12_in[]="PROBLEM SPINDLE STOP";
segment("seg_msg") char  msg_12_sp[]="PROBLEMA BLOQUEOMANDRIL";
segment("seg_msg") char  msg_12_td[]="";
segment("seg_msg") char* msg_12[]={msg_12_it,msg_12_in,msg_12_sp,msg_12_td};

segment("seg_msg") char  msg_13_it[]="DATI ASSENTI!   INVIARE PERCORSO";
segment("seg_msg") char  msg_13_in[]="MISSING DATA! TRANSMIT TOOL PATH";
segment("seg_msg") char  msg_13_sp[]="Sin datos!envíe recorrido";
segment("seg_msg") char  msg_13_td[]="";
segment("seg_msg") char* msg_13[]={msg_13_it,msg_13_in,msg_13_sp,msg_13_td};
//											1234567890123456
segment("seg_msg") char  msg_14_it[]="DATI INCOMPLETI!INVIARE PERCORSO";
segment("seg_msg") char  msg_14_in[]="INVALID DATA! TRANSMIT TOOL PATH";
segment("seg_msg") char  msg_14_sp[]="datos incorrectos!envíe recorr.";
segment("seg_msg") char  msg_14_td[]="";
segment("seg_msg") char* msg_14[]={msg_14_it,msg_14_in,msg_14_sp,msg_14_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_15_it[]="ERRORE LETTURA  PARAMETRI";
segment("seg_msg") char  msg_15_in[]="SETTINGS READINGERROR";
segment("seg_msg") char  msg_15_sp[]="Error en lectura de parámetros";
segment("seg_msg") char  msg_15_td[]="";
segment("seg_msg") char* msg_15[]={msg_15_it,msg_15_in,msg_15_sp,msg_15_td};
//											1234567890123456
segment("seg_msg") char  msg_16_it[]="POSIZIONE ATC   ERRATA";
segment("seg_msg") char  msg_16_in[]="WRONG ATC POSITION";
segment("seg_msg") char  msg_16_sp[]="pos almacén inválida";
segment("seg_msg") char  msg_16_td[]="";
segment("seg_msg") char* msg_16[]={msg_16_it,msg_16_in,msg_16_sp,msg_16_td};
//											1234567890123456
segment("seg_msg") char  msg_17_it[]="ALLARME PERDITA DEL VUOTO";
segment("seg_msg") char  msg_17_in[]="LOSS OF VACUUM  ALARM";
segment("seg_msg") char  msg_17_sp[]="ALARMA PÉRDIDA  DE VACÍO";
segment("seg_msg") char  msg_17_td[]="";
segment("seg_msg") char* msg_17[]={msg_17_it,msg_17_in,msg_17_sp,msg_17_td};
//											1234567890123456
segment("seg_msg") char  msg_18_it[]="NON CONSENTITO! MANCA AZZ. ASSI";
segment("seg_msg") char  msg_18_in[]="NOT ALLOWED!UNKNOWN AXES POSITION";
segment("seg_msg") char  msg_18_sp[]="No permitido!Pos. XY desconocida";
segment("seg_msg") char  msg_18_td[]="";
segment("seg_msg") char* msg_18[]={msg_18_it,msg_18_in,msg_18_sp,msg_18_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_19_it[]="RIENTRARE MAG.  UTENSILI";
segment("seg_msg") char  msg_19_in[]="GO BACK TOOL MAGAZINE";
segment("seg_msg") char  msg_19_sp[]="@RIENTRARE MAG. UTENSILI";
segment("seg_msg") char  msg_19_td[]="";
segment("seg_msg") char* msg_19[]={msg_19_it,msg_19_in,msg_19_sp,msg_19_td};
//											12345678901234567890123456789012
segment("seg_msg") char  msg_20_it[]="s FUORI LIMITE  BLOCCO n.       ";
segment("seg_msg") char  msg_20_in[]="s OUT OF LIMITS BLOCK  n.       ";
segment("seg_msg") char  msg_20_sp[]="s fuera limites Bloque n.       ";
segment("seg_msg") char  msg_20_td[]="";
segment("seg_msg") char* msg_20[]={msg_20_it,msg_20_in,msg_20_sp,msg_20_td};

segment("seg_msg") char  msg_21_it[]="PROBLEMI AL MAG.UTENSILI";
segment("seg_msg") char  msg_21_in[]="MAGAZINE PROBLEM";
segment("seg_msg") char  msg_21_sp[]="Problemas de Almacén";
segment("seg_msg") char  msg_21_td[]="";
segment("seg_msg") char* msg_21[]={msg_21_it,msg_21_in,msg_21_sp,msg_21_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_22_it[]="PROBLEMI ALLA   ROTOTAVOLA";
segment("seg_msg") char  msg_22_in[]="CIRCULAR TABLE  PROBLEM";
segment("seg_msg") char  msg_22_sp[]="Problemas de la mesa circular";
segment("seg_msg") char  msg_22_td[]="";
segment("seg_msg") char* msg_22[]={msg_22_it,msg_22_in,msg_22_sp,msg_22_td};
//											1234567890123456
segment("seg_msg") char  msg_23_it[]="BARRIERA ATTIVA!PREMERE START";
segment("seg_msg") char  msg_23_in[]="BARRIER IS ON!  PRESS START";
segment("seg_msg") char  msg_23_sp[]="BARRERA ACTIVA! PULSE START";
segment("seg_msg") char  msg_23_td[]="";
segment("seg_msg") char* msg_23[]={msg_23_it,msg_23_in,msg_23_sp,msg_23_td};
//					     			  1234567890123456
segment("seg_msg") char  msg_24_it[]="CONO NON        INSERITO";
segment("seg_msg") char  msg_24_in[]="TOOLHOLDER NOT  ENGAGED";
segment("seg_msg") char  msg_24_sp[]="CONO NO INSERTADO";
segment("seg_msg") char  msg_24_td[]="";
segment("seg_msg") char* msg_24[]={msg_24_it,msg_24_in,msg_24_sp,msg_24_td};

segment("seg_msg") char  msg_25_it[]="CONO GIA'       INSERITO";
segment("seg_msg") char  msg_25_in[]="TOOLHOLDER      ENGAGED";
segment("seg_msg") char  msg_25_sp[]="CONO INSERTADO";
segment("seg_msg") char  msg_25_td[]="";
segment("seg_msg") char* msg_25[]={msg_25_it,msg_25_in,msg_25_sp,msg_25_td};

segment("seg_msg") char  msg_26_it[]="NUMERO UTENSILE ERRATO";
segment("seg_msg") char  msg_26_in[]="WRONG TOOL      NUMBER";
segment("seg_msg") char  msg_26_sp[]="NúMERO HERRAM.  INVáLIDO";
segment("seg_msg") char  msg_26_td[]="";
segment("seg_msg") char* msg_26[]={msg_26_it,msg_26_in,msg_26_sp,msg_26_td};

segment("seg_msg") char  msg_27_it[]="TORRETTA VUOTA";
segment("seg_msg") char  msg_27_in[]="EMPTY TURRET";
segment("seg_msg") char  msg_27_sp[]="TORRETA VACIA";
segment("seg_msg") char  msg_27_td[]="";
segment("seg_msg") char* msg_27[]={msg_27_it,msg_27_in,msg_27_sp,msg_27_td};

segment("seg_msg") char  msg_28_it[]="TORRETTA        OCCUPATA";
segment("seg_msg") char  msg_28_in[]="ENGAGED TURRET";
segment("seg_msg") char  msg_28_sp[]="TORRETA OCUPADA";
segment("seg_msg") char  msg_28_td[]="";
segment("seg_msg") char* msg_28[]={msg_28_it,msg_28_in,msg_28_sp,msg_28_td};
//					     			  12345678901234561234567890123456
segment("seg_msg") char  msg_29_it[]="PROBLEMI ARIA   COMPRESSA";
segment("seg_msg") char  msg_29_in[]="PROBLEMS WITH   COMPRESSED AIR";
segment("seg_msg") char  msg_29_sp[]="problemas con elaire comprimido";
segment("seg_msg") char  msg_29_td[]="";
segment("seg_msg") char* msg_29[]={msg_29_it,msg_29_in,msg_29_sp,msg_29_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_30_it[]="ALLARME PNEUMATICA DIAMANTATRICE";
segment("seg_msg") char  msg_30_in[]="DIAMOND PNEUMATIC ALARM";
segment("seg_msg") char  msg_30_sp[]="ALARMA NEUMáTICA DIAMANTATRICE";
segment("seg_msg") char  msg_30_td[]="";
segment("seg_msg") char* msg_30[]={msg_30_it,msg_30_in,msg_30_sp,msg_30_td};

segment("seg_msg") char  msg_31_it[]="PLC IN ALLARME";
segment("seg_msg") char  msg_31_in[]="PLC ALARM";
segment("seg_msg") char  msg_31_sp[]="ALARMA PLC";
segment("seg_msg") char  msg_31_td[]="";
segment("seg_msg") char* msg_31[]={msg_31_it,msg_31_in,msg_31_sp,msg_31_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_32_it[]="CHECK CMD ISO!  RIGA %d";
segment("seg_msg") char  msg_32_in[]="CHECK ISO CMD!  ROW %d";
segment("seg_msg") char  msg_32_sp[]="CHECK CMD ISO!  FILA %d";
segment("seg_msg") char  msg_32_td[]="";
segment("seg_msg") char* msg_32[]={msg_32_it,msg_32_in,msg_32_sp,msg_32_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_33_it[]="ALLARME INVERTER";
segment("seg_msg") char  msg_33_in[]="SPINDLE INVERTERALARM";
segment("seg_msg") char  msg_33_sp[]="ALARMA INVERTER";
segment("seg_msg") char  msg_33_td[]="";
segment("seg_msg") char* msg_33[]={msg_33_it,msg_33_in,msg_33_sp,msg_33_td};
//					     			  1234567890123456
segment("seg_msg") char  msg_34_it[]="ALLARME FLUSSO  COND.";
segment("seg_msg") char  msg_34_in[]="FLUX CHILLER    ALARM";
segment("seg_msg") char  msg_34_sp[]="ALARMA FLUJO    CHILLER";
segment("seg_msg") char  msg_34_td[]="";
segment("seg_msg") char* msg_34[]={msg_34_it,msg_34_in,msg_34_sp,msg_34_td};
//											1234567890123456
segment("seg_msg") char  msg_35_it[]="ALLARME TEMPERA-TURA COND.";
segment("seg_msg") char  msg_35_in[]="TEMPERATURE     CHILLER ALARM";
segment("seg_msg") char  msg_35_sp[]="ALARMA TEMPERA- TURA CHILLER";
segment("seg_msg") char  msg_35_td[]="";
segment("seg_msg") char* msg_35[]={msg_35_it,msg_35_in,msg_35_sp,msg_35_td};
//											1234567890123456
segment("seg_msg") char  msg_36_it[]="RIPETIZIONI     COMPLETATE";
segment("seg_msg") char  msg_36_in[]="END OF REPETITIONS";
segment("seg_msg") char  msg_36_sp[]="FIN DE REPETICIONES";
segment("seg_msg") char  msg_36_td[]="";
segment("seg_msg") char* msg_36[]={msg_36_it,msg_36_in,msg_36_sp,msg_36_td};
//											1234567890123456
segment("seg_msg") char  msg_37_it[]="ALLARME SENSORE DI FINE CORSA";
segment("seg_msg") char  msg_37_in[]="END SWITCH SENSOR ALARM";
segment("seg_msg") char  msg_37_sp[]="ALARMA SENSOR FINAL DE RECORRIDO";
segment("seg_msg") char  msg_37_td[]="";
segment("seg_msg") char* msg_37[]={msg_37_it,msg_37_in,msg_37_sp,msg_37_td};
//											1234567890123456
segment("seg_msg") char  msg_38_it[]="MANDRINO ACCESO!COMANDO IGNORATO";
segment("seg_msg") char  msg_38_in[]="SPINDLE ON! COMMAND IGNORED";
segment("seg_msg") char  msg_38_sp[]="MANDRIL EN MARCHA!MANDO IGNORADO";
segment("seg_msg") char  msg_38_td[]="";
segment("seg_msg") char* msg_38[]={msg_38_it,msg_38_in,msg_38_sp,msg_38_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_39_it[]="CONTROLLARE     VELOCITA'";
segment("seg_msg") char  msg_39_in[]="CHECK FEED RATE";
segment("seg_msg") char  msg_39_sp[]="CONTROLAR       VELOCIDAD";
segment("seg_msg") char  msg_39_td[]="";
segment("seg_msg") char* msg_39[]={msg_39_it,msg_39_in,msg_39_sp,msg_39_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_40_it[]="Txx CONTROLLARE UTENSILE";
segment("seg_msg") char  msg_40_in[]="Txx CHECK TOOL";
segment("seg_msg") char  msg_40_sp[]="Txx CONTROLAR   HERRAMIENTA";
segment("seg_msg") char  msg_40_td[]="";
segment("seg_msg") char* msg_40[]={msg_40_it,msg_40_in,msg_40_sp,msg_40_td};
//											1234567890123456
segment("seg_msg") char  msg_41_it[]="ALLARME BARRIERA";
segment("seg_msg") char  msg_41_in[]="BARRIER ALARM";
segment("seg_msg") char  msg_41_sp[]="ALARMA BARRERA";
segment("seg_msg") char  msg_41_td[]="";
segment("seg_msg") char* msg_41[]={msg_41_it,msg_41_in,msg_41_sp,msg_41_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_42_it[]="AGGIORNAMENTO FWIN CORSO";
segment("seg_msg") char  msg_42_in[]="FIRMWARE UPDATE IN PROGRESS";
segment("seg_msg") char  msg_42_sp[]="Actualización fw en curso";
segment("seg_msg") char  msg_42_td[]="";
segment("seg_msg") char* msg_42[]={msg_42_it,msg_42_in,msg_42_sp,msg_42_td};
//											1234567890123456
segment("seg_msg") char  msg_43_it[]="AGGIORNAMENTO FWCOMPLETATO";
segment("seg_msg") char  msg_43_in[]="FIRMWARE UPDATE COMPLETED";
segment("seg_msg") char  msg_43_sp[]="Actualización fw terminado";
segment("seg_msg") char  msg_43_td[]="";
segment("seg_msg") char* msg_43[]={msg_43_it,msg_43_in,msg_43_sp,msg_43_td};
//					     					1234567890123456
segment("seg_msg") char  msg_44_it[]="PROBLEMI CON IL PLC";
segment("seg_msg") char  msg_44_in[]="PROBLEM WITH PLC";
segment("seg_msg") char  msg_44_sp[]="PROBLEMI CON IL PLC";
segment("seg_msg") char  msg_44_td[]="";
segment("seg_msg") char* msg_44[]={msg_44_it,msg_44_in,msg_44_sp,msg_44_td};
//											1234567890123456789012345678901
segment("seg_msg") char  msg_45_it[]="ASSE ?          ALLARME ENCODER";
segment("seg_msg") char  msg_45_in[]="AXIS ?          ENCODER ALARM";
segment("seg_msg") char  msg_45_sp[]="EJE  ?          ALARMA ENCODER";
segment("seg_msg") char  msg_45_td[]="";
segment("seg_msg") char* msg_45[]={msg_45_it,msg_45_in,msg_45_sp,msg_45_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_46_it[]="s FUORI LIMITE";
segment("seg_msg") char  msg_46_in[]="s OUT OF LIMITS";
segment("seg_msg") char  msg_46_sp[]="s fuera limites";
segment("seg_msg") char  msg_46_td[]="";
segment("seg_msg") char* msg_46[]={msg_46_it,msg_46_in,msg_46_sp,msg_46_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_47_it[]="SPORTELLO APERTO";
segment("seg_msg") char  msg_47_in[]="DOOR OPEN";
segment("seg_msg") char  msg_47_sp[]="SPORTELLO APERTO";
segment("seg_msg") char  msg_47_td[]="";
segment("seg_msg") char* msg_47[]={msg_47_it,msg_47_in,msg_47_sp,msg_47_td};

segment("seg_msg") char  msg_48_it[]="LISTELLI        ESAURITI";
segment("seg_msg") char  msg_48_in[]="STRIPS EXHAUSTED";
segment("seg_msg") char  msg_48_sp[]="LISTELLI        ESAURITI";
segment("seg_msg") char  msg_48_td[]="";
segment("seg_msg") char* msg_48[]={msg_48_it,msg_48_in,msg_48_sp,msg_48_td};

segment("seg_msg") char  msg_49_it[]="PROBLEMA AL     BLOCCO LISTELLI";
segment("seg_msg") char  msg_49_in[]="PROBLEM TO BLOCK OF STRIPS";
segment("seg_msg") char  msg_49_sp[]="PROBLEMA AL     BLOCCO LISTELLI";
segment("seg_msg") char  msg_49_td[]="";
segment("seg_msg") char* msg_49[]={msg_49_it,msg_49_in,msg_49_sp,msg_49_td};

segment("seg_msg") char  msg_50_it[]="PROBLEMA ALLA   MORSA LISTELLI";
segment("seg_msg") char  msg_50_in[]="PROBLEM TO VISE OF STRIPS";
segment("seg_msg") char  msg_50_sp[]="PROBLEMA ALLA   MORSA LISTELLI";
segment("seg_msg") char  msg_50_td[]="";
segment("seg_msg") char* msg_50[]={msg_50_it,msg_50_in,msg_50_sp,msg_50_td};

segment("seg_msg") char  msg_51_it[]="PROBLEMA AL     CARICO LISTELLI";
segment("seg_msg") char  msg_51_in[]="PROBLEM TO LOAD STRIPS";
segment("seg_msg") char  msg_51_sp[]="PROBLEMA AL     CARICO LISTELLI";
segment("seg_msg") char  msg_51_td[]="";
segment("seg_msg") char* msg_51[]={msg_51_it,msg_51_in,msg_51_sp,msg_51_td};
//					     					1234567890123456
segment("seg_msg") char  msg_52_it[]="OPERAZIONE      NON COMPLETATA";
segment("seg_msg") char  msg_52_in[]="OPERATION NOT   COMPLETED";
segment("seg_msg") char  msg_52_sp[]="OPERAZIONE      NON COMPLETATA";
segment("seg_msg") char  msg_52_td[]="";
segment("seg_msg") char* msg_52[]={msg_52_it,msg_52_in,msg_52_sp,msg_52_td};

segment("seg_msg") char  msg_53_it[]="ERRORE RX DATI";
segment("seg_msg") char  msg_53_in[]="RX DATA ERROR";
segment("seg_msg") char  msg_53_sp[]="ERRORE RX DATI";
segment("seg_msg") char  msg_53_td[]="";
segment("seg_msg") char* msg_53[]={msg_53_it,msg_53_in,msg_53_sp,msg_53_td};
//					     			  1234567890123456
segment("seg_msg") char  msg_54_it[]="ASSE x ERRORE SU ZERO ENCODER";
segment("seg_msg") char  msg_54_in[]="AXIS x ERROR ON ZERO ENCODER";
segment("seg_msg") char  msg_54_sp[]="EJE  x ERROR SU ZERO ENCODER";
segment("seg_msg") char  msg_54_td[]="";
segment("seg_msg") char* msg_54[]={msg_54_it,msg_54_in,msg_54_sp,msg_54_td};
//					     					12345678901234561234567890123456
segment("seg_msg") char  msg_55_it[]="NON CONSENTITO! PARAMETRI ERRATI";
segment("seg_msg") char  msg_55_in[]="NOT ALLOWED! WRONG SETTINGS";
segment("seg_msg") char  msg_55_sp[]="No permitido!Error de parámetros";
segment("seg_msg") char  msg_55_td[]="";
segment("seg_msg") char* msg_55[]={msg_55_it,msg_55_in,msg_55_sp,msg_55_td};

segment("seg_msg") char  msg_56_it[]="ATTESA";
segment("seg_msg") char  msg_56_in[]="WAIT";
segment("seg_msg") char  msg_56_sp[]="ESPERA";
segment("seg_msg") char  msg_56_td[]="";
segment("seg_msg") char* msg_56[]={msg_56_it,msg_56_in,msg_56_sp,msg_56_td};

//									    		   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  txt_attesa_load_iso_it[]="ATTESA CARICAM. FILE ISO";
segment("seg_msg") char  txt_attesa_load_iso_in[]="WAIT FOR        ISO FILE LOADING";
segment("seg_msg") char  txt_attesa_load_iso_sp[]="ESPERA";
segment("seg_msg") char  txt_attesa_load_iso_td[]="";
segment("seg_msg") char* txt_attesa_load_iso[]={txt_attesa_load_iso_it,txt_attesa_load_iso_in,txt_attesa_load_iso_sp,txt_attesa_load_iso_td};

//											1234567890123456
segment("seg_msg") char  msg_57_it[]="MOV.MINIMO:0.001";
segment("seg_msg") char  msg_57_in[]="MIN STEP:  0.001";
segment("seg_msg") char  msg_57_sp[]="MOV.MINIMO:0.001";
segment("seg_msg") char  msg_57_td[]="";
segment("seg_msg") char* msg_57[]={msg_57_it,msg_57_in,msg_57_sp,msg_57_td};

segment("seg_msg") char  msg_58_it[]="FUNZIONALITA'   NON DISPONIBILE";
segment("seg_msg") char  msg_58_in[]="FUNCTION NOT    AVAILABLE";
segment("seg_msg") char  msg_58_sp[]="Función no disponible";
segment("seg_msg") char  msg_58_td[]="";
segment("seg_msg") char* msg_58[]={msg_58_it,msg_58_in,msg_58_sp,msg_58_td};

//msg_selettore_settings
segment("seg_msg") char  msg_59_it[]="SELETTORE MODALEIN SETTING";
segment("seg_msg") char  msg_59_in[]="MODE SELECTOR   IN SETTINGS";
segment("seg_msg") char  msg_59_sp[]="INTERRUPTOR MODALES EN SETTING";
segment("seg_msg") char  msg_59_td[]="";
segment("seg_msg") char* msg_59[]={msg_59_it,msg_59_in,msg_59_sp,msg_59_td};

//msg_selettore_normal
segment("seg_msg") char  msg_60_it[]="SELETTORE MODALEIN NORMAL";
segment("seg_msg") char  msg_60_in[]="MODE SELECTOR  IN NORMAL";
segment("seg_msg") char  msg_60_sp[]="INTERRUPTOR MODALES EN NORMAL";
segment("seg_msg") char  msg_60_td[]="";
segment("seg_msg") char* msg_60[]={msg_60_it,msg_60_in,msg_60_sp,msg_60_td};

segment("seg_msg") char  msg_61_it[]="PAUSA";
segment("seg_msg") char  msg_61_in[]="PAUSE";
segment("seg_msg") char  msg_61_sp[]="PAUSA";
segment("seg_msg") char  msg_61_td[]="";
segment("seg_msg") char* msg_61[]={msg_61_it,msg_61_in,msg_61_sp,msg_61_td};

segment("seg_msg") char  msg_62_it[]="ALLARME         TENSIONE 24V";
segment("seg_msg") char  msg_62_in[]="24V SUPPLY      ALARM";
segment("seg_msg") char  msg_62_sp[]="Alarma Tensión 24V";
segment("seg_msg") char  msg_62_td[]="";
segment("seg_msg") char* msg_62[]={msg_62_it,msg_62_in,msg_62_sp,msg_62_td};

segment("seg_msg") char  msg_63_it[]="ALLARME         TENSIONE 5V";
segment("seg_msg") char  msg_63_in[]="5V SUPPLY       ALARM";
segment("seg_msg") char  msg_63_sp[]="Alarma Tensión 5V";
segment("seg_msg") char  msg_63_td[]="";
segment("seg_msg") char* msg_63[]={msg_63_it,msg_63_in,msg_63_sp,msg_63_td};
//											1234567890123456
segment("seg_msg") char  msg_64_it[]="ALL. PRESSIONE  IMPIANTO";
segment("seg_msg") char  msg_64_in[]="SYSTEM PRESSURE ALARM";
segment("seg_msg") char  msg_64_sp[]="ALARMA SISTEMA  DE PRESIÓN";
segment("seg_msg") char  msg_64_td[]="";
segment("seg_msg") char* msg_64[]={msg_64_it,msg_64_in,msg_64_sp,msg_64_td};

segment("seg_msg") char  msg_65_it[]="ALLARME LIVELLO SPRAY";
segment("seg_msg") char  msg_65_in[]="LIQUID COOLING ALARM";
segment("seg_msg") char  msg_65_sp[]="ALARMA LÍQUIDO DE REFRIGERACIÓN";
segment("seg_msg") char  msg_65_td[]="";
segment("seg_msg") char* msg_65[]={msg_65_it,msg_65_in,msg_65_sp,msg_65_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_66_it[]="ALL. PNEUMATICA MANDRINI";
segment("seg_msg") char  msg_66_in[]="PNEUMATIC SPINDLE ALARM";
segment("seg_msg") char  msg_66_sp[]="ALARMA NEUMáTICAMANDRIL";
segment("seg_msg") char  msg_66_td[]="";
segment("seg_msg") char* msg_66[]={msg_66_it,msg_66_in,msg_66_sp,msg_66_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_67_it[]="ALLARME ASSI YZ POSIZIONE #0";
segment("seg_msg") char  msg_67_in[]="ALARM AXES YZ   POSITION #0";
segment("seg_msg") char  msg_67_sp[]="ALARMA EJE YZ   POSIZIONE #0";
segment("seg_msg") char  msg_67_td[]="";
segment("seg_msg") char* msg_67[]={msg_67_it,msg_67_in,msg_67_sp,msg_67_td};

//ex msg_selettore_attivo			  12345678901234561234567890123456
segment("seg_msg") char  msg_68_it[]="SELETTORE MODALEATTIVO";
segment("seg_msg") char  msg_68_in[]="SWITCH TO NORMALMODE";
segment("seg_msg") char  msg_68_sp[]="VOLVER AL MODO  NORMAL";
segment("seg_msg") char  msg_68_td[]="";
segment("seg_msg") char* msg_68[]={msg_68_it,msg_68_in,msg_68_sp,msg_68_td};

//											12345678901234561234567890123456
segment("seg_msg") char  msg_69_it[]="";
segment("seg_msg") char  msg_69_in[]="";
segment("seg_msg") char  msg_69_sp[]="";
segment("seg_msg") char  msg_69_td[]="";
segment("seg_msg") char* msg_69[]={msg_69_it,msg_69_in,msg_69_sp,msg_69_td};
//											1234567890123456
segment("seg_msg") char  msg_70_it[]="CHECKSUM ERROR";
segment("seg_msg") char  msg_70_in[]="CHECKSUM ERROR";
segment("seg_msg") char  msg_70_sp[]="CHECKSUM ERROR";
segment("seg_msg") char  msg_70_td[]="";
segment("seg_msg") char* msg_70[]={msg_70_it,msg_70_in,msg_70_sp,msg_70_td};
//											1234567890123456
segment("seg_msg") char  msg_71_it[]="ERASE FLASH ERROR";
segment("seg_msg") char  msg_71_in[]="ERASE FLASH ERROR";
segment("seg_msg") char  msg_71_sp[]="BORRAR FLASH ERROR";
segment("seg_msg") char  msg_71_td[]="";
segment("seg_msg") char* msg_71[]={msg_71_it,msg_71_in,msg_71_sp,msg_71_td};
//											1234567890123456
segment("seg_msg") char  msg_72_it[]="WRITE FLASH ERROR";
segment("seg_msg") char  msg_72_in[]="WRITE FLASH ERROR";
segment("seg_msg") char  msg_72_sp[]="ESCRIBE FLASH ERROR";
segment("seg_msg") char  msg_72_td[]="";
segment("seg_msg") char* msg_72[]={msg_72_it,msg_72_in,msg_72_sp,msg_72_td};

//					    1234567890123456
segment("seg_msg") char  msg_73_it[]="ALLINEAMENTO NONCONSENTITO";
segment("seg_msg") char  msg_73_in[]="ALIGNMENT NOT   ALLOWED";
segment("seg_msg") char  msg_73_sp[]="ALLINEAMENTO NONCONSENTITO";
segment("seg_msg") char  msg_73_td[]="";
segment("seg_msg") char* msg_73[]={msg_73_it,msg_73_in,msg_73_sp,msg_73_td};
//											1234567890123456
segment("seg_msg") char  msg_74_it[]="ERR RILEVAMENTO FORO";
segment("seg_msg") char  msg_74_in[]="ERROR DETECTION HOLE";
segment("seg_msg") char  msg_74_sp[]="ERR RILEVAMENTO FORO";
segment("seg_msg") char  msg_74_td[]="";
segment("seg_msg") char* msg_74[]={msg_74_it,msg_74_in,msg_74_sp,msg_74_td};
//									  1234567890123456
segment("seg_msg") char  msg_75_it[]="VERIFICARE DATI LASTRA";
segment("seg_msg") char  msg_75_in[]="CHECK PLATE DATA";
segment("seg_msg") char  msg_75_sp[]="COMPROBAR DATOS PLACA";
segment("seg_msg") char  msg_75_td[]="";
segment("seg_msg") char* msg_75[]={msg_75_it,msg_75_in,msg_75_sp,msg_75_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_76_it[]="ER CAMBIO ANELLIMANO DI PRESA";
segment("seg_msg") char  msg_76_in[]="";
segment("seg_msg") char  msg_76_sp[]="";
segment("seg_msg") char  msg_76_td[]="";
segment("seg_msg") char* msg_76[]={msg_76_it,msg_76_in,msg_76_sp,msg_76_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_77_it[]="ER CAMBIO ANELLINON COMPLETATO";
segment("seg_msg") char  msg_77_in[]="";
segment("seg_msg") char  msg_77_sp[]="";
segment("seg_msg") char  msg_77_td[]="";
segment("seg_msg") char* msg_77[]={msg_77_it,msg_77_in,msg_77_sp,msg_77_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_78_it[]="ER CAMBIO ANELLIDEPOSITO";
segment("seg_msg") char  msg_78_in[]="";
segment("seg_msg") char  msg_78_sp[]="";
segment("seg_msg") char  msg_78_td[]="";
segment("seg_msg") char* msg_78[]={msg_78_it,msg_78_in,msg_78_sp,msg_78_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_79_it[]="ER CAMBIO ANELLIDEPOSITO PIENO";
segment("seg_msg") char  msg_79_in[]="";
segment("seg_msg") char  msg_79_sp[]="";
segment("seg_msg") char  msg_79_td[]="";
segment("seg_msg") char* msg_79[]={msg_79_it,msg_79_in,msg_79_sp,msg_79_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_80_it[]="ER CAMBIO ANELLIPRELIEVO";
segment("seg_msg") char  msg_80_in[]="";
segment("seg_msg") char  msg_80_sp[]="";
segment("seg_msg") char  msg_80_td[]="";
segment("seg_msg") char* msg_80[]={msg_80_it,msg_80_in,msg_80_sp,msg_80_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_81_it[]="ER CAMBIO ANELLIPRELIEVO VUOTO";
segment("seg_msg") char  msg_81_in[]="";
segment("seg_msg") char  msg_81_sp[]="";
segment("seg_msg") char  msg_81_td[]="";
segment("seg_msg") char* msg_81[]={msg_81_it,msg_81_in,msg_81_sp,msg_81_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_82_it[]="ERR CAMBIO TUBO";
segment("seg_msg") char  msg_82_in[]="";
segment("seg_msg") char  msg_82_sp[]="";
segment("seg_msg") char  msg_82_td[]="";
segment("seg_msg") char* msg_82[]={msg_82_it,msg_82_in,msg_82_sp,msg_82_td};

//											12345678901234561234567890123456
segment("seg_msg") char  msg_83_it[]="ERRORE CARRO DX";
segment("seg_msg") char  msg_83_in[]="";
segment("seg_msg") char  msg_83_sp[]="";
segment("seg_msg") char  msg_83_td[]="";
segment("seg_msg") char* msg_83[]={msg_83_it,msg_83_in,msg_83_sp,msg_83_td};

//											12345678901234561234567890123456
segment("seg_msg") char  msg_84_it[]="ERRORE CARRO SX";
segment("seg_msg") char  msg_84_in[]="";
segment("seg_msg") char  msg_84_sp[]="";
segment("seg_msg") char  msg_84_td[]="";
segment("seg_msg") char* msg_84[]={msg_84_it,msg_84_in,msg_84_sp,msg_84_td};

//											12345678901234561234567890123456
segment("seg_msg") char  msg_85_it[]="ERRORE TIME-OUT";
segment("seg_msg") char  msg_85_in[]="TIME-OUT ERROR";
segment("seg_msg") char  msg_85_sp[]="ERRORE TIME-OUT";
segment("seg_msg") char  msg_85_td[]="";
segment("seg_msg") char* msg_85[]={msg_85_it,msg_85_in,msg_85_sp,msg_85_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_86_it[]="MANDRINO        NON ABILITATO";
segment("seg_msg") char  msg_86_in[]="SPINDLE IS NOT  ENABLED";
segment("seg_msg") char  msg_86_sp[]="MANDRIL NO ESTÁ HABILITADO";
segment("seg_msg") char  msg_86_td[]="";
segment("seg_msg") char* msg_86[]={msg_86_it,msg_86_in,msg_86_sp,msg_86_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_87_it[]="AGG. POSIZIONE? CONFERMARE CON E";
segment("seg_msg") char  msg_87_in[]="UPD POSITION?   CONFIRMAR WITH E";
segment("seg_msg") char  msg_87_sp[]="AGG. POSIZIONE? CONFERMARE CON E";
segment("seg_msg") char  msg_87_td[]="";
segment("seg_msg") char* msg_87[]={msg_87_it,msg_87_in,msg_87_sp,msg_87_td};
//											12345678901234561234567890123456
segment("seg_msg") char  msg_88_it[]="ER CAMBIO ANELLICARRELLO";
segment("seg_msg") char  msg_88_in[]="";
segment("seg_msg") char  msg_88_sp[]="";
segment("seg_msg") char  msg_88_td[]="";
segment("seg_msg") char* msg_88[]={msg_88_it,msg_88_in,msg_88_sp,msg_88_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_89_it[]="NO DISPOSITIVO  RIGA            ";
segment("seg_msg") char  msg_89_in[]="NO DEVICE       ROW             ";
segment("seg_msg") char  msg_89_sp[]="NO DISPOSITIVO  FILA            ";
segment("seg_msg") char  msg_89_td[]="";
segment("seg_msg") char* msg_89[]={msg_89_it,msg_89_in,msg_89_sp,msg_89_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_90_it[]="TASTATURA ATTIVA";
segment("seg_msg") char  msg_90_in[]="PROBING ACTIVE";
segment("seg_msg") char  msg_90_sp[]="SONDEAR ACTIVO";
segment("seg_msg") char  msg_90_td[]="";
segment("seg_msg") char* msg_90[]={msg_90_it,msg_90_in,msg_90_sp,msg_90_td};



//---------------------------------------------------------
//
// 			MESSAGGI PER IL PRESET
//
//---------------------------------------------------------
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_91_it[]="ERRORE PRESET:  MAX DISCESA Z";
segment("seg_msg") char  msg_91_in[]="PRESET ERROR:   MAX DESCENT Z";
segment("seg_msg") char  msg_91_sp[]="ERROR PRESET:   MAX DESCENSO Z";
segment("seg_msg") char  msg_91_td[]="";
segment("seg_msg") char* msg_91[]={msg_91_it,msg_91_in,msg_91_sp,msg_91_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_92_it[]="ERRORE PRESET:  ALT OPERATORE";
segment("seg_msg") char  msg_92_in[]="PRESET ERROR:   USER ALT";
segment("seg_msg") char  msg_92_sp[]="ERROR PRESET:   OPERADOR ALT";
segment("seg_msg") char  msg_92_td[]="";
segment("seg_msg") char* msg_92[]={msg_92_it,msg_92_in,msg_92_sp,msg_92_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_93_it[]="ERRORE PRESET:  CHECK SENSORE";
segment("seg_msg") char  msg_93_in[]="PRESET ERROR:   CHECK SENSOR";
segment("seg_msg") char  msg_93_sp[]="ERROR PRESET:   CHECK SENSOR";
segment("seg_msg") char  msg_93_td[]="";
segment("seg_msg") char* msg_93[]={msg_93_it,msg_93_in,msg_93_sp,msg_93_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_94_it[]="ALL. PNEUMATICA SATINATRICE";
segment("seg_msg") char  msg_94_in[]="PNEUMATIC BURNISHING ALARM";
segment("seg_msg") char  msg_94_sp[]="ALARMA NEUMáTICASATINADORA";
segment("seg_msg") char  msg_94_td[]="";
segment("seg_msg") char* msg_94[]={msg_94_it,msg_94_in,msg_94_sp,msg_94_td};


//---------------------------------------------------------
//
// 			MESSAGGI PER CARICA LASTRA
//
//---------------------------------------------------------

segment("seg_msg") char  msg_95_it[]="ALIM. LASTRA    ERRORE PRESSA";
segment("seg_msg") char  msg_95_in[]="FEEDER PLATE    PRESS ERROR";
segment("seg_msg") char  msg_95_sp[]="ALIMENTA PLACA  ERROR PRESSA";
segment("seg_msg") char  msg_95_td[]="";
segment("seg_msg") char* msg_95[]={msg_95_it,msg_95_in,msg_95_sp,msg_95_td};

segment("seg_msg") char  msg_96_it[]="ALIM. LASTRA    ERRORE VUOTO";
segment("seg_msg") char  msg_96_in[]="FEEDER PLATE    VACUUM ERROR";
segment("seg_msg") char  msg_96_sp[]="ALIMENTA PLACA  ERROR VACÍO";
segment("seg_msg") char  msg_96_td[]="";
segment("seg_msg") char* msg_96[]={msg_96_it,msg_96_in,msg_96_sp,msg_96_td};

segment("seg_msg") char  msg_97_it[]="ALIM. LASTRA    ERRORE RULLI";
segment("seg_msg") char  msg_97_in[]="FEEDER PLATE    ROLLS ERROR";
segment("seg_msg") char  msg_97_sp[]="ALIMENTA PLACA  ERROR RODILLOS";
segment("seg_msg") char  msg_97_td[]="";
segment("seg_msg") char* msg_97[]={msg_97_it,msg_97_in,msg_97_sp,msg_97_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_98_it[]="ALIM. LASTRA    ASSENZA LASTRA";
segment("seg_msg") char  msg_98_in[]="FEEDER PLATE    NO PLATE";
segment("seg_msg") char  msg_98_sp[]="ALIMENTA PLACA  NO PLACA";
segment("seg_msg") char  msg_98_td[]="";
segment("seg_msg") char* msg_98[]={msg_98_it,msg_98_in,msg_98_sp,msg_98_td};

//					     			  1234567890123456
segment("seg_msg") char  msg_99_it[]="APRIRE LE PORTE";
segment("seg_msg") char  msg_99_in[]="";
segment("seg_msg") char  msg_99_sp[]="";
segment("seg_msg") char  msg_99_td[]="";
segment("seg_msg") char* msg_99[]={msg_99_it,msg_99_in,msg_99_sp,msg_99_td};
//					     			   1234567890123456
segment("seg_msg") char  msg_100_it[]="CHIUDERE        LE PORTE";
segment("seg_msg") char  msg_100_in[]="";
segment("seg_msg") char  msg_100_sp[]="";
segment("seg_msg") char  msg_100_td[]="";
segment("seg_msg") char* msg_100[]={msg_100_it,msg_100_in,msg_100_sp,msg_100_td};

//					     	 		   1234567890123456
segment("seg_msg") char  msg_101_it[]="PREMERE START";
segment("seg_msg") char  msg_101_in[]="";
segment("seg_msg") char  msg_101_sp[]="";
segment("seg_msg") char  msg_101_td[]="";
segment("seg_msg") char* msg_101[]={msg_101_it,msg_101_in,msg_101_sp,msg_101_td};
//					     	 		   1234567890123456
segment("seg_msg") char  msg_102_it[]="VERIFICARE LA   CHIUSURA PORTE";
segment("seg_msg") char  msg_102_in[]="";
segment("seg_msg") char  msg_102_sp[]="";
segment("seg_msg") char  msg_102_td[]="";
segment("seg_msg") char* msg_102[]={msg_102_it,msg_102_in,msg_102_sp,msg_102_td};
//					     	 		   1234567890123456
segment("seg_msg") char  msg_103_it[]="PROBLEMI AL     CARICATORE";
segment("seg_msg") char  msg_103_in[]="";
segment("seg_msg") char  msg_103_sp[]="";
segment("seg_msg") char  msg_103_td[]="";
segment("seg_msg") char* msg_103[]={msg_103_it,msg_103_in,msg_103_sp,msg_103_td};

//					     	 		   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_104_it[]="ATTENZIONE PUNTIFUORI MAPPATURA";
segment("seg_msg") char  msg_104_in[]="ATTENTION POINTSOUT OF MAPPING";
segment("seg_msg") char  msg_104_sp[]="CUIDADO, PUNTOS FUERA DE MAPEO";
segment("seg_msg") char  msg_104_td[]="";
segment("seg_msg") char* msg_104[]={msg_104_it,msg_104_in,msg_104_sp,msg_104_td};

//					     	 		   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_105_it[]="PUNTI MAPPATURA ECCESSIVI";
segment("seg_msg") char  msg_105_in[]="EXCESSIVE MAPPING POINTS";
segment("seg_msg") char  msg_105_sp[]="PUNTOS EXCESIVOS DE MAPEO";
segment("seg_msg") char  msg_105_td[]="";
segment("seg_msg") char* msg_105[]={msg_105_it,msg_105_in,msg_105_sp,msg_105_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_106_it[]="STOP DA TIMEOUT PAUSA";
segment("seg_msg") char  msg_106_in[]="STOP BY PAUSE   TIMEOUT";
segment("seg_msg") char  msg_106_sp[]="";
segment("seg_msg") char  msg_106_td[]="";
segment("seg_msg") char* msg_106[]={msg_106_it,msg_106_in,msg_106_sp,msg_106_td};

//msg_problemi_probe3d
MSG(msg_107,
//123456789ABCDEF0123456789ABCDEF
"ERRORE COMUNIC. TASTATORE 3D",
"3D PROBE COMM.  ERROR",
"ERRORE COMUNIC. TASTATORE 3D");

//msg_integrita_probe3d
MSG(msg_108,
//123456789ABCDEF0123456789ABCDEF
"PROBE3D PERICOLOINTEGRITA'",
"INTEGRITY HAZARDPROBE3D",
"PROBE3D PERICOLOINTEGRITA'");


//				       12345678901234561234567890123456
segment("seg_msg") char  msg_109_it[]="PERICOLO INTEGRITA' CALIBRO";
segment("seg_msg") char  msg_109_in[]="DANGER INTEGRITY    LINEAR CAGE";
segment("seg_msg") char  msg_109_sp[]="PELIGRO INTEGRIDAD  GAUGE";
segment("seg_msg") char  msg_109_td[]="";
segment("seg_msg") char* msg_109[]={msg_109_it,msg_109_in,msg_109_sp,msg_109_td};

//				       				   12345678901234561234567890123456
segment("seg_msg") char  msg_110_it[]="ALLARME ROBOT";
segment("seg_msg") char  msg_110_in[]="ROBOT ALARM";
segment("seg_msg") char  msg_110_sp[]="";
segment("seg_msg") char  msg_110_td[]="";
segment("seg_msg") char* msg_110[]={msg_110_it,msg_110_in,msg_110_sp,msg_110_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_111_it[]="ALLARME         CONTATTO PROBE";
segment("seg_msg") char  msg_111_in[]="PROBE CONTACT   ALARM";
segment("seg_msg") char  msg_111_sp[]="PROBE CONTACT   ALARM";
segment("seg_msg") char  msg_111_td[]="";
segment("seg_msg") char* msg_111[]={msg_111_it,msg_111_in,msg_111_sp,msg_111_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_112_it[]="VERIFICARE UTEN.T1 T2 T3       ";
segment("seg_msg") char  msg_112_in[]="CHECK TOOL      T1 T2 T3       ";
segment("seg_msg") char  msg_112_sp[]="CHECK TOOL      T1 T2 T3       ";
segment("seg_msg") char  msg_112_td[]="";
segment("seg_msg") char* msg_112[]={msg_112_it,msg_112_in,msg_112_sp,msg_112_td};

//									  12345678901234561234567890123456
segment("seg_msg") char  msg_113_it[]="VERIFICARE      DATI MAPPATURA";
segment("seg_msg") char  msg_113_in[]="CHECK DATA MAPPING";
segment("seg_msg") char  msg_113_sp[]="COMPROBAR DATOS DE MAPEO";
segment("seg_msg") char  msg_113_td[]="";
segment("seg_msg") char* msg_113[]={msg_113_it,msg_113_in,msg_113_sp,msg_113_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_114_it[]="TIMEOUT         NON DEFINITO";
segment("seg_msg") char  msg_114_in[]="TIMEOUT         NOT DEFINED";
segment("seg_msg") char  msg_114_sp[]="TIMEOUT         NO DEFINIDO";
segment("seg_msg") char  msg_114_td[]="";
segment("seg_msg") char* msg_114[]={msg_114_it,msg_114_in,msg_114_sp,msg_114_td};

//				       12345678901234561234567890123456
segment("seg_msg") char  msg_115_it[]="PROG. RESIDENTE CORROTTO";
segment("seg_msg") char  msg_115_in[]="RESIDENT PROG:  CORRUPTED";
segment("seg_msg") char  msg_115_sp[]="PROG. RESIDENTE CORROMPIDO";
segment("seg_msg") char  msg_115_td[]="";
segment("seg_msg") char* msg_115[]={msg_115_it,msg_115_in,msg_115_sp,msg_115_td};

segment("seg_msg") char  msg_116_it[]="POSIZIONE TRS   ERRATA";
segment("seg_msg") char  msg_116_in[]="WRONG TRS POSITION";
segment("seg_msg") char  msg_116_sp[]="POS TRS INVÁLIDA";
segment("seg_msg") char  msg_116_td[]="";
segment("seg_msg") char* msg_116[]={msg_116_it,msg_116_in,msg_116_sp,msg_116_td};
//									  12345678901234561234567890123456
segment("seg_msg") char  msg_117_it[]="ALLARME         PNEUMATICA LAMA";
segment("seg_msg") char  msg_117_in[]="BLADE PNEUMATIC ALARM";
segment("seg_msg") char  msg_117_sp[]="ALARMA NEUMÁTICALAMA";
segment("seg_msg") char  msg_117_td[]="";
segment("seg_msg") char* msg_117[]={msg_117_it,msg_117_in,msg_117_sp,msg_117_td};
//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_118_it[]="ERRORE SEQUENZA SOTTOPROGRAMMA";
segment("seg_msg") char  msg_118_in[]="SUBPROGRAM      SEQUENCE ERROR";
segment("seg_msg") char  msg_118_sp[]="";
segment("seg_msg") char  msg_118_td[]="";
segment("seg_msg") char* msg_118[]={msg_118_it,msg_118_in,msg_118_sp,msg_118_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_119_it[]="ALLARME RICERCA ZERO ENCODER";
segment("seg_msg") char  msg_119_in[]="ALARM ENCODER   ZERO SEARCH";
segment("seg_msg") char  msg_119_sp[]="";
segment("seg_msg") char  msg_119_td[]="";
segment("seg_msg") char* msg_119[]={msg_119_it,msg_119_in,msg_119_sp,msg_119_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_120_it[]="VELOCITA ASSE C OLTRE LIMITE";
segment("seg_msg") char  msg_120_in[]="C AXIS SPEED    OVER LIMIT";
segment("seg_msg") char  msg_120_sp[]="";
segment("seg_msg") char  msg_120_td[]="";
segment("seg_msg") char* msg_120[]={msg_120_it,msg_120_in,msg_120_sp,msg_120_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_121_it[]="ALLARME RECUPEROPOSIZIONE";
segment("seg_msg") char  msg_121_in[]="POSITION RECOVERALARM";
segment("seg_msg") char  msg_121_sp[]="";
segment("seg_msg") char  msg_121_td[]="";
segment("seg_msg") char* msg_121[]={msg_121_it,msg_121_in,msg_121_sp,msg_121_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_122_it[]="ERRORE: TIMEOUT ACCESSORIO M200";
segment("seg_msg") char  msg_122_in[]="ERROR: TIMEOUT  M200 DEVICE";
segment("seg_msg") char  msg_122_sp[]="";
segment("seg_msg") char  msg_122_td[]="";
segment("seg_msg") char* msg_122[]={msg_122_it,msg_122_in,msg_122_sp,msg_122_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_123_it[]="ERRORE REFERENCENON VALIDO      ";
segment("seg_msg") char  msg_123_in[]="ERROR INVALID   REFERENCE       ";
segment("seg_msg") char  msg_123_sp[]="ERROR INVALID   REFERENCE       ";
segment("seg_msg") char  msg_123_td[]="";
segment("seg_msg") char* msg_123[]={msg_123_it,msg_123_in,msg_123_sp,msg_123_td};


//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_124_it[]="ALLARME ACS M200";
segment("seg_msg") char  msg_124_in[]="ALARM ACS M200";
segment("seg_msg") char  msg_124_sp[]="";
segment("seg_msg") char  msg_124_td[]="";
segment("seg_msg") char* msg_124[]={msg_124_it,msg_124_in,msg_124_sp,msg_124_td};


//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_125_it[]="ERRORE: FINE    MATRICE";
segment("seg_msg") char  msg_125_in[]="ERROR: END OF   MATRIX";
segment("seg_msg") char  msg_125_sp[]="";
segment("seg_msg") char  msg_125_td[]="";
segment("seg_msg") char* msg_125[]={msg_125_it,msg_125_in,msg_125_sp,msg_125_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_126_it[]="ERRORE GENERICO PROGRAMMABILE....";
segment("seg_msg") char  msg_126_in[]="GENERIC PROGRAMMABLE ERROR.......";
segment("seg_msg") char  msg_126_sp[]="GENERIC PROGRAMMABLE ERROR.......";
segment("seg_msg") char  msg_126_td[]="GENERIC PROGRAMMABLE ERROR.......";
segment("seg_msg") char* msg_126[]={msg_126_it,msg_126_in,msg_126_sp,msg_126_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_127_it[]="CARICARE UTENS. SONDA T7        ";
segment("seg_msg") char  msg_127_in[]="LOAD PROBE TOOL T7              ";
segment("seg_msg") char  msg_127_sp[]="LOAD PROBE TOOL T7              ";
segment("seg_msg") char  msg_127_td[]="";
segment("seg_msg") char* msg_127[]={msg_127_it,msg_127_in,msg_127_sp,msg_127_td};

//									   12345678901234561234567890123456
segment("seg_msg") char  msg_128_it[]="ALLARME BATTERIASENSORE IR";
segment("seg_msg") char  msg_128_in[]="";
segment("seg_msg") char  msg_128_sp[]="";
segment("seg_msg") char  msg_128_td[]="";
segment("seg_msg") char* msg_128[]={msg_128_it,msg_128_in,msg_128_sp,msg_128_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_129_it[]="PROCEDURA ISO   NON DEFINITA";
segment("seg_msg") char  msg_129_in[]="ISO PROCEDURE   NOT DEFINED";
segment("seg_msg") char  msg_129_sp[]="";
segment("seg_msg") char  msg_129_td[]="";
segment("seg_msg") char* msg_129[]={msg_129_it,msg_129_in,msg_129_sp,msg_129_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_130_it[]="TIMEOUT PROCESSOAVVITATURA      ";
segment("seg_msg") char  msg_130_in[]="SCREWING PROCESSTIMEOUT         ";
segment("seg_msg") char  msg_130_sp[]="";
segment("seg_msg") char  msg_130_td[]="";
segment("seg_msg") char* msg_130[]={msg_130_it,msg_130_in,msg_130_sp,msg_130_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_131_it[]="FILE NON TROVATO";
segment("seg_msg") char  msg_131_in[]="FILE NOT FOUND  ";
segment("seg_msg") char  msg_131_sp[]="FILE NOT FOUND  ";
segment("seg_msg") char  msg_131_td[]="";
segment("seg_msg") char* msg_131[]={msg_131_it,msg_131_in,msg_131_sp,msg_131_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_132_it[]="FINE MATRICE    INDICE AZZERATO";
segment("seg_msg") char  msg_132_in[]="MATRIX END      INDEX ZEROED";
segment("seg_msg") char  msg_132_sp[]="MATRIX END      INDEX ZEROED";
segment("seg_msg") char  msg_132_td[]="";
segment("seg_msg") char* msg_132[]={msg_132_it,msg_132_in,msg_132_sp,msg_132_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_133_it[]="POS NON DEFINITARIGA %d";
segment("seg_msg") char  msg_133_in[]="POS NOT DEFINEDROW %d";
segment("seg_msg") char  msg_133_sp[]="POS NON DEFINITARIGA %d";
segment("seg_msg") char  msg_133_td[]="";
segment("seg_msg") char* msg_133[]={msg_133_it,msg_133_in,msg_133_sp,msg_133_td};

//				      				  1234567890123456
segment("seg_msg") char  msg_134_it[]="ERR RILEVAMENTO CILINDRO";
segment("seg_msg") char  msg_134_in[]="ERROR DETECTION CYLINDER";
segment("seg_msg") char  msg_134_sp[]="ERROR DETECCIÓN CILINDRO";
segment("seg_msg") char  msg_134_td[]="";
segment("seg_msg") char* msg_134[]={msg_134_it,msg_134_in,msg_134_sp,msg_134_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_135_it[]="ERRORE TIMEOUT  OPERAZIONE";
segment("seg_msg") char  msg_135_in[]="OPERATION ERROR TIMEOUT";
segment("seg_msg") char  msg_135_sp[]="ERRORE TIMEOUT  OPERAZIONE";
segment("seg_msg") char  msg_135_td[]="";
segment("seg_msg") char* msg_135[]={msg_135_it,msg_135_in,msg_135_sp,msg_135_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_136_it[]="ERRORE          ESCUZIONE ISO";
segment("seg_msg") char  msg_136_in[]="ERROR EXEC ISO";
segment("seg_msg") char  msg_136_sp[]="ERROR EXEC ISO";
segment("seg_msg") char  msg_136_td[]="";
segment("seg_msg") char* msg_136[]={msg_136_it,msg_136_in,msg_136_sp,msg_136_td};

//msg_cmd_iso_sconosciuto			   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_137_it[]="CMD SCONOSCIUTO RIGA %d";
segment("seg_msg") char  msg_137_in[]="UNKNOWN COMMAND ROW %d";
segment("seg_msg") char  msg_137_sp[]="CMD SCONOSCIUTO RIGA %d";
segment("seg_msg") char  msg_137_td[]="";
segment("seg_msg") char* msg_137[]={msg_137_it,msg_137_in,msg_137_sp,msg_137_td};

//									   0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  msg_138_it[]="VERIFICA FALLITARIGA %d";
segment("seg_msg") char  msg_138_in[]="CHECK FAILED    ROW %d";
segment("seg_msg") char  msg_138_sp[]="CHECK FAILED    RIGA %d";
segment("seg_msg") char  msg_138_td[]="";
segment("seg_msg") char* msg_138[]={msg_138_it,msg_138_in,msg_138_sp,msg_138_td};


//msg_errore_sottoprogramma_format
MSG(msg_139,
//123456789ABCDEF0123456789ABCDEF
"ERRORE SOTTOPROG                ",
"SUBPROGRAM ERROR                ",
"SUBPROGRAM ERROR                ");

//msg_uninitialized_subp
MSG(msg_140,	
//123456789ABCDEF0123456789ABCDEF
"SUBPROG 9000 NONINIZIALIZZATO",
"SUBPROG 9000 NOTINITIALIZED",
"SUBPROG 9000 NOTINITIALIZED");


//msg_errore_contatto_imprevisto
MSG(msg_141,	
//123456789ABCDEF0123456789ABCDEF
"ERRORE: CONTATTO PRIMA DI INIZIO RICERCA",
"ERROR: PROBE TOUCHED BEFORE THE START OF SEARCH",
"ERROR: PROBE TOUCHED BEFORE THE START OF SEARCH");

//msg_scalatura_non_possible
MSG(msg_142,	
//123456789ABCDEF0123456789ABCDEF
"G2/G3 NON SUPPORTATO CON SCALATURA",
"G2/G3 NOT SUPPORTED WITH SCALING FUNCTION",
"G2/G3 NOT SUPPORTED WITH SCALING FUNCTION");


//msg_errore_stato_mandrino
MSG(msg_143,	
//123456789ABCDEF0123456789ABCDEF
"ALLARME STATO   MANDRINO",
"SPINDLE STATUS  ALARM",
"ALLARME STATO   MANDRINO");

//msg_errore_timeout_movimento
MSG(msg_144,
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ATTESA  MOVIMENTO       ",
"WAIT MOVEMENT   TIMEOUT         ",
"WAIT MOVEMENT   TIMEOUT         ");


//msg_agg_fw_annullato
MSG(msg_145,	
//123456789ABCDEF0123456789ABCDEF
"AGGIORNAMENTO FWINTERROTTO		 ",
"FW UPDATE       CANCELED        ",
"FW UPDATE       CANCELED        ");

//msg_alm_lama
MSG(msg_146,	
//123456789ABCDEF0123456789ABCDEF
"ALLARME AZIONAM.LAMA",
"BLADE DRIVE     ALARM",
"ALLARME AZIONAM.LAMA");


//msg_alm_timeout_carico
MSG(msg_147,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ATTESA  CARICO          ",
"LOAD TIME       EXCEEDED        ",
"LOAD TIME       EXCEEDED        ");

//msg_non_implementato
MSG(msg_148,	
//123456789ABCDEF0123456789ABCDEF
"FUNZIONE NON    IMPLEMENTATA    ",
"FUNCTION NOT    IMPLEMENTED     ",
"FUNCTION NOT    IMPLEMENTED     ");


//msg_errore_dimensione_flash
MSG(msg_149,	
//123456789ABCDEF0123456789ABCDEF
"ERRORE DIM FLASHAGG. INTERROTTO",
"FLASH SIZE ERRORUPDATE ABORTED ",
"FLASH SIZE ERRORUPDATE ABORTED ");

//msg_allarme_pneumatica_probe
MSG(msg_150,
//123456789ABCDEF0123456789ABCDEF
"ALLARME PNEUMAT.TASTATORE",
"PROBE PNEUMATIC ALARM",
"ALLARME PNEUMAT.TASTATORE");

//msg_mancato_contatto
MSG(msg_151,	
//123456789ABCDEF0123456789ABCDEF
"MANCATO CONTATTOOPER. INTERROTTA",
"MISSING CONTACT OP. INTERRUPTED ",
"MISSING CONTACT OP. INTERRUPTED ");

//msg_errore_calcolo_centro
MSG(msg_152,	
//123456789ABCDEF0123456789ABCDEF
"ERRORE CALCOLO  CENTRO",
"CENTER CALCULAT.ERROR",
"ERRORE CALCOLO  CENTRO");

//msg_errore_distanza_zero_encoder
MSG(msg_153,	
//123456789ABCDEF0123456789ABCDEF
"ASSE X RILEVATA VARIAZIONE ZERO ENCODER",
"AXIS X DETECTED ZERO ENCODER VARIATION",
"AXIS X DETECTED ZERO ENCODER VARIATION");

//msg_errore_timeout_chiusura_porta
MSG(msg_154,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ATTESA  CHIUSURA PORTA",
"WAIT DOOR CLOSEDTIMEOUT",
"WAIT DOOR CLOSEDTIMEOUT");

//msg_errore_timeout_apertura_porta
MSG(msg_155,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ATTESA  APERTURA PORTA",
"WAIT DOOR OPEN  TIMEOUT",
"WAIT DOOR OPEN  TIMEOUT");

//msg_cmd_non_supportato_tastatura
MSG(msg_156,	
//123456789ABCDEF0123456789ABCDEF
"NON SUPPORTATO  CON TASTATURA",
"NOT SUPPORTED   WITH PROBING",
"NOT SUPPORTED   WITH PROBING");

//msg_alm_collision
MSG(msg_157,	
//123456789ABCDEF0123456789ABCDEF
"COLLISIONE      BLOCCO n.       ",
"COLLISION       BLOCK  n.       ",
"COLLISION       BLOCK  n.       ");

//msg_asse_non_presente
MSG(msg_158,
//123456789ABCDEF0123456789ABCDEF
"%c NON PRESENTE  RIGA %d         ",
"%c NOT PRESENT   LINE %d         ",
"%c NOT PRESENT   LINE %d         ");

//msg_errore_timeout_allarme_azionamenti
MSG(msg_159,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ALLARME AZIONAMENTI",
"DRIVERS ALARM   RECOVER TIMEOUT",
"DRIVERS ALARM   RECOVER TIMEOUT");

//msg_errore_timeout_emergenza
MSG(msg_160,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ALLARME EMERGENZA",
"EMERGENCY ALARM RECOVER TIMEOUT",
"EMERGENCY ALARM RECOVER TIMEOUT");

//msg_errore_timeout_inerziali
MSG(msg_161,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ALLARME CONDIZ INERZIALE",
"INERTIALS ALARM RECOVER TIMEOUT ",
"INERTIALS ALARM RECOVER TIMEOUT ");

//msg_errore_timeout_inverter
MSG(msg_162,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ALLARME INVERTER",
"INVERTER ALARM  RECOVER TIMEOUT",
"INVERTER ALARM  RECOVER TIMEOUT");

//msg_errore_timeout_carico
MSG(msg_163,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ATTESA  CARICO",
"WAIT LOAD       TIMEOUT",
"WAIT LOAD       TIMEOUT");

//msg_errore_timeout_start
MSG(msg_164,	
//123456789ABCDEF0123456789ABCDEF
"TIMEOUT ATTESA  PULSANTE START",
"WAIT START      BUTTON TIMEOUT",
"WAIT START      BUTTON TIMEOUT");

//msg_alm_collision_check
MSG(msg_165,	
//123456789ABCDEF0123456789ABCDEF
"CMD ANNULLATO DACHECK COLLISIONE",
"CMD CANCELED BY COLLISION CHECK",
"CMD CANCELED BY COLLISION CHECK");

//msg_nessun_asse
MSG(msg_166,
//123456789ABCDEF0123456789ABCDEF
"NESSUN ASSE     ABILITATO",
"THERE ARE NO    AXES ENABLED",
"THERE ARE NO    AXES ENABLED");


//msg_errore_area_flash
MSG(msg_167,	
//123456789ABCDEF0123456789ABCDEF
"ERRORE AREA FLASH NON VALIDA - OPERAZIONE INTERROTTA",
"INVALID FLASH AREA - OPERATION ABORTED",
"INVALID FLASH AREA - OPERATION ABORTED");

//msg_errore_flash_bloccata
MSG(msg_168,
//123456789ABCDEF0123456789ABCDEF
"FLASH RIMAPPATA RIAVVIARE IL CN!",
"FLASH REMAPPED  RESTART THE NC!",
"FLASH REMAPPED  RESTART THE NC!");


segment("seg_msg") char** msg_testi[] = {msg_01,msg_02,msg_03,msg_04,msg_05,msg_06,msg_07,msg_08,msg_09,msg_10,
										 msg_11,msg_12,msg_13,msg_14,msg_15,msg_16,msg_17,msg_18,msg_19,msg_20,
										 msg_21,msg_22,msg_23,msg_24,msg_25,msg_26,msg_27,msg_28,msg_29,msg_30,
										 msg_31,msg_32,msg_33,msg_34,msg_35,msg_36,msg_37,msg_38,msg_39,msg_40,
										 msg_41,msg_42,msg_43,msg_44,msg_45,msg_46,msg_47,msg_48,msg_49,msg_50,
										 msg_51,msg_52,msg_53,msg_54,msg_55,msg_56,msg_57,msg_58,msg_59,msg_60,
										 msg_61,msg_62,msg_63,msg_64,msg_65,msg_66,msg_67,msg_68,msg_69,msg_70,
										 msg_71,msg_72,msg_73,msg_74,msg_75,msg_76,msg_77,msg_78,msg_79,msg_80,
										 msg_81,msg_82,msg_83,msg_84,msg_85,msg_86,msg_87,msg_88,msg_89,msg_90,
										 msg_91,msg_92,msg_93,msg_94,msg_95,msg_96,msg_97,msg_98,msg_99,msg_100,
										 msg_101,msg_102,msg_103,msg_104,msg_105,msg_106,msg_107,msg_108,msg_109,
										 msg_110,msg_111,msg_112,msg_113,msg_114,msg_115,msg_116,msg_117,msg_118,
										 msg_119,msg_120,msg_121,msg_122,msg_123,msg_124,msg_125,msg_126,msg_127,
										 msg_128,msg_129,msg_130,msg_131,msg_132,msg_133,msg_134,msg_135,msg_136,
										 msg_137,msg_138,msg_139,msg_140,msg_141,msg_142,msg_143,msg_144,msg_145,
										 msg_146,msg_147,msg_148,msg_149,msg_150,msg_151,msg_152,msg_153,msg_154,
										 msg_155,msg_156,msg_157,msg_158,msg_159,msg_160,msg_161,msg_162,msg_163,
										 msg_164,msg_165,msg_166,msg_167,msg_168};

// eof
