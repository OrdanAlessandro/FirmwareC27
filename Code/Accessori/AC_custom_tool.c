
segment("pm_sdram") int CustomToolUp(int itool){
	//Controllo bontà utensile
	if(itool<0 || itool>=NUM_CUSTOM_TOOL) return Fault;
	
	if(custom_tool[itool].ireference_up)
		Write_IO(custom_tool[itool].ireference_up-1);
		
	return Fault;
}


segment("pm_sdram") int CustomToolDw(int itool){
	//Controllo bontà utensile
	if(itool<0 || itool>=NUM_CUSTOM_TOOL) return Fault;
	
	if(custom_tool[itool].ireference_dw)
		Write_IO(custom_tool[itool].ireference_dw-1);
		
	return Fault;
}

segment("pm_sdram") int CustomToolOff(int itool,bool cmd_up){
	
	//Controllo bontà utensile
	if(itool<0 || itool>=NUM_CUSTOM_TOOL) return Fault;
	
	//Up
	if(cmd_up) CustomToolUp(itool);

	//Controllo stato accensione
	if(!stato_custom_tool[itool]) return Fault;
	
	//Controllo sottoprogramma spegnimento
	if(custom_tool[itool].isubprogram_off){
		int id_subprogram=9000+custom_tool[itool].isubprogram_off;
		SUBPROGRAM_DATA * subp_data = Subprogram_GetData(id_subprogram);
		int (*funct)(SUBPROGRAM_DATA *) = Subprogram_GetRunFunction(id_subprogram);
		if(subp_data && funct)
			Subprogram_Start(id_subprogram,
				subp_data,
				funct,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
	}
					
	stato_custom_tool[itool] = 0;
						
	return Fault;
	
}


segment("pm_sdram") int CustomToolOn(int itool){
	//Controllo bontà utensile
	if(itool<0 || itool>=NUM_CUSTOM_TOOL) return Fault;

	//Controllo stato accensione
	if(stato_custom_tool[itool]) return Fault;
	
	//Controllo sottoprogramma accensione
	if(custom_tool[itool].isubprogram_on){
		int id_subprogram=9000+custom_tool[itool].isubprogram_on;
		SUBPROGRAM_DATA * subp_data = Subprogram_GetData(id_subprogram);
		int (*funct)(SUBPROGRAM_DATA *) = Subprogram_GetRunFunction(id_subprogram);
		if(subp_data && funct)
			Subprogram_Start(id_subprogram,
				subp_data,
				funct,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true);
	}
	
	//Down
	CustomToolDw(itool);
					
	stato_custom_tool[itool] = 1;
						
	return Fault;
}


segment("pm_sdram") int CustomToolPreset(int itool){
	//Controllo bontà utensile
	if(itool<0 || itool>=NUM_CUSTOM_TOOL) return Fault;
	
	if(CustomToolOff(itool,false)) return Fault;

	//Down
	CustomToolDw(itool);
	
	
	
	//Controllo sottoprogramma preset
	if(custom_tool[itool].isubprogram_preset){
		int id_subprogram=9000+custom_tool[itool].isubprogram_preset;
		SUBPROGRAM_DATA * subp_data = Subprogram_GetData(id_subprogram);
		int (*funct)(SUBPROGRAM_DATA *) = Subprogram_GetRunFunction(id_subprogram);
		
		if(subp_data && funct){
			
			subp_data->fparam = custom_tool[itool].preset;
			
			if(Subprogram_Start(id_subprogram,
				subp_data,
				funct,
				chk_emergenza|chk_selettore|chk_drive|chk_encoder|chk_pressione|chk_user,
				0,0,
				true)){
				
				return Fault;	
			}
			
			//Operazione completata, imposta il preset al valore risultante
			custom_tool[itool].preset = subp_data->fparam;
			
			Send_All(Rid_ct);
			
			custom_tool_R[itool] = custom_tool[itool];
			SalvaParametri(AREA_PARAMETRI_EXT,false);
		}
	}
						
	return Fault;
}
