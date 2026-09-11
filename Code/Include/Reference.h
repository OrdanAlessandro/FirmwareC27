#ifndef REFERENCE_H
#define REFERENCE_H

//REFERENCE NON PROGRAMMABILI

#define CHK_SENSORE_PRESET		((INS_port & PRESETZDW) == 0)

//REFERENCE PROGRAMMABILI

#define	CHK_24V			 Read_IO(0)	// allarmi
#define	CHK_5V			 Read_IO(1)

#define	CHK_EMERGENZA		 Read_IO(2)
#define CHK_PULSANTE_EMERGENZA	CHK_EMERGENZA

#define	CHK_SELETTORE		 Read_IO(3)

#define	CHK_ALM_VUOTO		 Read_IO(4)
#define DEFINED_CHK_ALM_VUOTO Check_Reference_Valido(4)

#define	CHK_ALM_FLUSSO		 Read_IO(5)
#define	CHK_ALM_TEMPERATURA		 Read_IO(6)
#define	CHK_ALM_PRESSIONE		 Read_IO(7)
#define	CHK_ALM_INVERTER		 Read_IO(8)
#define	CHK_ALM_LIVELLO_SPRAY	 Read_IO(9)

#define	LED_START_ON		Write_IO(10)
#define	LED_START_OFF		Write_IO(11)
#define	LED_START_TOGGLE	Toggle_IO2(10,11)

#define	LED_PAUSA_ON		Write_IO(12)
#define	LED_PAUSA_OFF		Write_IO(13)

#define	ACCESSORI_ON		Write_IO(14)	// accessori
#define	ACCESSORI_OFF		Write_IO(15)

#define	SPINDLE_ON		Write_IO(16)			// mandrino
#define	SPINDLE_OFF		Write_IO(17)
#define	CHK_RPM0		 Read_IO(18)

#define	VALVOLA_VUOTO1_ON	Write_IO(19)
#define	VALVOLA_VUOTO1_OFF	Write_IO(20)
#define	VALVOLA_VUOTO1_TOGGLE	Toggle_IO2(19,20)

//Check stato uscita valvola vuoto
#define	CHECK_VALVOLA_VUOTO1_ON	Check_IO(19)
#define	CHECK_VALVOLA_VUOTO1_OFF	Check_IO(20)

#define CHK_SENS_V Read_IO(21)					//Sensore home ausiliario per bascula motorizzata (asse U)
#define CHK_SENS_W Read_IO(22)					//Sensore home ausiliario per bascula motorizzata (asse W)

#define DEFINED_M60 (Check_Reference_Valido(23) && Check_Reference_Valido(24))
#define	M60_ON			Write_IO(23)
#define	M60_OFF			Write_IO(24)
#define	M60_TOGGLE		Toggle_IO2(23,24)

#define DEFINED_M62 (Check_Reference_Valido(25) && Check_Reference_Valido(26))
#define	M62_ON			Write_IO(25)
#define	M62_OFF			Write_IO(26)
#define	M62_TOGGLE		Toggle_IO2(25,26)

#define DEFINED_M64 (Check_Reference_Valido(27) && Check_Reference_Valido(28))
#define	M64_ON			Write_IO(27)
#define	M64_OFF			Write_IO(28)
#define	M64_TOGGLE		Toggle_IO2(27,28)

#define DEFINED_M70 (Check_Reference_Valido(29) && Check_Reference_Valido(30))
#define	M70_ON			Write_IO(29)
#define	M70_OFF			Write_IO(30)
#define	M70_TOGGLE		Toggle_IO2(29,30)

#define DEFINED_M80 (Check_Reference_Valido(31) && Check_Reference_Valido(32))
#define	M80_ON			Write_IO(31)
#define	M80_OFF			Write_IO(32)
#define	M80_TOGGLE		Toggle_IO2(31,32)

#define	CU_GET_MAG_OUT		 Read_IO(33)
#define	CU_GET_MAG_IN		 Read_IO(34)
#define	CU_SET_MAG_OUT		Write_IO(35)
#define	CU_SET_MAG_IN		Write_IO(36)
#define	CU_RESET_MAG_IN		Write_IO(37)
#define	CU_RESET_MAG_OUT	Write_IO(38)

#define	CU_SET_CLEAN_ON		Write_IO(39)
#define CHK_SET_CLEAN_ON	Check_IO(39)
#define	CU_SET_CLEAN_OFF	Write_IO(40)
#define	CU_SET_CLEAN_TOGGLE	Toggle_IO2(39,40)

#define	CU_SET_CLAMP_ON		Write_IO(41)
#define CHK_SET_CLAMP_ON	Check_IO(41)
#define	CU_SET_CLAMP_OFF	Write_IO(42)
#define	CU_SET_CLAMP_TOGGLE	Toggle_IO2(41,42)

#define	CU_SET_COVER_OPEN	Write_IO(43)
#define	CU_SET_COVER_CLOSE	Write_IO(44)

#define	SPRAY1_LIQUIDO_ON	Write_IO(45)	// spray
#define	SPRAY1_LIQUIDO_OFF	Write_IO(46)
#define	SPRAY1_LIQUIDO_TOGGLE	Toggle_IO2(45,46)
#define DEFINED_SPRAY1_LIQUIDO (Check_Reference_Valido(45) && Check_Reference_Valido(46))
#define CHECK_SPRAY1_LIQUIDO_ON Check_IO(45)

#define	SPRAY1_ARIA_ON		Write_IO(47)
#define	SPRAY1_ARIA_OFF		Write_IO(48)
#define	SPRAY1_ARIA_TOGGLE	Toggle_IO2(47,48)
#define DEFINED_SPRAY1_ARIA (Check_Reference_Valido(47) && Check_Reference_Valido(48))

#define CHECK_SPRAY1_ARIA_ON Check_IO(47)

#define	PROBE_DW		Write_IO(49)		// tastatore
#define	PROBE_UP		Write_IO(50)
#define	PROBE_TOGGLE	Toggle_IO2(49,50)
#define CHK_PROBE_DW		Check_IO(49)
#define CHK_PROBE_UP		Check_IO(50)

#define	GET_PEDALE		 Read_IO(51)

#define	SATINATRICE_DW		Write_IO(52)	// satinatrice 
#define	SATINATRICE_UP		Write_IO(53)
#define	SATINATRICE_TOGGLE	Toggle_IO2(52,53)
#define	CHK_SATINATRICE_UP	 Read_IO(54)
#define CHECK_REF_SATINATRICE_UP Check_IO(53)

#define	DIACU_CILINDRO_DW		Write_IO(55)	// diamantatrice 
#define DIA_CILINDRO_UP	DIACU_CILINDRO_DW
#define DIA_CILINDRO_DW	DIACU_CILINDRO_DW
#define DEFINED_DIACU_CILINDRO_DW Check_Reference_Valido(55)

#define	DIACU_CILINDRO_UP		Write_IO(56)
#define	DIACU_CILINDRO_TOGGLE	Toggle_IO2(55,56)
#define	DEFINED_DIACU_CILINDRO_UP Check_Reference_Valido(56)


#define	CHK_DIACU_UP		 Read_IO(57)
#define CHK_DIA_UP CHK_DIACU_UP
#define DEFINED_CHK_DIACU_UP Check_Reference_Valido(55)

#define	DIACU_AGGANCIO		Write_IO(58)
#define	DIACU_SGANCIO		Write_IO(59)
#define	CHK_DIACU_AGGANCIO	 Read_IO(60)
#define	CHK_DIACU_SGANCIO	 Read_IO(61)

//Gestione diamantatrice come motore
#define	DIA_MOTORE_ON		Write_IO(62)
#define	DIA_MOTORE_OFF		Write_IO(63)
#define DEFINED_DIA_MOTORE	Check_Reference_Valido(62)

#define	CL_PORTELLO_APRE	Write_IO(64)	// carica lastra 
#define	CL_PORTELLO_CHIUDE	Write_IO(65)
#define	CL_PORTELLO_TOGGLE	Toggle_IO2(64,65)
#define	CL_MORSA_APRE		Write_IO(66)
#define	CL_MORSA_CHIUDE		Write_IO(67)
#define	CL_MORSA_TOGGLE		Toggle_IO2(66,67)
#define	CL_PRESSA_APRE		Write_IO(68)
#define	CL_PRESSA_CHIUDE	Write_IO(69)
#define	CL_PRESSA_TOGGLE	Toggle_IO2(68,69)
#define	CL_CHK_PRESSA_APERTA	 Read_IO(70)
#define	CL_CHK_PRESSA_CHIUSA	 Read_IO(71)
#define	CL_RULLI_APRE		Write_IO(72)
#define	CL_RULLI_CHIUDE		Write_IO(73)
#define	CL_RULLI_TOGGLE		Toggle_IO2(72,73)
#define	CL_CHK_RULLI_APERTI		 Read_IO(74)
#define	CL_ARIA_APRE		Write_IO(75)
#define	CL_ARIA_CHIUDE		Write_IO(76)
#define	CL_ARIA_TOGGLE		Toggle_IO2(75,76)
#define	CL_CHK_LASTRA		 Read_IO(77)

#define	CA_PRELIEVO_UP		Write_IO(78)	// cambio anelli
#define	CA_PRELIEVO_DW		Write_IO(79)
#define	CA_PRELIEVO_TOGGLE	Toggle_IO2(78,79)
#define	CA_DEPOSITO_UP		Write_IO(80)
#define	CA_DEPOSITO_DW		Write_IO(81)
#define	CA_DEPOSITO_TOGGLE	Toggle_IO2(80,81)
#define	CA_MANO_PRESA_OPEN	Write_IO(82)
#define	CA_MANO_PRESA_CLOSE	Write_IO(83)
#define	CA_MANO_PRESA_TOGGLE	Toggle_IO2(82,83)
#define	CA_CARRELLO_IN		Write_IO(84)
#define	CA_CARRELLO_OUT		Write_IO(85)
#define	CA_CARRELLO_TOGGLE	Toggle_IO2(84,85)
#define	CA_PINZA_ANELLI_OPEN	Write_IO(86)
#define	CA_PINZA_ANELLI_CLOSE	Write_IO(87)
#define	CA_PINZA_ANELLI_TOGGLE	Toggle_IO2(86,87)
#define	CA_CHK_MANO_PRESA_OPEN	 Read_IO(88)
#define	CA_CHK_MANO_PRESA_CLOSE	 Read_IO(89)
#define	CA_CHK_PRELIEVO_UP	 Read_IO(90)
#define	CA_CHK_PRELIEVO_DW	 Read_IO(91)
#define	CA_CHK_DEPOSITO_UP	 Read_IO(92)
#define	CA_CHK_DEPOSITO_DW	 Read_IO(93)
#define	CA_CHK_CARRELLO_IN	 Read_IO(94)
#define	CA_CHK_CARRELLO_OUT	 Read_IO(95)
#define CA_CHK_MANO_PRESA_PIENA	 Read_IO(96)

#define	MSPINDLE_01_UP		Write_IO(97)	// multi mandrino
#define	MSPINDLE_01_DW		Write_IO(98)
#define	MSPINDLE_01_CW_ON	Write_IO(99)
#define	MSPINDLE_01_CW_OFF	Write_IO(100)
#define	MSPINDLE_01_CCW_ON	Write_IO(101)
#define	MSPINDLE_01_CCW_OFF	Write_IO(102)
#define DEFINED_MSPINDLE_01_CW_ON Check_Reference_Valido(99)
#define DEFINED_MSPINDLE_01_CCW_ON Check_Reference_Valido(101)

#define	CHK_MSPINDLE_01_UP	 Read_IO(103)
#define	CHK_MSPINDLE_01_DW	 Read_IO(104)
#define DEFINED_CHK_MSPINDLE_01_UP Check_Reference_Valido(103)

#define	MSPINDLE_02_UP		Write_IO(105)
#define	MSPINDLE_02_DW		Write_IO(106)
#define	MSPINDLE_02_CW_ON		Write_IO(107)
#define	MSPINDLE_02_CW_OFF		Write_IO(108)
#define	MSPINDLE_02_CCW_ON		Write_IO(109)
#define	MSPINDLE_02_CCW_OFF		Write_IO(110)
#define DEFINED_MSPINDLE_02_CW_ON Check_Reference_Valido(107)
#define DEFINED_MSPINDLE_02_CCW_ON Check_Reference_Valido(109)

#define	CHK_MSPINDLE_02_UP	 Read_IO(111)
#define	CHK_MSPINDLE_02_DW	 Read_IO(112)
#define DEFINED_CHK_MSPINDLE_02_UP Check_Reference_Valido(111)

#define	MSPINDLE_03_UP		Write_IO(113)
#define	MSPINDLE_03_DW		Write_IO(114)
#define	MSPINDLE_03_CW_ON		Write_IO(115)
#define	MSPINDLE_03_CW_OFF	Write_IO(116)
#define	MSPINDLE_03_CCW_ON		Write_IO(117)
#define	MSPINDLE_03_CCW_OFF		Write_IO(118)
#define DEFINED_MSPINDLE_03_CW_ON Check_Reference_Valido(115)
#define DEFINED_MSPINDLE_03_CCW_ON Check_Reference_Valido(117)

#define	CHK_MSPINDLE_03_UP	 Read_IO(119)
#define	CHK_MSPINDLE_03_DW	 Read_IO(120)
#define DEFINED_CHK_MSPINDLE_03_UP Check_Reference_Valido(119)

#define	MSPINDLE_04_UP		Write_IO(121)
#define	MSPINDLE_04_DW		Write_IO(122)
#define DEFINED_MSPINDLE_04_DW		Check_Reference_Valido(122)

#define	MSPINDLE_04_CW_ON		Write_IO(123)
#define	MSPINDLE_04_CW_OFF		Write_IO(124)
#define	MSPINDLE_04_CCW_ON		Write_IO(125)
#define	MSPINDLE_04_CCW_OFF		Write_IO(126)
#define DEFINED_MSPINDLE_04_CW_ON Check_Reference_Valido(123)
#define DEFINED_MSPINDLE_04_CCW_ON Check_Reference_Valido(125)

#define	CHK_MSPINDLE_04_UP	 Read_IO(127)
#define	CHK_MSPINDLE_04_DW	 Read_IO(128)
#define DEFINED_CHK_MSPINDLE_04_UP Check_Reference_Valido(127)
// TRS
#define	CHK_TRS0			 Read_IO(129)
#define	CHK_TRS180			 Read_IO(130)
#define	CHK_CONSENSO_PLC	 Read_IO(131)	
#define	TRS0_ARIA_ON		Write_IO(132)
#define	TRS0_ARIA_OFF		Write_IO(133)
#define	TRS180_ARIA_ON		Write_IO(134)
#define	TRS180_ARIA_OFF		Write_IO(135)

//Forcella misura sfere
#define	FORCELLA_DW		Write_IO(136)	// forcella
#define	FORCELLA_UP		Write_IO(137)
#define	FORCELLA_TOGGLE		Toggle_IO2(136,137)
#define	CHK_FORCELLA_SENSORE	 Read_IO(138)

#define CHK_SENS_AUX Read_IO(139)

#define START_CICLO_ACCESSORIO_ON	Write_IO(140) 	//avvio operazioni su accessorio controllato a tre fili
#define START_CICLO_ACCESSORIO_OFF	Write_IO(141) 	//avvio operazioni su accessorio controllato a tre fili
#define CHK_ALLARME_ACCESSORIO		Read_IO(142)	//controllo stato di allarme da accessorio controllato a tre fili
#define CHK_STATO_ACCESSORIO		Read_IO(143)	//controllo stato pronto da accessorio controllato a tre fili

#define	CAGE_DW		Write_IO(144)					//Pneumatismo calibro lineare DOWN
#define	CAGE_UP		Write_IO(145)					//Pneumatismo calibro lineare UP
#define CAGE_TOGGLE Toggle_IO2(144,145)
#define CHECK_CAGE_DW Check_IO(144)

//Sensore IR
#define PROBE3D_ON			Write_IO(146)
#define PROBE3D_OFF			Write_IO(147)
#define DEFINED_PROBE3D_ON Check_Reference_Valido(146)
#define CHKOUT_PROBE3D_ON	Check_IO(146)

#define CHK_PROBE3D_READY	Read_IO(148)		//TRUE se sensore IR acceso
#define DEFINED_CHK_PROBE3D_READY	Check_Reference_Valido(148)

#define CHK_PROBE3D_LOW_BATTERY	Read_IO(149)		//TRUE se batteria scarica
//#define GET_CONTATTO_PROBE3D	Read_IO(150)

#define CHK_PROBE3D_DW		Read_IO(151)
#define DEFINED_CHK_PROBE3D_DW	Check_Reference_Valido(151)

#define CHK_PROBE3D_UP		Read_IO(152)
#define DEFINED_CHK_PROBE3D_UP	Check_Reference_Valido(152)

#define ANALOGICA_SPINDLE(s)	Write_Analog(153,s)

//Reference pulsanti console
#define GET_START_CONSOLE		Read_IO(154)
#define GET_PAUSA_CONSOLE		Read_IO(155)

//Allarme azionamenti
#define CHK_ALLARME_X			Read_IO(156)
#define CHK_ALLARME_Y			Read_IO(157)
#define CHK_ALLARME_Z			Read_IO(158)
#define CHK_ALLARME_A			Read_IO(159)
#define CHK_ALLARME_B			Read_IO(160)
#define CHK_ALLARME_C			Read_IO(161)
#define CHK_ALLARME_V			Read_IO(162)
#define CHK_ALLARME_W			Read_IO(163)
#define CHK_ALLARME_LAMA		Read_IO(164)

//Ingressi uscite generici per sottoprogramma M200
#define M200_CHK_IN1			Read_IO(165)
#define M200_CHK_IN2			Read_IO(166)
#define M200_CHK_IN3			Read_IO(167)
#define M200_CHK_IN4			Read_IO(168)
#define M200_CHK_IN5			Read_IO(169)

#define M200_SET_OUT1			Write_IO(170)
#define M200_SET_OUT2			Write_IO(171)
#define M200_SET_OUT3			Write_IO(172)
#define M200_SET_OUT4			Write_IO(173)
#define M200_SET_OUT5			Write_IO(174)

//Segnalazione dello stato della macchina: prima resetta, poi setta lo stato
#define RESET_STATO_CN							Write_IO(175)	//RESET segnalazione dello stato della macchina
#define SET_STATO_NULLO_CN		 RESET_STATO_CN;Write_IO(176)	//Stato nullo
#define SET_STATO_EMERGENZA_CN	 RESET_STATO_CN;Write_IO(177)	//Stato di allarme
#define SET_STATO_INATTIVO_CN	 RESET_STATO_CN;Write_IO(178)	//Stato inattivo
#define SET_STATO_RUN_CN		 RESET_STATO_CN;Write_IO(179)	//Stato di Run
#define SET_STATO_JOG_CN		 RESET_STATO_CN;Write_IO(180)	//Stato di Jog
#define SET_STATO_GOHOME_CN		 RESET_STATO_CN;Write_IO(181)	//Stato di Gohome
#define SET_STATO_PAUSA_CN		 RESET_STATO_CN;Write_IO(182)	//Stato di Pausa

// Reference per CARICATORE YUMI
#define YUMI_GET_PRESENZA							Read_IO(183)	//Verifica la prensenza del caricatore Yumi	
#define CHK_CONTROLLO_INTEGRITA_UTENSILE			Read_IO(184)	//Il caricatore richiede il controllo intergrita utensile
#define YUMI_CHK_ALLARME							Read_IO(185)	//Verifica lo stato del robot Yumi
#define	YUMI_CARICAMENTO_CONSENTITO_ON				Write_IO(186)	//Comunica allo Yumi in consenso a caricare
#define	YUMI_CARICAMENTO_CONSENTITO_OFF				Write_IO(187)	//Revoca allo Yumi in consenso a caricare
#define YUMI_MORSA1_PRESENTE						Write_IO(188)	//Morsa 1 esterna (quando A=0), ex MORSA_PRESENTE_0
#define YUMI_MORSA2_PRESENTE						Write_IO(189)	//Morsa 2 esterna (quando A=180), ex MORSA_PRESENTE_180

#define SPRAY3_ARIA_ON			Write_IO(190)		//Accende spray T3 su multimandrino
#define SPRAY3_ARIA_OFF			Write_IO(191)		//Spegne spray T3 su multimandrino
#define	SPRAY3_ARIA_TOGGLE		Toggle_IO2(190,191)
#define DEFINED_SPRAY3_ARIA (Check_Reference_Valido(190) && Check_Reference_Valido(191))

#define GET_AVVITATORE_ATTIVO	Read_IO(192)

#define SET_STATO_HOME_CN				RESET_STATO_CN;Write_IO(193)
#define DEFINED_SET_STATO_HOME_CN		Check_Reference_Valido(193)
#define REQ_GOHOME						Read_IO(194)

//Reference per morsette automatiche
#define GET_APRI_MORSETTA1								Read_IO(195)
#define GET_APRI_MORSETTA2								Read_IO(196)
#define GET_APRI_MORSETTA3								Read_IO(197)
#define GET_APRI_MORSETTA4								Read_IO(198)

#define DEFINED_GET_APRI_MORSETTA1						Check_Reference_Valido(195)
#define DEFINED_GET_APRI_MORSETTA2						Check_Reference_Valido(196)
#define DEFINED_GET_APRI_MORSETTA3						Check_Reference_Valido(197)
#define DEFINED_GET_APRI_MORSETTA4						Check_Reference_Valido(198)

#define GET_TOGGLE_MORSETTA1							Read_IO(199)
#define GET_TOGGLE_MORSETTA2							Read_IO(200)
#define GET_TOGGLE_MORSETTA3							Read_IO(201)
#define GET_TOGGLE_MORSETTA4							Read_IO(202)

#define DEFINED_GET_TOGGLE_MORSETTA1					Check_Reference_Valido(199)
#define DEFINED_GET_TOGGLE_MORSETTA2					Check_Reference_Valido(200)
#define DEFINED_GET_TOGGLE_MORSETTA3					Check_Reference_Valido(201)
#define DEFINED_GET_TOGGLE_MORSETTA4					Check_Reference_Valido(202)

#define MORSETTA1_APRI									Write_IO(203)
#define MORSETTA1_CHIUDI								Write_IO(204)
#define MORSETTA2_APRI									Write_IO(205)
#define MORSETTA2_CHIUDI								Write_IO(206)
#define MORSETTA3_APRI									Write_IO(207)
#define MORSETTA3_CHIUDI								Write_IO(208)
#define MORSETTA4_APRI									Write_IO(209)
#define MORSETTA4_CHIUDI								Write_IO(210)

#define DEFINED_MORSETTA1_APRI							Check_Reference_Valido(203)
#define DEFINED_MORSETTA2_APRI							Check_Reference_Valido(205)
#define DEFINED_MORSETTA3_APRI							Check_Reference_Valido(207)
#define DEFINED_MORSETTA4_APRI							Check_Reference_Valido(209)

#define CHECK_MORSETTA1_APERTA							Check_IO(203)
#define CHECK_MORSETTA2_APERTA							Check_IO(205)
#define CHECK_MORSETTA3_APERTA							Check_IO(207)
#define CHECK_MORSETTA4_APERTA							Check_IO(209)

//Controllo bypass segnali YUMI TRS
#define GET_BARRIERE_INTRUSE 							Read_IO(211)
#define DEFINED_GET_BARRIERE_INTRUSE					Check_Reference_Valido(211)

#define BYPASS_PEDALE_ON								Write_IO(212)
#define BYPASS_PEDALE_OFF								Write_NOT_IO(212)
#define BYPASS_BARRIERE_INTRUSE_ON						Write_IO(213)	
#define BYPASS_BARRIERE_INTRUSE_OFF						Write_NOT_IO(213)

//Gestione satinatrice come motore
#define	SAT_MOTORE_ON		Write_IO(214)
#define	SAT_MOTORE_OFF		Write_IO(215)
#define DEFINED_SAT_MOTORE	Check_Reference_Valido(214)

//Spray aggiuntivi
#define	SPRAY2_LIQUIDO_ON	Write_IO(216)
#define	SPRAY2_LIQUIDO_OFF	Write_IO(217)
#define	SPRAY2_LIQUIDO_TOGGLE	Toggle_IO2(216,217)
#define DEFINED_SPRAY2_LIQUIDO (Check_Reference_Valido(216) && Check_Reference_Valido(217))

#define	SPRAY2_ARIA_ON		Write_IO(218)
#define	SPRAY2_ARIA_OFF		Write_IO(219)
#define	SPRAY2_ARIA_TOGGLE	Toggle_IO2(218,219)
#define DEFINED_SPRAY2_ARIA (Check_Reference_Valido(218) && Check_Reference_Valido(219))

#define	SPRAY3_LIQUIDO_ON	Write_IO(220)
#define	SPRAY3_LIQUIDO_OFF	Write_IO(221)
#define	SPRAY3_LIQUIDO_TOGGLE	Toggle_IO2(220,221)
#define DEFINED_SPRAY3_LIQUIDO (Check_Reference_Valido(220) && Check_Reference_Valido(221))

#define	SPRAY4_LIQUIDO_ON	Write_IO(222)
#define	SPRAY4_LIQUIDO_OFF	Write_IO(223)
#define	SPRAY4_LIQUIDO_TOGGLE	Toggle_IO2(222,223)
#define DEFINED_SPRAY4_LIQUIDO (Check_Reference_Valido(222) && Check_Reference_Valido(223))

#define	SPRAY4_ARIA_ON		Write_IO(224)
#define	SPRAY4_ARIA_OFF		Write_IO(225)
#define	SPRAY4_ARIA_TOGGLE	Toggle_IO2(224,225)
#define DEFINED_SPRAY4_ARIA (Check_Reference_Valido(224) && Check_Reference_Valido(225))

#define	VALVOLA_VUOTO2_ON	Write_IO(226)
#define	VALVOLA_VUOTO2_OFF	Write_NOT_IO(226)
#define	VALVOLA_VUOTO2_TOGGLE	Toggle_IO(226)
#define	CHECK_VALVOLA_VUOTO2_ON		Check_IO(226)
#define	CHECK_VALVOLA_VUOTO2_OFF	(!CHECK_VALVOLA_VUOTO2_ON)

#define	VALVOLA_PRESSIONE1_ON	Write_IO(227)
#define	VALVOLA_PRESSIONE1_OFF	Write_NOT_IO(227)
#define	VALVOLA_PRESSIONE1_TOGGLE	Toggle_IO(227)
#define	CHECK_VALVOLA_PRESSIONE1_ON	Check_IO(227)
#define	CHECK_VALVOLA_PRESSIONE1_OFF	(!CHECK_VALVOLA_PRESSIONE1_ON)

#define	VALVOLA_PRESSIONE2_ON			Write_IO(228)
#define	VALVOLA_PRESSIONE2_OFF			Write_NOT_IO(228)
#define	VALVOLA_PRESSIONE2_TOGGLE		Toggle_IO(228)
#define	CHECK_VALVOLA_PRESSIONE2_ON		Check_IO(228)
#define	CHECK_VALVOLA_PRESSIONE2_OFF	(!CHECK_VALVOLA_PRESSIONE2_ON)

#define	CHK_REQ_VUOTO		 			Read_IO(229)
#define GET_TOGGLE_REQ_VUOTO			Read_IO(230)
#define DEFINED_GET_TOGGLE_REQ_VUOTO	Check_Reference_Valido(230)

#define	CHK_SOGLIA1_VUOTO	 Read_IO(231)
#define DEFINED_CHK_SOGLIA1_VUOTO Check_Reference_Valido(231)
#define	CHK_SOGLIA2_VUOTO	 Read_IO(232)
#define DEFINED_CHK_SOGLIA2_VUOTO Check_Reference_Valido(232)

#define	POMPA_VUOTO_ON		Write_IO(233)
#define	POMPA_VUOTO_OFF		Write_NOT_IO(233)
#define CHECK_POMPA_VUOTO_ON Check_IO(233)
#define DEFINED_POMPA_VUOTO_ON	Check_Reference_Valido(233)

#define YUMI_CMD_MORSA1_APRI Read_IO(234)
#define YUMI_CMD_MORSA2_APRI Read_IO(235)
#define DEFINED_YUMI_CMD_MORSA1_APRI	Check_Reference_Valido(234)
#define DEFINED_YUMI_CMD_MORSA2_APRI	Check_Reference_Valido(235)

#define RIPRISTINO_VUOTO_ON	Write_IO(236)
#define RIPRISTINO_VUOTO_OFF Write_NOT_IO(236)
#define DEFINED_RIPRISTINO_VUOTO_ON Check_Reference_Valido(236)

//Canale di emergenza ausiliario implemetato per F2 in laboratorio
#define	CHK_EMERGENZA_AUX	Read_IO(237)

//Reference F25------------------------------------------------------
#define	F25_BARRIERA_OPEN	Write_IO(238) //out_port_barriera |= out_bit_barriera;
#define	F25_BARRIERA_CLOSE 	Write_NOT_IO(238) //out_port_barriera &= (0xffff ^ out_bit_barriera);

#define	F25_MORSA_OPEN		Write_IO(239)//out_port_morsa |= out_bit_morsa;
#define	F25_MORSA_CLOSE 	Write_NOT_IO(239)	//out_port_morsa &= (0xffff ^ out_bit_morsa);
#define	F25_MORSA_TOGGLE 	Toggle_IO(239)	//out_port_morsa &= (0xffff ^ out_bit_morsa);
#define F25_CHECK_MORSA_OPEN		Check_IO(239)

#define	F25_ARIA_ON			Write_IO(240)//out_port_pulizia |= out_bit_pulizia;
#define	F25_ARIA_OFF		Write_NOT_IO(240)//out_port_pulizia &= (0xffff ^ out_bit_pulizia);
#define	F25_ARIA_TOGGLE		Toggle_IO(240)//out_port_pulizia &= (0xffff ^ out_bit_pulizia);
#define F25_CHECK_ARIA_ON	Check_IO(240)

#define	F25_SEMAFORO_ON		Write_IO(241)	//out_port_semaforo &= (0xffff ^ out_bit_semaforo);
#define	F25_SEMAFORO_OFF	Write_NOT_IO(241)//out_port_semaforo |= out_bit_semaforo;

#define	F25_GET_BARRIERE_INTRUSE	Read_IO(242)	//IAX_port & 0x08

#define F25_GET_BARRIERA_APERTA Read_IO(243) 	//if ((in_port_barriera & 0x30) == 0x20)
#define F25_GET_BARRIERA_CHIUSA Read_IO(244)	//if ((in_port_barriera & 0x30) == 0x10) LST &= (0xffff ^ st_barriera);

//Semafori aggiuntivi 4x
#define SEMAFORO_AUX1_ON 								Write_IO(245)
#define SEMAFORO_AUX1_OFF 								Write_NOT_IO(245)

#define SEMAFORO_AUX2_ON 								Write_IO(246)
#define SEMAFORO_AUX2_OFF 								Write_NOT_IO(246)

#define SEMAFORO_AUX3_ON 								Write_IO(247)
#define SEMAFORO_AUX3_OFF 								Write_NOT_IO(247)

#define SEMAFORO_AUX4_ON 								Write_IO(248)
#define SEMAFORO_AUX4_OFF 								Write_NOT_IO(248)
#define SEMAFORO_AUX4_TOGGLE							Toggle_IO(248)

#define DEFINED_SAFETY_POSITION_REACHED_ON				Check_Reference_Valido(249)
#define SAFETY_POSITION_REACHED_ON						Write_IO(249)
#define SAFETY_POSITION_REACHED_OFF						Write_NOT_IO(249)

#define PROBE3D_DW 			Write_IO(250)
#define PROBE3D_UP 			Write_NOT_IO(250)
#define DEFINED_PROBE3D_DW	Check_Reference_Valido(250)
#define DEFINED_PROBE3D_UP	DEFINED_PROBE3D_DW
#define CHKOUT_PROBE3D_DW 	Check_IO(250)
#define CHK_PROBE3D_PRESET	CHK_SENSORE_PRESET


//ATTENZIONE!!!!! AL MOMENTO NUMERO MASSIMO DI REFERENCE = 512


#define	CHK_CAGE_DW					false//Read_IO(371)
#define DEFINED_CHK_CAGE_DW			false//Check_Reference_Valido(371)
#define	CHK_CAGE_UP					false//Read_IO(372)
#define DEFINED_CHK_CAGE_UP			false//Check_Reference_Valido(372)

#define	SET_CAGE_RESET_ON			//Write_IO(369)					//Attiva reset conteggio calibro lineare
#define	SET_CAGE_RESET_OFF			//Write_NOT_IO(369)				//Attiva reset conteggio calibro lineare
#define DEFINED_SET_CAGE_RESET_ON	false//	Check_Reference_Valido(369)
#define CHECK_SET_CAGE_RESET_ON		false//Check_IO(369)

//<fine	file>

#endif
