//
// MESSAGGI DI MENU
//

//									    0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  txt_home_it[]="HOMING REQUEST? CONFERMARE CON E";
segment("seg_msg") char  txt_home_in[]="HOMING REQUEST? CONFIRM WITH E";
segment("seg_msg") char  txt_home_sp[]="HOMING REQUEST? CONFERMARE CON E";
segment("seg_msg") char  txt_home_td[]="";
segment("seg_msg") char* txt_home[]={txt_home_it,txt_home_in,txt_home_sp,txt_home_td};

//Seconda riga WARM-UP
segment("seg_msg") char  testo_warmup_it[]="fine ciclo      ";
segment("seg_msg") char  testo_warmup_in[]="to end          ";
segment("seg_msg") char  testo_warmup_sp[]="al final        ";
segment("seg_msg") char  testo_warmup_te[]="                ";
segment("seg_msg") char* testo_warmup[]={testo_warmup_it,testo_warmup_in,testo_warmup_sp,testo_warmup_te};

//									         0123456789ABCDEF0123456789ABCDEF
segment("seg_msg") char  txt_messaggio_it[]="CUSTOM MESSAGE CUSTOM MESSAGE CU";
segment("seg_msg") char  txt_messaggio_in[]="CUSTOM MESSAGE CUSTOM MESSAGE CU";
segment("seg_msg") char  txt_messaggio_sp[]="CUSTOM MESSAGE CUSTOM MESSAGE CU";
segment("seg_msg") char  txt_messaggio_td[]="CUSTOM MESSAGE CUSTOM MESSAGE CU";
segment("seg_msg") char* txt_messaggio[]={txt_messaggio_it,txt_messaggio_in,txt_messaggio_sp,txt_messaggio_td};

segment("seg_msg") char  m00_testo_01_it[]="PARAMETRI";
segment("seg_msg") char  m00_testo_01_in[]="SETTINGS";
segment("seg_msg") char  m00_testo_01_sp[]="PARAMETROS";
segment("seg_msg") char  m00_testo_01_te[]="";
segment("seg_msg") char* m00_testo_01[]={m00_testo_01_it,m00_testo_01_in,m00_testo_01_sp,m00_testo_01_te};

segment("seg_msg") char  m00_testo_02_it[]="SALVA PARAMETRI";
segment("seg_msg") char  m00_testo_02_in[]="SAVE SETTINGS";
segment("seg_msg") char  m00_testo_02_sp[]="GUARDA PARAMET.";
segment("seg_msg") char  m00_testo_02_te[]="";
segment("seg_msg") char* m00_testo_02[]={m00_testo_02_it,m00_testo_02_in,m00_testo_02_sp,m00_testo_02_te};

segment("seg_msg") char  m00_testo_03_it[]="LEGGE PARAMETRI";
segment("seg_msg") char  m00_testo_03_in[]="RESTORE SETTINGS";
segment("seg_msg") char  m00_testo_03_sp[]="LEE PARAMETROS";
segment("seg_msg") char  m00_testo_03_te[]="";
segment("seg_msg") char* m00_testo_03[]={m00_testo_03_it,m00_testo_03_in,m00_testo_03_sp,m00_testo_03_te};

segment("seg_msg") char  m00_testo_04_it[]="";
segment("seg_msg") char  m00_testo_04_in[]="";
segment("seg_msg") char  m00_testo_04_sp[]="";
segment("seg_msg") char  m00_testo_04_te[]="";
segment("seg_msg") char* m00_testo_04[]={m00_testo_04_it,m00_testo_04_in,m00_testo_04_sp,m00_testo_04_te};

segment("seg_msg") char  m00_testo_05_it[]="";
segment("seg_msg") char  m00_testo_05_in[]="";
segment("seg_msg") char  m00_testo_05_sp[]="";
segment("seg_msg") char  m00_testo_05_te[]="";
segment("seg_msg") char* m00_testo_05[]={m00_testo_05_it,m00_testo_05_in,m00_testo_05_sp,m00_testo_05_te};
//											12345678901234567890
segment("seg_msg") char  m00_testo_06_it[]="ASSI IN HOME";
segment("seg_msg") char  m00_testo_06_in[]="AXES TO HOME POS";
segment("seg_msg") char  m00_testo_06_sp[]="EJES A CERO";
segment("seg_msg") char  m00_testo_06_te[]="";
segment("seg_msg") char* m00_testo_06[]={m00_testo_06_it,m00_testo_06_in,m00_testo_06_sp,m00_testo_06_te};

// menu principale			                12345678901234567890
segment("seg_msg") char  m00_testo_07_it[]="";
segment("seg_msg") char  m00_testo_07_in[]="";
segment("seg_msg") char  m00_testo_07_sp[]="";
segment("seg_msg") char  m00_testo_07_te[]="";
segment("seg_msg") char* m00_testo_07[]={m00_testo_07_it,m00_testo_07_in,m00_testo_07_sp,m00_testo_07_te};


// --- menu JOG	--------------------------------------------------


segment("seg_msg") char  m01_testo_01_it[]="POS.INIZIALE XY";
segment("seg_msg") char  m01_testo_01_in[]="XY INITIAL POSITION";
segment("seg_msg") char  m01_testo_01_sp[]="EJES A CERO";
segment("seg_msg") char  m01_testo_01_te[]="";
segment("seg_msg") char* m01_testo_01[]={m01_testo_01_it,m01_testo_01_in,m01_testo_01_sp,m01_testo_01_te};

segment("seg_msg") char  m01_testo_02_it[]="CALCOLO H";
segment("seg_msg") char  m01_testo_02_in[]="H CALCULATION";
segment("seg_msg") char  m01_testo_02_sp[]="CALCULO H";
segment("seg_msg") char  m01_testo_02_te[]="";
segment("seg_msg") char* m01_testo_02[]={m01_testo_02_it,m01_testo_02_in,m01_testo_02_sp,m01_testo_02_te};

segment("seg_msg") char  m01_testo_03_it[]="MORSA PNEUMATICAn.1 (M70/M71)";
segment("seg_msg") char  m01_testo_03_in[]="PNEUMATIC VISE  n.1 (M70/M71)";
segment("seg_msg") char  m01_testo_03_sp[]="MORDAZA NEUMATICA n.1 (M70/M71)";
segment("seg_msg") char  m01_testo_03_te[]="";
segment("seg_msg") char* m01_testo_03[]={m01_testo_03_it,m01_testo_03_in,m01_testo_03_sp,m01_testo_03_te};
// menu principale			                12345678901234561234567890123456
segment("seg_msg") char  m01_testo_04_it[]="MORSA PNEUMATICAn.2 (M80/M81)";
segment("seg_msg") char  m01_testo_04_in[]="PNEUMATIC VISE  n.2 (M80/M81)";
segment("seg_msg") char  m01_testo_04_sp[]="MORDAZA NEUMATICA n.2 (M80/M81)";
segment("seg_msg") char  m01_testo_04_te[]="";
segment("seg_msg") char* m01_testo_04[]={m01_testo_04_it,m01_testo_04_in,m01_testo_04_sp,m01_testo_04_te};

segment("seg_msg") char  m01_testo_05_it[]="MORSA PNEUMATICAn.3 (M60/M61)";
segment("seg_msg") char  m01_testo_05_in[]="PNEUMATIC VISE  n.3 (M60/M61)";
segment("seg_msg") char  m01_testo_05_sp[]="MORDAZA NEUMATICA n.3 (M60/M61)";
segment("seg_msg") char  m01_testo_05_te[]="";
segment("seg_msg") char* m01_testo_05[]={m01_testo_05_it,m01_testo_05_in,m01_testo_05_sp,m01_testo_05_te};

segment("seg_msg") char  m01_testo_06_it[]="ROTAZIONE TAVOLA";
segment("seg_msg") char  m01_testo_06_in[]="TABLE ROTATION";
segment("seg_msg") char  m01_testo_06_sp[]="ROTACION MESA";
segment("seg_msg") char  m01_testo_06_te[]="";
segment("seg_msg") char* m01_testo_06[]={m01_testo_06_it,m01_testo_06_in,m01_testo_06_sp,m01_testo_06_te};

segment("seg_msg") char  m01_testo_07_it[]="ALLINEA TAVOLA";
segment("seg_msg") char  m01_testo_07_in[]="TABLE ALIGN";
segment("seg_msg") char  m01_testo_07_sp[]="ALINEA MESA";
segment("seg_msg") char  m01_testo_07_te[]="";
segment("seg_msg") char* m01_testo_07[]={m01_testo_07_it,m01_testo_07_in,m01_testo_07_sp,m01_testo_07_te};

segment("seg_msg") char  m01_testo_08_it[]="";
segment("seg_msg") char  m01_testo_08_in[]="";
segment("seg_msg") char  m01_testo_08_sp[]="";
segment("seg_msg") char  m01_testo_08_te[]="";
segment("seg_msg") char* m01_testo_08[]={m01_testo_08_it,m01_testo_08_in,m01_testo_08_sp,m01_testo_08_te};

segment("seg_msg") char  m01_testo_09_it[]="DIAMANTATRICE   UP/DW";
segment("seg_msg") char  m01_testo_09_in[]="DIAMOND         UP/DW";
segment("seg_msg") char  m01_testo_09_sp[]="DIAMANTATRICE   UP/DW";
segment("seg_msg") char  m01_testo_09_te[]="";
segment("seg_msg") char* m01_testo_09[]={m01_testo_09_it,m01_testo_09_in,m01_testo_09_sp,m01_testo_09_te};

segment("seg_msg") char  m01_testo_10_it[]="DIAMANTATRICE   ON/OFF";
segment("seg_msg") char  m01_testo_10_in[]="DIAMOND         ON/OFF";
segment("seg_msg") char  m01_testo_10_sp[]="DIAMANTATRICE   ON/OFF";
segment("seg_msg") char  m01_testo_10_te[]="";
segment("seg_msg") char* m01_testo_10[]={m01_testo_10_it,m01_testo_10_in,m01_testo_10_sp,m01_testo_10_te};



//											1234567890123456
segment("seg_msg") char  m01_testo_11_it[]="SPRAY ARIA      ON/OFF";
segment("seg_msg") char  m01_testo_11_in[]="SPRAY AIR       ON/OFF";
segment("seg_msg") char  m01_testo_11_sp[]="SPRAY AIRE      ON/OFF";
segment("seg_msg") char  m01_testo_11_te[]="";
segment("seg_msg") char* m01_testo_11[]={m01_testo_11_it,m01_testo_11_in,m01_testo_11_sp,m01_testo_11_te};

segment("seg_msg") char  m01_testo_12_it[]="SPRAY LIQUIDO   ON/OFF";
segment("seg_msg") char  m01_testo_12_in[]="SPRAY LIQUID    ON/OFF";
segment("seg_msg") char  m01_testo_12_sp[]="SPRAY LIQUIDO   ON/OFF";
segment("seg_msg") char  m01_testo_12_te[]="";
segment("seg_msg") char* m01_testo_12[]={m01_testo_12_it,m01_testo_12_in,m01_testo_12_sp,m01_testo_12_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_111_it[]="SPRAY 1 ARIA    ON/OFF";
segment("seg_msg") char  m01_testo_111_in[]="AIR SPRAY 1     ON/OFF";
segment("seg_msg") char  m01_testo_111_sp[]="SPRAY 1 AIRE    ON/OFF";
segment("seg_msg") char  m01_testo_111_te[]="";
segment("seg_msg") char* m01_testo_111[]={m01_testo_111_it,m01_testo_111_in,m01_testo_111_sp,m01_testo_111_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_121_it[]="SPRAY 1 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_121_in[]="LIQUID SPRAY 1  ON/OFF";
segment("seg_msg") char  m01_testo_121_sp[]="SPRAY 1 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_121_te[]="";
segment("seg_msg") char* m01_testo_121[]={m01_testo_121_it,m01_testo_121_in,m01_testo_121_sp,m01_testo_121_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_112_it[]="SPRAY 2 ARIA    ON/OFF";
segment("seg_msg") char  m01_testo_112_in[]="AIR SPRAY 2     ON/OFF";
segment("seg_msg") char  m01_testo_112_sp[]="SPRAY 2 AIRE    ON/OFF";
segment("seg_msg") char  m01_testo_112_te[]="";
segment("seg_msg") char* m01_testo_112[]={m01_testo_112_it,m01_testo_112_in,m01_testo_112_sp,m01_testo_112_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_122_it[]="SPRAY 2 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_122_in[]="LIQUID SPRAY 2  ON/OFF";
segment("seg_msg") char  m01_testo_122_sp[]="SPRAY 2 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_122_te[]="";
segment("seg_msg") char* m01_testo_122[]={m01_testo_122_it,m01_testo_122_in,m01_testo_122_sp,m01_testo_122_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_113_it[]="SPRAY 3 ARIA    ON/OFF";
segment("seg_msg") char  m01_testo_113_in[]="AIR SPRAY 3     ON/OFF";
segment("seg_msg") char  m01_testo_113_sp[]="SPRAY 3 AIRE    ON/OFF";
segment("seg_msg") char  m01_testo_113_te[]="";
segment("seg_msg") char* m01_testo_113[]={m01_testo_113_it,m01_testo_113_in,m01_testo_113_sp,m01_testo_113_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_123_it[]="SPRAY 3 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_123_in[]="LIQUID SPRAY 3  ON/OFF";
segment("seg_msg") char  m01_testo_123_sp[]="SPRAY 3 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_123_te[]="";
segment("seg_msg") char* m01_testo_123[]={m01_testo_123_it,m01_testo_123_in,m01_testo_123_sp,m01_testo_123_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_114_it[]="SPRAY 4 ARIA    ON/OFF";
segment("seg_msg") char  m01_testo_114_in[]="AIR SPRAY 4     ON/OFF";
segment("seg_msg") char  m01_testo_114_sp[]="SPRAY 4 AIRE    ON/OFF";
segment("seg_msg") char  m01_testo_114_te[]="";
segment("seg_msg") char* m01_testo_114[]={m01_testo_114_it,m01_testo_114_in,m01_testo_114_sp,m01_testo_114_te};

//											 12345678901234567890
segment("seg_msg") char  m01_testo_124_it[]="SPRAY 4 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_124_in[]="LIQUID SPRAY 4  ON/OFF";
segment("seg_msg") char  m01_testo_124_sp[]="SPRAY 4 LIQUIDO ON/OFF";
segment("seg_msg") char  m01_testo_124_te[]="";
segment("seg_msg") char* m01_testo_124[]={m01_testo_124_it,m01_testo_124_in,m01_testo_124_sp,m01_testo_124_te};


segment("seg_msg") char  m01_testo_13_it[]="LAMA UP/DW";
segment("seg_msg") char  m01_testo_13_in[]="BLADE UP/DW";
segment("seg_msg") char  m01_testo_13_sp[]="HOJA UP/DW";
segment("seg_msg") char  m01_testo_13_te[]="";
segment("seg_msg") char* m01_testo_13[]={m01_testo_13_it,m01_testo_13_in,m01_testo_13_sp,m01_testo_13_te};

segment("seg_msg") char  m01_testo_14_it[]="LAMA ON/OFF";
segment("seg_msg") char  m01_testo_14_in[]="BLADE ON/OFF";
segment("seg_msg") char  m01_testo_14_sp[]="HOJA ON/OFF";
segment("seg_msg") char  m01_testo_14_te[]="";
segment("seg_msg") char* m01_testo_14[]={m01_testo_14_it,m01_testo_14_in,m01_testo_14_sp,m01_testo_14_te};
//											12345678901234567890
segment("seg_msg") char  m01_testo_15_it[]="SATINATRICE     UP/DW";
segment("seg_msg") char  m01_testo_15_in[]="BURNISHING      UP/DW";
segment("seg_msg") char  m01_testo_15_sp[]="SATINADORA      UP/DW";
segment("seg_msg") char  m01_testo_15_te[]="";
segment("seg_msg") char* m01_testo_15[]={m01_testo_15_it,m01_testo_15_in,m01_testo_15_sp,m01_testo_15_te};

segment("seg_msg") char  m01_testo_16_it[]="SATINATRICE     ON/OFF";
segment("seg_msg") char  m01_testo_16_in[]="BURNISHING      ON/OFF";
segment("seg_msg") char  m01_testo_16_sp[]="SATINADORA      ON/OFF";
segment("seg_msg") char  m01_testo_16_te[]="";
segment("seg_msg") char* m01_testo_16[]={m01_testo_16_it,m01_testo_16_in,m01_testo_16_sp,m01_testo_16_te};

segment("seg_msg") char  m01_testo_18_it[]="DIAMANTATRICE   T96";
segment("seg_msg") char  m01_testo_18_in[]="DIAMOND         T96";
segment("seg_msg") char  m01_testo_18_sp[]="DIAMANTATRICE   T96";
segment("seg_msg") char  m01_testo_18_te[]="";
segment("seg_msg") char* m01_testo_18[]={m01_testo_18_it,m01_testo_18_in,m01_testo_18_sp,m01_testo_18_te};

segment("seg_msg") char  m01_testo_19_it[]="DIAMANTATRICE   T97";
segment("seg_msg") char  m01_testo_19_in[]="DIAMOND         T97";
segment("seg_msg") char  m01_testo_19_sp[]="DIAMANTATRICE   T97";
segment("seg_msg") char  m01_testo_19_te[]="";
segment("seg_msg") char* m01_testo_19[]={m01_testo_19_it,m01_testo_19_in,m01_testo_19_sp,m01_testo_19_te};

segment("seg_msg") char  m01_testo_20_it[]="DIAMANTATRICE   T98";
segment("seg_msg") char  m01_testo_20_in[]="DIAMOND         T98";
segment("seg_msg") char  m01_testo_20_sp[]="DIAMANTATRICE   T98";
segment("seg_msg") char  m01_testo_20_te[]="";
segment("seg_msg") char* m01_testo_20[]={m01_testo_20_it,m01_testo_20_in,m01_testo_20_sp,m01_testo_20_te};
//											12345678901234567890

segment("seg_msg") char  m01_testo_21_it[]="FORCELLA UP/DW";
segment("seg_msg") char  m01_testo_21_in[]="FORK UP/DW";
segment("seg_msg") char  m01_testo_21_sp[]="TENEDOR UP/DW";
segment("seg_msg") char  m01_testo_21_te[]="";
segment("seg_msg") char* m01_testo_21[]={m01_testo_21_it,m01_testo_21_in,m01_testo_21_sp,m01_testo_21_te};

segment("seg_msg") char  m01_testo_22_it[]="IN USO";
segment("seg_msg") char  m01_testo_22_in[]="IN USE";
segment("seg_msg") char  m01_testo_22_sp[]="IN USO";
segment("seg_msg") char  m01_testo_22_te[]="";
segment("seg_msg") char* m01_testo_22[]={m01_testo_22_it,m01_testo_22_in,m01_testo_22_sp,m01_testo_22_te};

//													   1234567890ABCDEF1234567890ABCDEF
segment("seg_msg") char  testo_custom_tool_up_dw_it[]="UP/DW";
segment("seg_msg") char  testo_custom_tool_up_dw_in[]="UP/DW";
segment("seg_msg") char  testo_custom_tool_up_dw_sp[]="UP/DW";
segment("seg_msg") char  testo_custom_tool_up_dw_te[]="";
segment("seg_msg") char* testo_custom_tool_up_dw[]={testo_custom_tool_up_dw_it,testo_custom_tool_up_dw_in,testo_custom_tool_up_dw_sp,testo_custom_tool_up_dw_te};

//													   1234567890ABCDEF1234567890ABCDEF
segment("seg_msg") char  testo_custom_tool_on_off_it[]="ON/OFF";
segment("seg_msg") char  testo_custom_tool_on_off_in[]="ON/OFF";
segment("seg_msg") char  testo_custom_tool_on_off_sp[]="ON/OFF";
segment("seg_msg") char  testo_custom_tool_on_off_te[]="";
segment("seg_msg") char* testo_custom_tool_on_off[]={testo_custom_tool_on_off_it,testo_custom_tool_on_off_in,testo_custom_tool_on_off_sp,testo_custom_tool_on_off_te};

//													   1234567890ABCDEF1234567890ABCDEF
segment("seg_msg") char  testo_custom_tool_preset_it[]="PRESET";
segment("seg_msg") char  testo_custom_tool_preset_in[]="PRESET";
segment("seg_msg") char  testo_custom_tool_preset_sp[]="PRESET";
segment("seg_msg") char  testo_custom_tool_preset_te[]="";
segment("seg_msg") char* testo_custom_tool_preset[]={testo_custom_tool_preset_it,testo_custom_tool_preset_in,testo_custom_tool_preset_sp,testo_custom_tool_preset_te};

segment("seg_msg") char  testo_tastatore_up_dw_it[]="TASTATORE       UP/DW";
segment("seg_msg") char  testo_tastatore_up_dw_in[]="PROBE UP/DW";
segment("seg_msg") char  testo_tastatore_up_dw_sp[]="SONDA UP/DW";
segment("seg_msg") char  testo_tastatore_up_dw_te[]="";
segment("seg_msg") char* testo_tastatore_up_dw[]={testo_tastatore_up_dw_it,testo_tastatore_up_dw_in,testo_tastatore_up_dw_sp,testo_tastatore_up_dw_te};

segment("seg_msg") char  testo_calibro_up_dw_it[]="CALIBRO         UP/DW";
segment("seg_msg") char  testo_calibro_up_dw_in[]="LINEAR CAGE     UP/DW";
segment("seg_msg") char  testo_calibro_up_dw_sp[]="LINEAR CAGE     UP/DW";
segment("seg_msg") char  testo_calibro_up_dw_te[]="";
segment("seg_msg") char* testo_calibro_up_dw[]={testo_calibro_up_dw_it,testo_calibro_up_dw_in,testo_calibro_up_dw_sp,testo_calibro_up_dw_te};

segment("seg_msg") char  testo_preset_calibro_it[]="PRESET CALIBRO";
segment("seg_msg") char  testo_preset_calibro_in[]="PRESET LINEAR   CAGE";
segment("seg_msg") char  testo_preset_calibro_sp[]="PRESET LINEAR   CAGE";
segment("seg_msg") char  testo_preset_calibro_te[]="";
segment("seg_msg") char* testo_preset_calibro[]={testo_preset_calibro_it,testo_preset_calibro_in,testo_preset_calibro_sp,testo_preset_calibro_te};

//											1234567890ABCDEF1234567890ABCDEF
segment("seg_msg") char  testo_calcolo_h_it[]="CALCOLO H       DISCESA MAX 20mm";
segment("seg_msg") char  testo_calcolo_h_in[]="H CALCULATION   MAX DESCENT 20mm";
segment("seg_msg") char  testo_calcolo_h_sp[]="CALCULO H       DESCENSO    20mm";
segment("seg_msg") char  testo_calcolo_h_te[]="";
segment("seg_msg") char* testo_calcolo_h[]={testo_calcolo_h_it,testo_calcolo_h_in,testo_calcolo_h_sp,testo_calcolo_h_te};

//											         1234567890ABCDEF1234567890ABCDEF
segment("seg_msg") char  menu_contatto_calibro_it[]="Z PROBING: MAX  DISCESA 100mm";
segment("seg_msg") char  menu_contatto_calibro_in[]="Z PROBING: MAX  DESCENT 100mm";
segment("seg_msg") char  menu_contatto_calibro_sp[]="Z PROBING: MAX  DESCENSO 100mm";
segment("seg_msg") char  menu_contatto_calibro_te[]="";
segment("seg_msg") char*  menu_contatto_calibro[]={menu_contatto_calibro_it,menu_contatto_calibro_in,menu_contatto_calibro_sp,menu_contatto_calibro_te};


MSG(menu_tastatore3d_1,
//123456789ABCDEF0123456789ABCDEF
"TASTATORE 3D    UP/DW",
"3D PROBE        UP/DW",
"TASTATORE 3D    UP/DW");

MSG(menu_tastatore3d_2,
//123456789ABCDEF0123456789ABCDEF
"TASTATORE 3D    PRELIEVO",
"3D PROBE        WITHDRAW",
"TASTATORE 3D    PRELIEVO");

MSG(menu_tastatore3d_3,
//123456789ABCDEF0123456789ABCDEF
"TASTATORE 3D    ON/OFF",
"3D PROBE        ON/OFF",
"TASTATORE 3D    ON/OFF");

MSG(menu_tastatore3d_4,
//123456789ABCDEF0123456789ABCDEF
"TASTATORE 3D    ALLARME       ON",
"3D PROBE CONTACTALARM 		   ON",
"TASTATORE 3D    ALLARME       ON");

MSG(menu_ricerca_contatto_Z,
//123456789ABCDEF0123456789ABCDEF
"Z PROBING: MAX  DISCESA 100mm",
"Z PROBING: MAX  DESCENT 100mm",
"Z PROBING: MAX  DESCENSO 100mm");

MSG(menu_centra_su_foro,
//123456789ABCDEF0123456789ABCDEF
"CENTRA SU FORO  RAGGIO MAX 50mm ",
"HOLE CENTERING  RADIUS MAX 50mm ",
"CENTRO EN HOYO  RADIUS MAX 50mm ");

MSG(menu_centra_su_cilindro,
//123456789ABCDEF0123456789ABCDEF
"CENTRA CILINDRO RAGGIO MAX 50mm ",
"CYLIND CENTERINGRADIUS MAX 50mm ",
"CENTRA CILINDRO RADIUS MAX 50mm ");

MSG(menu_reset_tlc,
//123456789ABCDEF0123456789ABCDEF
"RESET DISPLAY   ",
"DISPLAY RESET   ",
"RESET DISPLAY   ");

MSG(menu_reset_usb,
//123456789ABCDEF0123456789ABCDEF
"RESET USB       ",
"USB RESET       ",
"RESET USB       ");



MSG(menu_tastatore3d_used,
//123456789ABCDEF0123456789ABCDEF
"TASTATORE 3D    SELEZIONATO     ",
"PROBE 3D        SELECTED        ",
"PROBE 3D        SELECTED        ");

MSG(menu_tastatore3d_not_used,
//123456789ABCDEF0123456789ABCDEF
//123456789ABCDEF0123456789ABCDEF
"TASTATORE 3D    NON SELEZIONATO",
"PROBE 3D        NOT SELECTED   ",
"PROBE 3D        NOT SELECTED   ");

MSG(txt_aggpos,
//123456789ABCDEF0123456789ABCDEF
"AGG. POSIZIONE? CONFERMARE CON E",
"UPD POSITION?   CONFIRM WITH E",
"AGG. POSIZIONE? CONFERMARE CON E");

MSG(txt_aggH,
//123456789ABCDEF0123456789ABCDEF
"AGGIORNAMENTO H?CONFERMARE CON E",
"UPDATE H VALUE? CONFIRM WITH E",
"AGGIORNAMENTO H?CONFERMARE CON E");

MSG(messaggio_esito_contatto,
//123456789ABCDEF0123456789ABCDEF
"Z MISURATA DA   ZAM = %.3f",
"Z MEASURED FROM ZAM = %.3f",
"Z MEDIDO DESDE  ZAM = %.3f");


// --- msg ATC --------------------------------------------------

//											1234567890123456
segment("seg_msg") char  m11_testo_01_it[]="MAGAZZINO CONI  ";
segment("seg_msg") char  m11_testo_01_in[]="TH MAGAZINE     ";
segment("seg_msg") char  m11_testo_01_sp[]="Almacén         ";
segment("seg_msg") char  m11_testo_01_te[]="";
segment("seg_msg") char* m11_testo_01[]={m11_testo_01_it,m11_testo_01_in,m11_testo_01_sp,m11_testo_01_te};

segment("seg_msg") char  m11_testo_02_it[]="PRESENZA CONO  x";
segment("seg_msg") char  m11_testo_02_in[]="TOOLHOLDER IN  x";
segment("seg_msg") char  m11_testo_02_sp[]="PRESENCIA CONO  x";
segment("seg_msg") char  m11_testo_02_te[]="";
segment("seg_msg") char* m11_testo_02[]={m11_testo_02_it,m11_testo_02_in,m11_testo_02_sp,m11_testo_02_te};

segment("seg_msg") char  m11_testo_03_it[]="AGGANCIO/SGANCIO";
segment("seg_msg") char  m11_testo_03_in[]="WITHDRAW/RESTORE";
segment("seg_msg") char  m11_testo_03_sp[]="COGER/SOLTAR";
segment("seg_msg") char  m11_testo_03_te[]="";
segment("seg_msg") char* m11_testo_03[]={m11_testo_03_it,m11_testo_03_in,m11_testo_03_sp,m11_testo_03_te};

segment("seg_msg") char  m11_testo_04_it[]="MUOVI MAGAZZINO";
segment("seg_msg") char  m11_testo_04_in[]="OPEN / CLOSE";
segment("seg_msg") char  m11_testo_04_sp[]="ABRE ALMACEN";
segment("seg_msg") char  m11_testo_04_te[]="";
segment("seg_msg") char* m11_testo_04[]={m11_testo_04_it,m11_testo_04_in,m11_testo_04_sp,m11_testo_04_te};
//											1234567890123456
segment("seg_msg") char  m11_testo_05_it[]="PRELIEVO CONO xx";
segment("seg_msg") char  m11_testo_05_in[]="WITHDRAW TH   xx";
segment("seg_msg") char  m11_testo_05_sp[]="CARGA CONO xx";
segment("seg_msg") char  m11_testo_05_te[]="";
segment("seg_msg") char* m11_testo_05[]={m11_testo_05_it,m11_testo_05_in,m11_testo_05_sp,m11_testo_05_te};
//											1234567890123456
segment("seg_msg") char  m11_testo_06_it[]="DEPOSITO CONO xx";
segment("seg_msg") char  m11_testo_06_in[]="RESTORE TH    xx";
segment("seg_msg") char  m11_testo_06_sp[]="SUELTA CONO xx";
segment("seg_msg") char  m11_testo_06_te[]="";
segment("seg_msg") char* m11_testo_06[]={m11_testo_06_it,m11_testo_06_in,m11_testo_06_sp,m11_testo_06_te};
//											1234567890123456
segment("seg_msg") char  m11_testo_07_it[]="PRESET CONO   xx";
segment("seg_msg") char  m11_testo_07_in[]="TH PRESET     xx";
segment("seg_msg") char  m11_testo_07_sp[]="PRESET CONO   xx";
segment("seg_msg") char  m11_testo_07_te[]="";
segment("seg_msg") char* m11_testo_07[]={m11_testo_07_it,m11_testo_07_in,m11_testo_07_sp,m11_testo_07_te};

segment("seg_msg") char  m11_testo_08_it[]="PRESET MAGAZZINO";
segment("seg_msg") char  m11_testo_08_in[]="MAGAZINE PRESET";
segment("seg_msg") char  m11_testo_08_sp[]="PRESET ALMACEN";
segment("seg_msg") char  m11_testo_08_te[]="";
segment("seg_msg") char* m11_testo_08[]={m11_testo_08_it,m11_testo_08_in,m11_testo_08_sp,m11_testo_08_te};

segment("seg_msg") char  m07_testo_01_it[]="SALVA PARAMETRI";
segment("seg_msg") char  m07_testo_01_in[]="SAVE SETTINGS";
segment("seg_msg") char  m07_testo_01_sp[]="SALVA PARAMETROS";
segment("seg_msg") char  m07_testo_01_te[]="";
segment("seg_msg") char* m07_testo_01[]={m07_testo_01_it,m07_testo_01_in,m07_testo_01_sp,m07_testo_01_te};

segment("seg_msg") char  m07_testo_02_it[]="LEGGE PARAMETRI";
segment("seg_msg") char  m07_testo_02_in[]="RESTORE SETTINGS";
segment("seg_msg") char  m07_testo_02_sp[]="CARGA PARAMETROS";
segment("seg_msg") char  m07_testo_02_te[]="";
segment("seg_msg") char* m07_testo_02[]={m07_testo_02_it,m07_testo_02_in,m07_testo_02_sp,m07_testo_02_te};


//---------------------------------------------------------
//
// 			MESSAGGI PER MULTI MANDRINO
//
//---------------------------------------------------------
segment("seg_msg") char  m08_mm_01_it[]="Tx PRESET";
segment("seg_msg") char  m08_mm_01_in[]="Tx PRESET";
segment("seg_msg") char  m08_mm_01_sp[]="Tx PRESET";
segment("seg_msg") char  m08_mm_01_td[]="";
segment("seg_msg") char* m08_mm_01[]={m08_mm_01_it,m08_mm_01_in,m08_mm_01_sp,m08_mm_01_td};

segment("seg_msg") char  m08_mm_02_it[]="PRESET T1+T2+T3";
segment("seg_msg") char  m08_mm_02_in[]="PRESET T1+T2+T3";
segment("seg_msg") char  m08_mm_02_sp[]="PRESET T1+T2+T3";
segment("seg_msg") char  m08_mm_02_td[]="";
segment("seg_msg") char* m08_mm_02[]={m08_mm_02_it,m08_mm_02_in,m08_mm_02_sp,m08_mm_02_td};

segment("seg_msg") char  m08_mm_03_it[]="Tx UP/DW";
segment("seg_msg") char  m08_mm_03_in[]="Tx UP/DW";
segment("seg_msg") char  m08_mm_03_sp[]="Tx UP/DW";
segment("seg_msg") char  m08_mm_03_td[]="";
segment("seg_msg") char* m08_mm_03[]={m08_mm_03_it,m08_mm_03_in,m08_mm_03_sp,m08_mm_03_td};
//									     1234567890123456
segment("seg_msg") char  m08_mm_04_it[]="Tx ON/OFF";
segment("seg_msg") char  m08_mm_04_in[]="Tx ON/OFF";
segment("seg_msg") char  m08_mm_04_sp[]="Tx ON/OFF";
segment("seg_msg") char  m08_mm_04_td[]="";
segment("seg_msg") char* m08_mm_04[]={m08_mm_04_it,m08_mm_04_in,m08_mm_04_sp,m08_mm_04_td};


//---------------------------------------------------------
//
// 			MESSAGGI PER CARICA LASTRA
//
//---------------------------------------------------------
//										    1234567890123456
segment("seg_msg") char  m08_testo_01_it[]="ALIM. LASTRA    MORSA ON/OFF";
segment("seg_msg") char  m08_testo_01_in[]="FEEDER PLATE    VISE ON/OFF";
segment("seg_msg") char  m08_testo_01_sp[]="ALIMENTA PLACA  ABRAZADERA ON/OFF";
segment("seg_msg") char  m08_testo_01_td[]="";
segment("seg_msg") char* m08_testo_01[]={m08_testo_01_it,m08_testo_01_in,m08_testo_01_sp,m08_testo_01_td};

segment("seg_msg") char  m08_testo_02_it[]="ALIM. LASTRA    PRESSA ON/OFF";
segment("seg_msg") char  m08_testo_02_in[]="FEEDER PLATE    PRESS ON/OFF";
segment("seg_msg") char  m08_testo_02_sp[]="ALIMENTA PLACA  PRESSA ON/OFF";
segment("seg_msg") char  m08_testo_02_td[]="";
segment("seg_msg") char* m08_testo_02[]={m08_testo_02_it,m08_testo_02_in,m08_testo_02_sp,m08_testo_02_td};

segment("seg_msg") char  m08_testo_03_it[]="ALIM. LASTRA    RULLI ON/OFF";
segment("seg_msg") char  m08_testo_03_in[]="FEEDER PLATE    ROLLS ON/OFF";
segment("seg_msg") char  m08_testo_03_sp[]="ALIMENTA PLACA  RODILLOS ON/OFF";
segment("seg_msg") char  m08_testo_03_td[]="";
segment("seg_msg") char* m08_testo_03[]={m08_testo_03_it,m08_testo_03_in,m08_testo_03_sp,m08_testo_03_td};

segment("seg_msg") char  m08_testo_04_it[]="ALIM. LASTRA    ARIA ON/OFF";
segment("seg_msg") char  m08_testo_04_in[]="FEEDER PLATE    AIR ON/OFF";
segment("seg_msg") char  m08_testo_04_sp[]="ALIMENTA PLACA  AIRE ON/OFF";
segment("seg_msg") char  m08_testo_04_td[]="";
segment("seg_msg") char* m08_testo_04[]={m08_testo_04_it,m08_testo_04_in,m08_testo_04_sp,m08_testo_04_td};
//										    12345678901234561234567890123456
segment("seg_msg") char  m08_testo_05_it[]="ALIM. LASTRA    PORTELLO ON/OFF";
segment("seg_msg") char  m08_testo_05_in[]="FEEDER PLATE    DOOR ON/OFF";
segment("seg_msg") char  m08_testo_05_sp[]="ALIMENTA PLACA  PUERTA ON/OFF";
segment("seg_msg") char  m08_testo_05_td[]="";
segment("seg_msg") char* m08_testo_05[]={m08_testo_05_it,m08_testo_05_in,m08_testo_05_sp,m08_testo_05_td};

segment("seg_msg") char  m08_testo_06_it[]="ALIM. LASTRA    VUOTO ON/OFF";
segment("seg_msg") char  m08_testo_06_in[]="FEEDER PLATE    VACUUM ON/OFF";
segment("seg_msg") char  m08_testo_06_sp[]="ALIMENTA PLACA  VACÍO ON/OFF";
segment("seg_msg") char  m08_testo_06_td[]="";
segment("seg_msg") char* m08_testo_06[]={m08_testo_06_it,m08_testo_06_in,m08_testo_06_sp,m08_testo_06_td};


//---------------------------------------------------------
//
// 			MESSAGGI PER CONTROLLO VUOTO DOPPIO CANALE
//
//---------------------------------------------------------
//										    12345678901234561234567890123456
segment("seg_msg") char  m08_vuoto_01_it[]="ABILITA CANALE 1                ";
segment("seg_msg") char  m08_vuoto_01_in[]="ENABLE CHANNEL 1                ";
segment("seg_msg") char  m08_vuoto_01_sp[]="ENABLE CHANNEL 1                ";
segment("seg_msg") char  m08_vuoto_01_td[]="";
segment("seg_msg") char* m08_vuoto_01[]={m08_vuoto_01_it,m08_vuoto_01_in,m08_vuoto_01_sp,m08_vuoto_01_td};
//										    12345678901234561234567890123456
segment("seg_msg") char  m08_vuoto_02_it[]="ABILITA CANALE 2                ";
segment("seg_msg") char  m08_vuoto_02_in[]="ENABLE  CANALE 2                ";
segment("seg_msg") char  m08_vuoto_02_sp[]="ENABLE CHANNEL 2                ";
segment("seg_msg") char  m08_vuoto_02_td[]="";
segment("seg_msg") char* m08_vuoto_02[]={m08_vuoto_02_it,m08_vuoto_02_in,m08_vuoto_02_sp,m08_vuoto_02_td};
//										    1234567890123456
segment("seg_msg") char  m08_vuoto_03_it[]="CANALI ON/OFF";
segment("seg_msg") char  m08_vuoto_03_in[]="CHANNELS ON/OFF";
segment("seg_msg") char  m08_vuoto_03_sp[]="CANALI ON/OFF";
segment("seg_msg") char  m08_vuoto_03_td[]="";
segment("seg_msg") char* m08_vuoto_03[]={m08_vuoto_03_it,m08_vuoto_03_in,m08_vuoto_03_sp,m08_vuoto_03_td};

//										    1234567890123456
segment("seg_msg") char  str_pressione_it[]="PRESSIONE      ";
segment("seg_msg") char  str_pressione_in[]="PRESSURE       ";
segment("seg_msg") char  str_pressione_sp[]="PRESSIONE      ";
segment("seg_msg") char  str_pressione_td[]="";
segment("seg_msg") char* str_pressione[]={str_pressione_it,str_pressione_in,str_pressione_sp,str_pressione_td};
//										 1234567890123456
segment("seg_msg") char  str_vuoto_it[]="VUOTO           ";
segment("seg_msg") char  str_vuoto_in[]="VACUUM          ";
segment("seg_msg") char  str_vuoto_sp[]="VACÍA           ";
segment("seg_msg") char  str_vuoto_td[]="";
segment("seg_msg") char* str_vuoto[]={str_vuoto_it,str_vuoto_in,str_vuoto_sp,str_vuoto_td};


//---------------------------------------------------------
//
// 			MESSAGGI PER CAMBIO ANELLI
//
//---------------------------------------------------------
//										    12345678901234561234567890123456
segment("seg_msg") char  mca_testo_01_it[]="CAMBIO ANELLI   PRELIEVO UP/DW";
segment("seg_msg") char  mca_testo_01_in[]="RING CHANGER    PICK UP/DW";
segment("seg_msg") char  mca_testo_01_sp[]="CAMBIO ANILLOS  RECOGIDA UP/DW";
segment("seg_msg") char  mca_testo_01_td[]="";
segment("seg_msg") char* mca_testo_01[]={mca_testo_01_it,mca_testo_01_in,mca_testo_01_sp,mca_testo_01_td};
//										    12345678901234561234567890123456
segment("seg_msg") char  mca_testo_02_it[]="CAMBIO ANELLI   DEPOSITO UP/DW";
segment("seg_msg") char  mca_testo_02_in[]="RING CHANGER    DEPOSIT UP/DW";
segment("seg_msg") char  mca_testo_02_sp[]="CAMBIO ANILLOS  DEPOSITO UP/DW";
segment("seg_msg") char  mca_testo_02_td[]="";
segment("seg_msg") char* mca_testo_02[]={mca_testo_02_it,mca_testo_02_in,mca_testo_02_sp,mca_testo_02_td};

segment("seg_msg") char  mca_testo_03_it[]="CAMBIO ANELLI   MANO DI PRESA";
segment("seg_msg") char  mca_testo_03_in[]="RING CHANGER    HAND GRIP";
segment("seg_msg") char  mca_testo_03_sp[]="CAMBIO ANILLOS  MANO DI PRESA";
segment("seg_msg") char  mca_testo_03_td[]="";
segment("seg_msg") char* mca_testo_03[]={mca_testo_03_it,mca_testo_03_in,mca_testo_03_sp,mca_testo_03_td};

segment("seg_msg") char  mca_testo_04_it[]="CAMBIO ANELLI   CARRELLO IN/OUT";
segment("seg_msg") char  mca_testo_04_in[]="RING CHANGER    TROLLEY IN/OUT";
segment("seg_msg") char  mca_testo_04_sp[]="CAMBIO ANILLOS  CARRO IN/OUT";
segment("seg_msg") char  mca_testo_04_td[]="";
segment("seg_msg") char* mca_testo_04[]={mca_testo_04_it,mca_testo_04_in,mca_testo_04_sp,mca_testo_04_td};

segment("seg_msg") char  mca_testo_05_it[]="CAMBIO ANELLI   SCARICO";
segment("seg_msg") char  mca_testo_05_in[]="RING CHANGER    UNLOAD";
segment("seg_msg") char  mca_testo_05_sp[]="CAMBIO ANILLOS  DESCARGA";
segment("seg_msg") char  mca_testo_05_td[]="";
segment("seg_msg") char* mca_testo_05[]={mca_testo_05_it,mca_testo_05_in,mca_testo_05_sp,mca_testo_05_td};

segment("seg_msg") char  mca_testo_06_it[]="CAMBIO ANELLI   DEPOSITO";
segment("seg_msg") char  mca_testo_06_in[]="RING CHANGER    DEPOSIT";
segment("seg_msg") char  mca_testo_06_sp[]="CAMBIO ANILLOS  DEPOSITO";
segment("seg_msg") char  mca_testo_06_td[]="";
segment("seg_msg") char* mca_testo_06[]={mca_testo_06_it,mca_testo_06_in,mca_testo_06_sp,mca_testo_06_td};

segment("seg_msg") char  mca_testo_07_it[]="CAMBIO ANELLI   PRELIEVO";
segment("seg_msg") char  mca_testo_07_in[]="RING CHANGER    PICK-UP";
segment("seg_msg") char  mca_testo_07_sp[]="CAMBIO ANILLOS  RECOGER";
segment("seg_msg") char  mca_testo_07_td[]="";
segment("seg_msg") char* mca_testo_07[]={mca_testo_07_it,mca_testo_07_in,mca_testo_07_sp,mca_testo_07_td};

segment("seg_msg") char  mca_testo_08_it[]="CAMBIO ANELLI   CARICO";
segment("seg_msg") char  mca_testo_08_in[]="RING CHANGER    LOAD";
segment("seg_msg") char  mca_testo_08_sp[]="CAMBIO ANILLOS  CARGA";
segment("seg_msg") char  mca_testo_08_td[]="";
segment("seg_msg") char* mca_testo_08[]={mca_testo_08_it,mca_testo_08_in,mca_testo_08_sp,mca_testo_08_td};



// --- msg configurazione --------------------------------------------------


segment("seg_msg") char  msg_cfg_01_it[]="- MANDRINO CU CON MAG. A 7 POS\r\n";
segment("seg_msg") char  msg_cfg_01_in[]="- SPINDLE WITH ATC 7 POS\r\n";
segment("seg_msg") char  msg_cfg_01_sp[]="- SPINDLE WITH ATC 7 POS\r\n";
segment("seg_msg") char  msg_cfg_01_te[]="";
segment("seg_msg") char* msg_cfg_01[]={msg_cfg_01_it,msg_cfg_01_in,msg_cfg_01_sp,msg_cfg_01_te};

segment("seg_msg") char  msg_cfg_02_it[]="- MANDRINO CU CON MAG. A 10 POS\r\n";
segment("seg_msg") char  msg_cfg_02_in[]="- SPINDLE WITH ATC 10 POS\r\n";
segment("seg_msg") char  msg_cfg_02_sp[]="- SPINDLE WITH ATC 10 POS\r\n";
segment("seg_msg") char  msg_cfg_02_te[]="";
segment("seg_msg") char* msg_cfg_02[]={msg_cfg_02_it,msg_cfg_02_in,msg_cfg_02_sp,msg_cfg_02_te};

segment("seg_msg") char  msg_cfg_03_it[]="- MANDRINO CU CON MAG. A 10 POS DENTALE\r\n";
segment("seg_msg") char  msg_cfg_03_in[]="- SPINDLE WITH ATC 10 POS DENTAL\r\n";
segment("seg_msg") char  msg_cfg_03_sp[]="- SPINDLE WITH ATC 10 POS DENTAL\r\n";
segment("seg_msg") char  msg_cfg_03_te[]="";
segment("seg_msg") char* msg_cfg_03[]={msg_cfg_03_it,msg_cfg_03_in,msg_cfg_03_sp,msg_cfg_03_te};

segment("seg_msg") char  msg_cfg_04_it[]="- MULTI MANDRINO\r\n";
segment("seg_msg") char  msg_cfg_04_in[]="- MULTIPLE SPINDLE\r\n";
segment("seg_msg") char  msg_cfg_04_sp[]="- MULTIPLE SPINDLE\r\n";
segment("seg_msg") char  msg_cfg_04_te[]="";
segment("seg_msg") char* msg_cfg_04[]={msg_cfg_04_it,msg_cfg_04_in,msg_cfg_04_sp,msg_cfg_04_te};
		
segment("seg_msg") char  msg_cfg_05_it[]="- MULTI MANDRINO PNEUMATICO\r\n";
segment("seg_msg") char  msg_cfg_05_in[]="- MULTIPLE PNEUMATIC SPINDLE\r\n";
segment("seg_msg") char  msg_cfg_05_sp[]="- MULTIPLE PNEUMATIC SPINDLE\r\n";
segment("seg_msg") char  msg_cfg_05_te[]="";
segment("seg_msg") char* msg_cfg_05[]={msg_cfg_05_it,msg_cfg_05_in,msg_cfg_05_sp,msg_cfg_05_te};
					
segment("seg_msg") char  msg_cfg_06_it[]="- MONO MANDRINO\r\n";
segment("seg_msg") char  msg_cfg_06_in[]="- SINGLE SPINDLE\r\n";
segment("seg_msg") char  msg_cfg_06_sp[]="- SINGLE SPINDLE\r\n";
segment("seg_msg") char  msg_cfg_06_te[]="";
segment("seg_msg") char* msg_cfg_06[]={msg_cfg_06_it,msg_cfg_06_in,msg_cfg_06_sp,msg_cfg_06_te};

segment("seg_msg") char  msg_cfg_07_it[]="- DIAMANTATRICE CON CAMBIO UTENSILE\r\n";
segment("seg_msg") char  msg_cfg_07_in[]="- DIAMOND WITH ATC\r\n";
segment("seg_msg") char  msg_cfg_07_sp[]="- DIAMOND WITH ATC\r\n";
segment("seg_msg") char  msg_cfg_07_te[]="";
segment("seg_msg") char* msg_cfg_07[]={msg_cfg_07_it,msg_cfg_07_in,msg_cfg_07_sp,msg_cfg_07_te};

segment("seg_msg") char  msg_cfg_08_it[]="- DIAMANTATRICE STD SU ASSE A\r\n";
segment("seg_msg") char  msg_cfg_08_in[]="- DIAMANTATRICE STD SU ASSE A\r\n";
segment("seg_msg") char  msg_cfg_08_sp[]="- DIAMANTATRICE STD SU ASSE A\r\n";
segment("seg_msg") char  msg_cfg_08_te[]="";
segment("seg_msg") char* msg_cfg_08[]={msg_cfg_08_it,msg_cfg_08_in,msg_cfg_08_sp,msg_cfg_08_te};

segment("seg_msg") char  msg_cfg_09_it[]="- DIAMANTATRICE STD SU ASSE B\r\n";
segment("seg_msg") char  msg_cfg_09_in[]="- DIAMANTATRICE STD SU ASSE B\r\n";
segment("seg_msg") char  msg_cfg_09_sp[]="- DIAMANTATRICE STD SU ASSE B\r\n";
segment("seg_msg") char  msg_cfg_09_te[]="";
segment("seg_msg") char* msg_cfg_09[]={msg_cfg_09_it,msg_cfg_09_in,msg_cfg_09_sp,msg_cfg_09_te};

segment("seg_msg") char  msg_cfg_10_it[]="- MOVIMENTO LAMA\r\n";
segment("seg_msg") char  msg_cfg_10_in[]="- MOVING BLADE\r\n";
segment("seg_msg") char  msg_cfg_10_sp[]="- MOVING BLADE\r\n";
segment("seg_msg") char  msg_cfg_10_te[]="";
segment("seg_msg") char* msg_cfg_10[]={msg_cfg_10_it,msg_cfg_10_in,msg_cfg_10_sp,msg_cfg_10_te};

segment("seg_msg") char  msg_cfg_11_it[]="- ALIMENTATORE LASTRA\r\n";
segment("seg_msg") char  msg_cfg_11_in[]="- FEEDER PLATE\r\n";
segment("seg_msg") char  msg_cfg_11_sp[]="- FEEDER PLATE\r\n";
segment("seg_msg") char  msg_cfg_11_te[]="";
segment("seg_msg") char* msg_cfg_11[]={msg_cfg_11_it,msg_cfg_11_in,msg_cfg_11_sp,msg_cfg_11_te};

segment("seg_msg") char  msg_cfg_12_it[]="- ALIMENTATORE LASTRA 2\r\n";
segment("seg_msg") char  msg_cfg_12_in[]="- FEEDER PLATE 2\r\n";
segment("seg_msg") char  msg_cfg_12_sp[]="- FEEDER PLATE 2\r\n";
segment("seg_msg") char  msg_cfg_12_te[]="";
segment("seg_msg") char* msg_cfg_12[]={msg_cfg_12_it,msg_cfg_12_in,msg_cfg_12_sp,msg_cfg_12_te};

segment("seg_msg") char  msg_cfg_13_it[]="- ALIMENTATORE LASTRA 3\r\n";
segment("seg_msg") char  msg_cfg_13_in[]="- FEEDER PLATE 3\r\n";
segment("seg_msg") char  msg_cfg_13_sp[]="- FEEDER PLATE 3\r\n";
segment("seg_msg") char  msg_cfg_13_te[]="";
segment("seg_msg") char* msg_cfg_13[]={msg_cfg_13_it,msg_cfg_13_in,msg_cfg_13_sp,msg_cfg_13_te};

segment("seg_msg") char  msg_cfg_14_it[]="- TASTATORE\r\n";
segment("seg_msg") char  msg_cfg_14_in[]="- PROBE\r\n";
segment("seg_msg") char  msg_cfg_14_sp[]="- SONDA\r\n";
segment("seg_msg") char  msg_cfg_14_te[]="";
segment("seg_msg") char* msg_cfg_14[]={msg_cfg_14_it,msg_cfg_14_in,msg_cfg_14_sp,msg_cfg_14_te};

segment("seg_msg") char  msg_cfg_15_it[]="- SATINATRICE\r\n";
segment("seg_msg") char  msg_cfg_15_in[]="- SATINATRICE\r\n";
segment("seg_msg") char  msg_cfg_15_sp[]="- SATINATRICE\r\n";
segment("seg_msg") char  msg_cfg_15_te[]="";
segment("seg_msg") char* msg_cfg_15[]={msg_cfg_15_it,msg_cfg_15_in,msg_cfg_15_sp,msg_cfg_15_te};

segment("seg_msg") char  msg_cfg_16_it[]="- GUILLOCHER\r\n";
segment("seg_msg") char  msg_cfg_16_in[]="- GUILLOCHER\r\n";
segment("seg_msg") char  msg_cfg_16_sp[]="- GUILLOCHER\r\n";
segment("seg_msg") char  msg_cfg_16_te[]="";
segment("seg_msg") char* msg_cfg_16[]={msg_cfg_16_it,msg_cfg_16_in,msg_cfg_16_sp,msg_cfg_16_te};

segment("seg_msg") char  msg_cfg_17_it[]="- CAMBIO ANELLI\r\n";
segment("seg_msg") char  msg_cfg_17_in[]="- RING CHANGER\r\n";
segment("seg_msg") char  msg_cfg_17_sp[]="- RING CHANGER\r\n";
segment("seg_msg") char  msg_cfg_17_te[]="";
segment("seg_msg") char* msg_cfg_17[]={msg_cfg_17_it,msg_cfg_17_in,msg_cfg_17_sp,msg_cfg_17_te};

segment("seg_msg") char  msg_cfg_18_it[]="- LAVORAZIONE TUBO\r\n";
segment("seg_msg") char  msg_cfg_18_in[]="- TUBE PROCESSING\r\n";
segment("seg_msg") char  msg_cfg_18_sp[]="- TUBE PROCESSING\r\n";
segment("seg_msg") char  msg_cfg_18_te[]="";
segment("seg_msg") char* msg_cfg_18[]={msg_cfg_18_it,msg_cfg_18_in,msg_cfg_18_sp,msg_cfg_18_te};
		
segment("seg_msg") char  msg_cfg_19_it[]="- CONTROLLO MORSE\r\n";
segment("seg_msg") char  msg_cfg_19_in[]="- CONTROLLO MORSE\r\n";
segment("seg_msg") char  msg_cfg_19_sp[]="- CONTROLLO MORSE\r\n";
segment("seg_msg") char  msg_cfg_19_te[]="";
segment("seg_msg") char* msg_cfg_19[]={msg_cfg_19_it,msg_cfg_19_in,msg_cfg_19_sp,msg_cfg_19_te};

segment("seg_msg") char  msg_cfg_20_it[]="- TAVOLA ROTANTE\r\n";
segment("seg_msg") char  msg_cfg_20_in[]="- TAVOLA ROTANTE\r\n";
segment("seg_msg") char  msg_cfg_20_sp[]="- TAVOLA ROTANTE\r\n";
segment("seg_msg") char  msg_cfg_20_te[]="";
segment("seg_msg") char* msg_cfg_20[]={msg_cfg_20_it,msg_cfg_20_in,msg_cfg_20_sp,msg_cfg_20_te};


segment("seg_msg") char  msg_cfg_21_it[]="- DIAMANTATRICE STD SU ASSE C\r\n";
segment("seg_msg") char  msg_cfg_21_in[]="- DIAMANTATRICE STD SU ASSE C\r\n";
segment("seg_msg") char  msg_cfg_21_sp[]="- DIAMANTATRICE STD SU ASSE C\r\n";
segment("seg_msg") char  msg_cfg_21_te[]="";
segment("seg_msg") char* msg_cfg_21[]={msg_cfg_21_it,msg_cfg_21_in,msg_cfg_21_sp,msg_cfg_21_te};

segment("seg_msg") char** msg_cfg[] = {	msg_cfg_01,msg_cfg_02,msg_cfg_03,msg_cfg_04,msg_cfg_05,msg_cfg_06,
										msg_cfg_07,msg_cfg_08,msg_cfg_09,msg_cfg_10,msg_cfg_11,msg_cfg_12,
										msg_cfg_13,msg_cfg_14,msg_cfg_15,msg_cfg_16,msg_cfg_17,msg_cfg_18,
										msg_cfg_19,msg_cfg_20,msg_cfg_21};


// eof

