#ifndef PROTOTYPE_H
#define PROTOTYPE_H


#include "Subprogram.h"
#include "Structure.h"

//------------------------------------------
//
//				Prototype.h
//
//------------------------------------------



// A ---------------------------------------
void AAS(int request);
void Arresto_Sottoprogrammi_NonBloccanti(void);
bool acq_valore_float(float *dest);
int  acq_valore_int(void);
void agg_nro_vettori(void);
void Aggiornamento_FW(void);
void Aggiorna_Centro_Rotazione(void);
void Aggiorna_Mag_Ut(int torre);
void Aggiorna_parametri_motori(void);
void allarme(void);
int  Allinea_Lastre(int nro_lastra);
void analisi_vettori(void);
void Arresto(void);
void Asse_Fuori_Limite(int Asse, float Valore);
void Attendi_Arresto_Asse(void);
void AsseinHome(int asse);
int	 Abs_Sequenza_Cu(int funct, int tdeposito, int tprelievo);
void AsseinHomeZeroEncoder(int asse,float velocita_ricerca_unita_sec,bool azzera_pos);
void AzzeraPosAsse(int asse);
void AzzeraGiriAsse(int asse);
void AsseinHomeVel(int asse,float vel_ricerca_sensore,float vel_ricerca_zero_encoder);
void AnalizeCurve(bool fine_movimento);
float ApplicaPianoInclinato(float x,float y);
void AzzeraEncoderCalibro(int attesa_ms);
void ImpostaEncoderCalibro(double value);
void ArrestoInerziali(void);
void Azzera_Volantino(void);
void ATTESA_LOAD_ISO_menu(void);
void Azzera_parametri_motori(void);
void ArrestoGruppoMandrino(void);
bool acq_valore_float_ptr(float *dest,char* source);


// B ---------------------------------------
int  Bordo_Foro(int asse, int step);
int Bordo_Foro2(bool ripete,int asse, int step,float ricerca_massima,int additional_alarms_to_check);

// C ---------------------------------------
int  CalcolaScomposizioni(double Xi, double Yi, double Xf, double Yf, double Xc, double Yc, int senso);
int  Cambio_Gruppo_Mandrino(void);
int  Cambio_Ut_ATC(void);
int  Cambio_Ut_Dia(void);
int  Cambio_Ut_Diacu(void);
int  Cambio_Ut_MM(void);
int	 Carica_Lastra(int funct);
int  Check_Allarmi(int flag_emergenza,int flag_pausa);
int  check_fresa_on(void);
int	 Check_Limiti(int Asse, float Valore);
int  Check_Speed(void);
int  Check_Spray(void);
int  Check_Tastatura(void);
int  Check_Pos_Mag(void); 
int  Check_Req_Allineamento(void);
void Check_Ripetizioni_XY(void);
int  Check_Rototavola(void);
void Check_Sequenza(void);
void Check_Sequenza1(void);
int  Check_Setup(void);
int  Check_Vuoto(void);
void CheckSum(char *stringa_cmd);
int  Check_Spindle(void);
int  Check_Stato(int flag);
int  Chiamata_preset(void);
void clear_lcd(void);
void cmd_serial_input(void);
void CONFERMA_menu(void);
void Comunica_FSB(void);
int  Controllo_Automatico_H(int code);
int  Controllo_Integrita_Utensile(void);
void controllo_spazio_decelerazione(void);
float correzioneZ(float x,float y);
void copy_string_lcd(int row, int column, char *buf);
int	 Cambio_Utensile(int funct);
int  CU_deposito_utensile(int torre);
int  CU_prelievo_utensile(int torre);
int  CU_preset_utensile(int torre,float *opt_preset);
int  CU_cambio_utensile(int torre);
int	 CU_Fast_Change(int torre);
int  CU_move_mag(void);
int  CU_preset_all(void);
int	 CU_Attesa_Mag(void);
int	CU_Jog_Function(int req);
int	 Cambio_Anelli(int funct);
void CU_Aggiorna_Dati_Mag(int torre, int flash);
void CheckEncoderOn (int flagAxes);
void CheckEncoderOff(void);
int Check_IO(int nro_io);
void Continua_Sequenza(void);
void ClearPosAssiData(POS_ASSI_DATA *data);
bool Check_Reference_Valido(int nro_io);
int	Abs_Seq_Carica_Lastra(int funct);
int ControlloIntegritaUtensile(int tool,float tolleranza_integrita,bool setta_integrita);
int	Controllo_Utensile(int funct,float *opt_preset);
int CompletaTrasmissioneDatiCalibro(void);
void Clear_Var_Eldata(void);
int Cambio_Ut_MonoMandrino(void);
int CustomToolUp(int itool);
int CustomToolDw(int itool);
int CustomToolOff(int itool,bool cmd_up);
int CustomToolOn(int itool);
int CustomToolPreset(int itool);
int CheckTermineAvvitatura(POS_ASSI_DATA *data);
void ClearFifoIso(bool notify);

// D ---------------------------------------
void dati_interpolazione_lineare(void);
void dati_interpolazione_elicoidale(void);
float ApplicaDataProbing(void);
int  Delay(int dly);
void Delay_Msec(int millisec);
int  Dia_OFF(int mode);
void Dia_Motore_Off(void);
void Diacu_ON_OFF(void);
int	 Dia_Sequenza(int funct);
int	 Diacu_Cambio_Utensile(int tool);
int	 Dia_Abs_Sequenza(int funct);
void Drill_cycle_G81(void);
void Drill_cycle_G83(void);
void Diacu_Arresto(void);
int Diacu_Sensore(void);
void Diacu_Avvio(void);
void DiaSincro_Arresto(bool home);
void Diacu_On(void);
int  Diacu_Off(int mode);
void DiacuLama_Off(void);
void Dia_Azzera_Pos_Assi(int asse);
void Dia_Motore_On(void);
void DiaMotoreOn(float velocita_rpm,float max_rpm,float tempo_avvio_sec);

// E ---------------------------------------
void elabora_dati_iso(void);
void elaborazione_Fattore_velocita(void);
void End_program_chip(void);
void Engraving_Time(void);
void Epi_Update(void);
void ERASE_BLOCK(void);
void esegue_dati_iso(void);
void EraseFlash(void);
int ExitConditionB();
int ExitConditionV();

// F ---------------------------------------
void Feed_Rate(void);
void Find_Residente(void);
void Fine_Sequenza(void);
void FineRun(void);

// G ---------------------------------------
float GetProbePreset(void);
void Gestione_Led( int led, int stato);
void Gestione_Menu(void);
void Get_Iparm(int* parm, int cmd);
void Get_Fparm(float* parm, int cmd);
int  Get_Plc(void);
void Get_Val(void);
void Get_Sparm(char*stringa_cmd,char* parm, int size, int cmd);
int	 Gira_Tubo(void);
int  Gruppo_Mandrino(int flag);
void G14_Coefficienti(void);
void G14_Applica(void);
float Get_Float_Value(char **pnt);
int	GiraTubo_Sequence(int funct);
int GestioneVisualizzazioneAllarmi(void);
void Gestione_Str_Cmd(char *stringa_cmd,int size);
void GestioneAccessori(void);
void GestioneAllarmi(void);

// H ---------------------------------------
void Home_Azzera_Pos_Assi(int asse);
void Home_Distanza_Zero_Encoder(int asse);
int	 Home_Sequence(int funct);

// I ---------------------------------------
void Init_Acc(void);
void Init_Cambio_Anelli(void);
void Init_Carica_Lastra(void);
void Init_FSB(void);
void Init_Data_Vettori(void);
void Init_lcd(void);
void Init_seq_porte(void);
void Init_serial_input(void);
void Init_Pnt_Fifo_Iso(void);
int Init_Pnt_Fifo_Procedure_Iso(int indice_procedura);
void Init_Var_Eldata(void);
void Insert_Vector(int cmd);
void interpolazione_lineare(void);
int Imposta_Gruppo_Mandrino(void);
void Init_USB(void);

// J ---------------------------------------

void JogEnd(void);
void JogStart(void);
void JogClearOffset(void);
int  Jog_handler(void);
void Jog_preset_start(void);
void Jog_control(void);
void Jog_Selezione_Asse(void);
void Jog_Data_Entry(void);
int  Jog_Request(void);
void Jog_Test_Request(void);
void Jog_Calcola_H(void);
int	Jog_Sequence(int funct);
float JogGetOffsetX(void);
float JogGetOffsetY(void);
// K ---------------------------------------


// L ---------------------------------------
void Lcd_to_Host(void);
int  LeggiParametri(void);
int  LeggiParametriLegacy(void);
void Leggi_Residenti(void);
int	 LeggiStringa(char *s, int *fifo_pnt, char *buff, int buff_size);
void Lettura_Console(void);
void Lettura_IO(void);
void Lettura_KB(void);
void Load_Allinea_Lastre(void);
void load_cursor_lcd(int row, int column);
int  Load_Parms();
void Load_Parametri_Motori(void);
void Load_Turret_ACS(void);
int	 Lama_Sequence(int funct);
void Lama_ON_OFF(void);
int  Lama_On(void);
int  Lama_Off(void);
void Lama_Arresto(void);
int Load_ProbeTool(void);

// M ---------------------------------------
void Machine_Time(void);
int  Mappatura(int asse, int step);
int  Mappatura_Lastra(void);
void Msg_to_User( int nro_msg, int tipo_vista, int dato);
int  Multi_Incisione(void);
int  Muove_mag_utensili(int pos);
int	Muovi_Magazzino(int funct, bool bloccante);
void Multiple_Spindle_On(int spindle);
void Motori_init(void);
int	M200_Sequence(int funct,SUBP_AUX_DATA *data);
void MESSAGGIO_menu(void);

// N ---------------------------------------
int	 New_Cambio_Utensile(int funct);
int	 New_Muovi_Magazzino(int funct);


// O ---------------------------------------
void on_vcf_fresa(void);

// P ---------------------------------------
int  Pianox3punti(void);
void Polling(void);;
int  Pos_assi(int cmd);
int  Pos_asse_V(float value);
int  Pos_asse_Z(void);
int  Pos_mag_utensili(int torre);
int  Preset(bool rip, float Zup, float Zlimite,bool aziona_spray);
int  Preset_MMandrino(int nro,float *opt_preset);
int  Preset_Utensile(float pxs, float pys);
int ProgrammazioneFlash(int flash_area);
int  ProbeOnePoint(int flash_area);
void Plc_Handler(bool attesa_risposta);
void Plc_Connect(void);
int  Pos_assi_relativa(int cmd,bool verifica_limiti);
int  PosAssi(POS_ASSI_DATA *data);
int  Pos_assi2(int cmd,int flag_emergenza,int flag_pausa);
int	 PresetMonoMandrino(float *opt_preset);
int PresetCalibro(int gestione_pneumatismo,bool save_flash);
int PresetUtensileStandard(int tool);
int	CU_Preset_All(void);
void PushPosAbs(void);
void PopPosAbs(void);

// R ---------------------------------------
void Req_Muovi_Mag(int pos, int torre);
int  Ripetizioni_XY(void);
int  Ripristino_da_Emergenza(void);
void Rotazione_XY(int Gcode);
int  RT_Delay(int dly);
void Run_control(void);
int  Run_Linear_Gage_Probing(void);
int  Ricerca_Foro(void);
int  Read_IO(int nro_io);
void Ricerca_Zero_Encoder(void);
int Reimposta_Preset_Utensile(void);
void ResetContatoreSicurezza(void);
void Reset_lcd(void);
bool RemoveIsoChar(void);
void RipristinoCanali(void);
void RipristinoCanaliVuoto(int circuiti);
void RotateXY(float *x,float *y);

// S ---------------------------------------
int	strfind(const char* str,const char* to_find,char terminator);
int SalvaParametri(int flash_area,bool saveall);
void Seleziona_Morsa(int pos);
void SendSottoprogrammi(bool separatore_virgola,char *cmd);
void SendSottoprogramma(int numero_programma,char *cmd,bool separatore_virgola);
void SendReference(void);
void Send_All(int flag);
void Send_Dia_Cu(void);
void Send_Dist_Assi(int flag);
void Send_Err_Assi(void);
void Send_Iparm(int dato, int nro_stringa);
void Send_Fparm(float dato, int nro_stringa);
void Send_Iso_Line(void);
void Send_Lastre(void);
void Send_Map(int request);
void Send_MMandrino(int nro);
void Send_Pos_Iniziali(void);
void Send_Mag(int torre);
void Send_Pos_Assi(int flag);
void Send_Preset_Mag(int torre);
void Send_Iplc(int iplc);
void Send_Uplc(int uplc);
void Send_Sparm(char* dato, int nro_stringa);
int  Sequenza_Assi(char *seq, int torre);
void Set_Mov_Min(void);
int  Set_Pneu_Spindle(int spindle);
void Set_Spindle_Speed(void);
void Setup_UART( float DSP_Frequency, float BAUD );
void Set_Mov_Min(void);
void Send_All(int flag);
void Send_Iso_Line(void);
void Specchiatura(void);
void Step_from_Host(void);
void Sinc_Pos_A(int mode,float angle);
void Sinc_Pos_B(int mode,float angle);
void Sinc_Pos_C(int mode,float angle);
void Sinc_Pos_W(int mode,float angle);
void Sinc_Pos_V(int mode,float angle);
void  SincronismoAutomatico(void);
int  Spindle_on(void);
void Spindle_off(void);
int  Spindle_Check_On(void);
void Spray_on(void);
void Spray_ana_on(void);
void Spray_off(void);
void Start_Engraving_Time(void);
void Start_Run(void);
void StartRunVel(float vel_start);
void Start_Up(void);
int  Stato_di_Pausa(int mode);
void StopMovimento(void);
void Satinatrice_ON_OFF(void);
int Satinatrice_On(void);
int Satinatrice_Off(void);
int  Seq_Muovi_Mag(SUBPROGRAM_DATA *subp);
int Seq_Homing(SUBPROGRAM_DATA *subp);
int Seq_Cambio_Utensile(SUBPROGRAM_DATA *subp);
int Seq_Cambio_Anelli(SUBPROGRAM_DATA *subp);
int Seq_M200(SUBPROGRAM_DATA *subp);
int Seq_Dia_CU(SUBPROGRAM_DATA *subp);
int Seq_Jog(SUBPROGRAM_DATA *subp);
int	 strpre(const char* stringa1,const  char* stringa2);
int	 Seq_Cambio_Utensile_GetAbs(int funct, int tdeposito, int tprelievo);
int Sequenza_DiaCU_GetAbs(int funct);
int  Seq_Carica_Lastra(SUBPROGRAM_DATA *subp);
int	Seq_Lama(SUBPROGRAM_DATA *subp);
int	 SqVIndex(int i);
int  Spindle_Check_Delay(void);
int Probe3D_DownOn(void);
int Probe3D_UpOff(void);
void SetFault(int fault_code,int dato);
void SetFaultType(int type,int fault_code,int dato);
void SetFaultFormat(int fault_code,int inizio,char* format,...);
void SetFaultFormatType(int type,int fault_code,int inizio,char* format,...);
int Sequenza_Lama_GetAbs(int funct);
void SetPosAsse(int asse,float pos);
void SendProductionCounters(void);
void SetStato(StatoCN nuovo_stato);
void SkipIsoLine(bool skip_cr);
bool StrEqualNoCase(char const *a, char const *b);
bool StrIsoEqualNoCase(char const *str);

// T ---------------------------------------
void TerminaTrasmissioneFile();
int Toggle_IO2(int on_reference,int off_reference);
int Toggle_IO(int on_reference);
int Toggle_Pneu_Spindle(int spindle);
int TrasmissioneDatiCalibro(void);
void ToggleAperturaCanali(int canale);

// V ---------------------------------------
float VelocitaInterpolata(V9 *pt1,V9 *pt2,int flag_assi,float lunghezza_iso);
int  VerificaParametri(int flash_area,int offset);
int  Verifica_Pulsante_Abilitazione(void);
void Volantino(int dlf);

// W ---------------------------------------
int  Warm_Up(void);
void Write_flash(char byte_prg);
int  Write_Plc(int Device, int Opcode, int Port, int Data);
void write_string_lcd(int row, int column, char *buf, int nchar);
void Write_stringa(char *stringa, int len);
void Write_Video(void);
int Write_IO(int nro_io);
int Write_NOT_IO(int nro_io);
int  Wait_Func(int(*exit_condition)(),int timeout_millisec);
void Write_Analog(int nro_io,int value);
int WaitPosAssiAux(POS_ASSI_DATA *data);
void WriteHostMessage(char *message,...);

// Z ---------------------------------------

void Write_All(int flag);

void Lux_iF25(void);
int  Lux_iF25_Carico(void);

void V9_GetPosAssi(V9* v,int function);
void AzzeraGiri(float *value);
bool NormalizzaPosizioneAsseRotazione(int asse,float angolo);
extern int AsmRound(float value);
void OnPieceCompleted(void);
void OnCycleCompleted(bool check_counter);
void StartRun(void);
void ProductionTimer_Clear(ProductionTimers *data);
int Probe3D_Up(bool check_sensor);
bool Probe3D_Present(void);

void SetPosAbs9(int function,V9 *pos);
void SetPosAbs(int axis,float value);
int Seq_M200_GetAbs(SUBPROGRAM_DATA *subp,V9 *pos,int *move_assi);

int Probe3D_RicercaContattoEx(PROBING_DATA *data_in);
void CheckCalDataFunction(int function);
int	RicercaCilindroProbe(float x,float y,float z,float z_ricerca,float avv_rapido,float raggio_iniziale,float raggio_finale,float *xc,float *yc,float tolleranza,int debug_index);
int RicercaCilindroProbe3D(V3 pos,DatiRicercaContatto params,V3 *out_center,float *out_radius);
int	RicercaForoProbe(float x,float y,float avv_rapido,float raggio_minimo,float raggio_massimo,float *xc,float *yc,float tolleranza,int debug_index,int additional_alarms_to_check);
int RicercaForoProbe3D(V3 pos,DatiRicercaContatto params,V3 *out_center,float *out_radius);

void StopElaborazioneIso(void);
void AvviaElaborazioneIso(void);
int Probe3D_RicercaContatto(POS_ASSI_DATA *data);
bool CalcolaLimitiMovimento(int axis,float offx,float offy,float ptrst,float *lim_inf,float *lim_sup);
bool CheckCollisionBox(const V9 *absPos1,const V9 *absPos2,float offx,float offy,float ptrst,bool setFault);
void UpdateJogAxisLimit(int axis_index);
void UpdatePosIso(int function);
int Subprogram_M200_GetAbs(int funct,SUBP_AUX_DATA *data);
int CancellaParametri(void);
void SetPosAssiData(POS_ASSI_DATA *dst_data,const SUBPROGRAM_DATA *src_subp);
void RicercaSensoreInduttivo(int asse,float vel_ricerca_sensore);
bool GetPortaAperta(void);
bool GetPortaChiusa(void);
void Menu(int menu,int fase);
void MenuParam(int menu,int fase,int param);
void Azzera_Menu(void);
int CageUp(bool check_sensor);
void SetCurrentOrigin(int axes_to_update);
void JogResetDevices(void);
int CageDw(bool check_sensor);
void SetNumeroBlocco(VETTORE* v);
bool GetIsoLine(char *dst_buffer,int dst_size,char *iso_line_ptr);
void HomeAccessori(void);
void LetturaEncoderCalibro(int attesa_ms);
void ClearEncoderCalibro(int attesa_ms);
void InterpolazioneLineare(V9 *dil);
int  InterpolazioneCircolare(V9 *dil,double I_value,double J_value,double K_value);
float ApplicaMappatura(float x,float y);
bool VerificaLimitiSegment(V9 *pt1,V9 *pt2);
void Speed_Limit(int asse, float coseno);
bool VerificaLimitiCircle(V9 *pt1,V9 *pt2,V3* center,float radius,int plane,float Angi,float Angf);
int	 Cambio_Anelli_Sequence_GetAbs(int funct);
int	Seq_Carica_Lastra_GetAbs(int funct);
void Clear_Vettore_Corrente(void);
int Seq_Lama_GetAbs(SUBPROGRAM_DATA *subp,V9 *pos,int *move_assi);
void RecuperoPosizioneZeroEncoder(POS_ASSI_DATA *data, bool send_pos_to_host);
int SalvaResidenti(int flash_area);
void VEL_view_update(void);

#endif


