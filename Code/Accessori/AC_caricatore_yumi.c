

segment("pm_sdram") bool Caricatore_Yumi_Presente(void){
	return ((acs & Caricatore_Yumi)!=0 && YUMI_GET_PRESENZA);
}
