//

// movimento manuale assi

segment("seg_msg") char  S_dir[]="dir";
segment("seg_msg") char  S_trq[]="trq";
segment("seg_msg") char  S_opv[]="opv";
segment("seg_msg") char  S_req[]="req";
segment("seg_msg") char  S_lrq[]="lrq";
segment("seg_msg") char  S_jma[]="jma";

// stato

segment("seg_msg") char  S_sts[]="sts";

 // stato fifo

segment("seg_msg") char  S_cfi[]="cfi";
segment("seg_msg") char  S_fpt[]="fpt";
segment("seg_msg") char  S_nci[]="nci";
segment("seg_msg") char  S_nbi[]="nbi";
segment("seg_msg") char  S_iso[]="iso";
segment("seg_msg") char  S_nbk[]="nbk";
segment("seg_msg") char  S_nbe[]="nbe";


segment("seg_msg") char  S_prc[]="prc";

// richieste da host

segment("seg_msg") char  S_ipa[]="ipa";
segment("seg_msg") char  S_all[]="all";
segment("seg_msg") char  S_pos[]="pos";
segment("seg_msg") char  S_err[]="err";
segment("seg_msg") char  S_cks[]="cks";
segment("seg_msg") char  S_enc[]="enc";
segment("seg_msg") char  S_edi[]="edi";
segment("seg_msg") char  S_rid[]="rid";
segment("seg_msg") char  S_cmd[]="cmd";
segment("seg_msg") char  S_bch[]="bch";
segment("seg_msg") char  S_Agg_par[]="Agg_par";
segment("seg_msg") char  S_Reg_par[]="Reg_par";
segment("seg_msg") char  S_flash[]="flash";
segment("seg_msg") char  S_addr[]="addr";
segment("seg_msg") char  S_erase[]="erase_blk";

// posizione iniziale assi

segment("seg_msg") char  S_xpi[]="xpi";
segment("seg_msg") char  S_ypi[]="ypi";
segment("seg_msg") char  S_zpi[]="zpi";
segment("seg_msg") char  S_kpi[]="kpi";
segment("seg_msg") char  S_hpi[]="hpi";
segment("seg_msg") char  S_lpi[]="lpi";
segment("seg_msg") char  S_dyi[]="dyi";

// posizioni iniziali predefinite

segment("seg_msg") char  S_G54[]="G54";

// dimensione piano

segment("seg_msg") char  S_xpl[]="xlp";
segment("seg_msg") char  S_ypl[]="ylp";

// velocità assi

segment("seg_msg") char  S_vxi[]="vxi";
segment("seg_msg") char  S_vxr[]="vxr";
segment("seg_msg") char  S_vzi[]="vzi";
segment("seg_msg") char  S_vzr[]="vzr";
segment("seg_msg") char  S_vlx[]="vlx";
segment("seg_msg") char  S_vlz[]="vlz";

// fresa & nebulizzazione

segment("seg_msg") char  S_raf[]="raf";
segment("seg_msg") char  S_vmf[]="vmf";
segment("seg_msg") char  S_vcf[]="vcf";
segment("seg_msg") char  S_neb[]="neb";

// opzioni

segment("seg_msg") char  S_opt[]="opt";
segment("seg_msg") char  S_upa[]="upa";
segment("seg_msg") char  S_lng[]="lng";
segment("seg_msg") char  S_acs[]="acs";
segment("seg_msg") char  S_flv[]="flv";
segment("seg_msg") char  S_asw[]="asw";
segment("seg_msg") char  S_cgm[]="cgm";
segment("seg_msg") char  S_cmu[]="cmu";
segment("seg_msg") char  S_cgd[]="cgd";
segment("seg_msg") char  S_csl[]="csl";

// multi mandrino

segment("seg_msg") char  S_ddm[]="ddm";

// preset utensile

segment("seg_msg") char  S_xsp[]="xsp";
segment("seg_msg") char  S_ysp[]="ysp";
segment("seg_msg") char  S_zsp[]="zsp";
segment("seg_msg") char  S_asp[]="asp";
segment("seg_msg") char  S_dzs[]="dzs";
segment("seg_msg") char  S_mdz[]="mdz";
segment("seg_msg") char  S_zam[]="zam";
segment("seg_msg") char  S_Ram[]="Ram";
segment("seg_msg") char  S_opp[]="opp";
segment("seg_msg") char  S_tpu[]="tpu";

// controllo allarmi

segment("seg_msg") char  S_cka[]="cka";
segment("seg_msg") char  S_saz[]="saz";
segment("seg_msg") char  S_maz[]="maz";
 
 // porte di I/O
 
segment("seg_msg") char  S_ins[]="ins";
segment("seg_msg") char  S_iax[]="iax";
segment("seg_msg") char  S_ina[]="ina";
segment("seg_msg") char  S_iav[]="iav";
segment("seg_msg") char  S_saa[]="saa";
segment("seg_msg") char  S_ou1[]="ou1";
segment("seg_msg") char  S_ou2[]="ou2";
segment("seg_msg") char  S_ru1[]="ru1";
segment("seg_msg") char  S_ru2[]="ru2";
segment("seg_msg") char  S_of1[]="of1";
segment("seg_msg") char  S_of2[]="of2";
segment("seg_msg") char  S_ipl[]="ipl";
segment("seg_msg") char  S_upl[]="upl";
segment("seg_msg") char  S_rpl[]="rpl";
// cambio utensile

segment("seg_msg") char  S_ntc[]="ntc";
segment("seg_msg") char  S_nts[]="nts";
segment("seg_msg") char  S_sdc[]="sdc";
segment("seg_msg") char  S_acu[]="acu";
segment("seg_msg") char  S_ciu[]="ciu";
segment("seg_msg") char  S_cil[]="cil";
segment("seg_msg") char  S_cld[]="cld";
segment("seg_msg") char  S_MCU[]="mcu";
segment("seg_msg") char  S_PCU[]="pcu";

// assi di rotazione

segment("seg_msg") char  S_aar[]="aar";
segment("seg_msg") char  S_cra[]="cra";

// ripetizioni

segment("seg_msg") char  S_Rpa[]="rpa";
segment("seg_msg") char  S_Rip[]="rip";
segment("seg_msg") char  S_npr[]="npr";

// multi

segment("seg_msg") char  S_cma[]="cma";
segment("seg_msg") char  S_cmi[]="cmi";
segment("seg_msg") char  S_nmi[]="nmi";
segment("seg_msg") char  S_rdp[]="rdp";
segment("seg_msg") char  S_pxp[]="pxp";
segment("seg_msg") char  S_pyp[]="pyp";
segment("seg_msg") char  S_pzp[]="pzp";

// invio a Host

segment("seg_msg") char  S_msg[]="msg";
segment("seg_msg") char  S_seq[]="seq";
segment("seg_msg") char  S_inf[]="inf";

// configurazione assi

segment("seg_msg") char  S_cfa[]="cfa";
 
// tavola rotante

segment("seg_msg") char  S_sTR[]="sTR";
segment("seg_msg") char  S_csm[]="csm";
segment("seg_msg") char  S_ppm[]="ppm";
segment("seg_msg") char  S_dl1[]="dl1";
segment("seg_msg") char  S_dl2[]="dl2";
segment("seg_msg") char  S_dl3[]="dl3";

// diamantatrice

segment("seg_msg") char  S_dst[]="dst";
segment("seg_msg") char  S_dcu[]="dcu";

// pos iniziali assi in esecuzione

segment("seg_msg") char  S_exi[]="exi";
segment("seg_msg") char  S_eyi[]="eyi";
segment("seg_msg") char  S_ezi[]="ezi";
segment("seg_msg") char  S_eki[]="eki";
segment("seg_msg") char  S_ehi[]="ehi";
segment("seg_msg") char  S_eci[]="eci";
segment("seg_msg") char  S_evi[]="evi";
segment("seg_msg") char  S_ewi[]="ewi";

segment("seg_msg") char  S_vrs[]="vrs";
segment("seg_msg") char  S_TTM[]="TTM";

// distanza assi in esecuzione

segment("seg_msg") char  S_xds[]="xds";
segment("seg_msg") char  S_yds[]="yds";
segment("seg_msg") char  S_zds[]="zds";
segment("seg_msg") char  S_kds[]="kds";
segment("seg_msg") char  S_hds[]="hds";
segment("seg_msg") char  S_lds[]="lds";

// allineamento lastre

segment("seg_msg") char  S_aal[]="aal";
segment("seg_msg") char  S_fal[]="fal";
segment("seg_msg") char  S_cha[]="cha";
segment("seg_msg") char  S_DAL[]="DAL";
segment("seg_msg") char  S_DAX[]="DAX";
segment("seg_msg") char  S_DAE[]="DAE";
segment("seg_msg") char  S_MPL[]="MPL";

// tastatore
segment("seg_msg") char  S_prb[]="prb";
segment("seg_msg") char  S_cal[]="cal";
segment("seg_msg") char  S_sir[]="sir";
segment("seg_msg") char  S_daa[]="daa";

// satinatrice
segment("seg_msg") char  S_sat[]="sat";

// sottoprogrammi
segment("seg_msg") char  S_PRG[]="PRG";
segment("seg_msg") char  S_NSP[]="NSP";
segment("seg_msg") char  S_SPR[]="SPR";
segment("seg_msg") char  S_RPR[]="RPR";
segment("seg_msg") char  S_XPR[]="XPR";

// reference
segment("seg_msg") char  S_REF[]="REF";
segment("seg_msg") char  S_NRF[]="NRF";
segment("seg_msg") char  S_REI[]="REI";
segment("seg_msg") char  S_REO[]="REO";

// carica anelli

segment("seg_msg") char  S_lca[]="lca";
segment("seg_msg") char  S_pca[]="pca";
segment("seg_msg") char  S_dca[]="dca";

 // carica lastra
 
segment("seg_msg") char  S_ycl[]="ycl";
 

 // mappatura
 
segment("seg_msg") char  S_map[]="map";
segment("seg_msg") char  S_mmc[]="mmc";
segment("seg_msg") char  S_fsa[]="fsa";
segment("seg_msg") char  S_ntl[]="ntl";
segment("seg_msg") char  S_mre[]="mre";
segment("seg_msg") char  S_mr1[]="mr1";
segment("seg_msg") char  S_mr2[]="mr2";
segment("seg_msg") char  S_mr3[]="mr3";
segment("seg_msg") char  S_mr4[]="mr4";
segment("seg_msg") char  S_mr5[]="mr5";
segment("seg_msg") char  S_mr6[]="mr6";

segment("seg_msg") char  S_snf[]="snf";
segment("seg_msg") char  S_F29[]="F29";
segment("seg_msg") char  S_clk[]="clk";


segment("seg_msg") char  S_m3d[]="m3d";
segment("seg_msg") char  S_rfo[]="RFO";
segment("seg_msg") char  S_cis[]="cis";
segment("seg_msg") char  S_tmr[]="tmr";
segment("seg_msg") char  S_tms[]="tms";
segment("seg_msg") char  S_tpc[]="tpc";
segment("seg_msg") char  S_pwd[]="pwd";
segment("seg_msg") char  S_tpp[]="tpp";
segment("seg_msg") char  S_trc[]="trc";
segment("seg_msg") char  S_dbg[]="dbg";
segment("seg_msg") char  S_eqp[]="eqp";
segment("seg_msg") char  S_pcl[]="pcl";
segment("seg_msg") char  S_alm[]="alm";
segment("seg_msg") char  S_al2[]="al2";
segment("seg_msg") char  S_via[]="via";
segment("seg_msg") char  S_mac[]="mac";
segment("seg_msg") char  S_mdc[]="mdc";
segment("seg_msg") char  S_nio[]="nio";
segment("seg_msg") char  S_nby[]="nby";
segment("seg_msg") char  S_mps[]="mps";
segment("seg_msg") char  S_srq[]="srq";
segment("seg_msg") char  S_srp[]="srp";
segment("seg_msg") char  S_srs[]="srs";
segment("seg_msg") char  S_srg[]="srg";
segment("seg_msg") char  S_srb[]="srb";
segment("seg_msg") char  S_smb[]="smb";
segment("seg_msg") char  S_nvs[]="nvs";
segment("seg_msg") char  S_nmv[]="nmv";
segment("seg_msg") char  S_swr[]="swr";
segment("seg_msg") char  S_cst[]="cst";
segment("seg_msg") char  S_ffi[]="ffi";
segment("seg_msg") char  S_flt[]="flt";
segment("seg_msg") char  S_fls[]="fls";
segment("seg_msg") char  S_flp[]="flp";
segment("seg_msg") char  S_cbx[]="cbx";
segment("seg_msg") char  S_msh[]="msh";
segment("seg_msg") char  S_smp[]="smp";
segment("seg_msg") char  S_gmp[]="gmp";
segment("seg_msg") char  S_csp[]="csp";	///Custom parameters
segment("seg_msg") char  S_oid[]="oid";
segment("seg_msg") char  S_cnt[]="cnt";
segment("seg_msg") char  S_atp[]="atp"; //Abilitazioni Timer produzione
segment("seg_msg") char  S_plg[]="plg";

segment("seg_msg") char  S_occ[]="occ";
segment("seg_msg") char  S_oci[]="oci";

segment("seg_msg") char  S_lst[]="lst";
segment("seg_msg") char  S_Asx[]="Asx";
segment("seg_msg") char  S_Adx[]="Adx";
segment("seg_msg") char  S_Bsx[]="Bsx";
segment("seg_msg") char  S_Bdx[]="Bdx";
segment("seg_msg") char  S_Hsx[]="Hsx";
segment("seg_msg") char  S_Hdx[]="Hdx";
segment("seg_msg") char  S_F25[]="F25";
segment("seg_msg") char  S_lwt[]="lwt";	//Timeout attesa carico
segment("seg_msg") char  S_o99[]="o99";
segment("seg_msg") char  S_sfp[]="sfp";
// --------------------------------------------  

segment("seg_msg") char* cmd_usb_tot[]={

 S_dir,	// movimento manuale assi
 S_trq,
 S_opv,
 S_req,
 S_lrq,
 S_jma,
 
 S_sts,	// stato
 
 S_cfi,	// stato fifo
 S_fpt,
 S_nci,
 S_nbi,
 S_iso,
 S_nbk,
 S_nbe,
 
 S_prc,
 
 S_ipa,	// richieste da host
 S_all,
 S_pos,
 S_err,
 S_cks,
 S_enc,
 S_edi,
 S_rid,
 S_cmd,
 S_bch,
 S_Agg_par,
 S_Reg_par,
 S_flash,
 S_addr,
 S_erase,
 
 S_xpi,	// posizione iniziale assi
 S_ypi,
 S_zpi,
 S_kpi,
 S_hpi,
 S_lpi,
 S_dyi,
 
 S_G54,	// posizioni iniziali predefinite
 
 S_xpl,	// dimensione piano
 S_ypl,
 
 S_vxi,	// velocità assi
 S_vxr,
 S_vzi,
 S_vzr,
 S_vlx,
 S_vlz,
 
 S_raf,	// fresa & nebulizzazione
 S_vmf,
 S_vcf,
 S_neb,
 
 S_opt,	// opzioni
 S_upa,	// utensile da prelevare per uso accessori
 S_lng,
 S_acs,
 S_flv,
 S_asw,
 S_cgm,
 S_cmu,
 S_cgd,
 S_csl,
 
 S_ddm,		// dati multi mandrino
 
 S_xsp,	// preset utensile
 S_ysp,
 S_zsp,
 S_asp,
 S_dzs,
 S_mdz,
 S_zam,
 S_Ram,
 S_opp,
 S_tpu,
 
 S_cka,		// controllo allarmi
 S_saz,
 S_maz,
 
 S_ins,		// porte di I/O
 S_iax,
 S_ina,
 S_iav,
 S_saa,
 S_ou1,
 S_ou2,
 S_ru1,
 S_ru2,
 S_of1,
 S_of2,
 S_ipl,
 S_upl,
 S_rpl,
 
 S_ntc,		// cambio utensile
 S_nts,
 S_sdc,
 S_acu,
 S_ciu,
 S_cil,
 S_cld,
 S_MCU,
 S_PCU,
 
 S_aar,	// assi di rotazione
 S_cra,
 
 S_Rpa,	// ripetizioni
 S_Rip,
 S_npr,
 
 S_cma,	// multi
 S_cmi,
 S_nmi,
 S_rdp,
 S_pxp,
 S_pyp,
 S_pzp,
 
 S_msg,	// invio a Host
 S_seq,
 S_inf,
 
 S_cfa,	// configurazione assi
 
 S_sTR,	// tavola rotante
 S_csm,
 S_ppm,
 S_dl1,
 S_dl2,
 S_dl3,
 
 S_dst,	// diamantatrice
 S_dcu,
 
 S_exi,	// pos iniziali assi in esecuzione
 S_eyi,
 S_ezi,
 S_eki,
 S_ehi,
 S_eci,
 S_evi,
 S_ewi,
 
 S_vrs,
 S_TTM,
 
 S_xds,	// distanza assi in esecuzione
 S_yds,
 S_zds,
 S_kds,
 S_hds,
 S_lds,
 
 S_aal,	// allineamento lastre
 S_fal,
 S_cha,
 S_DAL,
 S_DAX,
 S_DAE,
 S_MPL,
 
 S_prb,		// tastatore
 S_cal,
 S_sir,
 S_daa,
 
 S_sat,		// satinatrice
 
 S_PRG,	// programma residente
 S_NSP,
 S_SPR,
 S_RPR,
 S_XPR,
 
 S_REF,	// reference
 S_NRF,	// set/get numero reference in memoria
 S_REI,
 S_REO,
 
 S_lca,	// carica anelli
 S_pca,
 S_dca,
 
 S_ycl,		// carica lastra
 
 S_map,		// mappatura
 S_mmc,		// mappatura meccanica
 S_fsa,		// flag spegnimento accessori
 S_ntl,		// n.ro trascina lastre
 S_mre,
 S_mr1,
 S_mr2,
 S_mr3,
 S_mr4,
 S_mr5,
 S_mr6,
 
 S_snf,
 S_F29,
 S_clk,
 
 S_m3d,
 S_rfo,
 S_cis,
 S_tmr,
 S_tms,
 S_tpc,
 S_pwd,
 S_tpp,
 S_trc,
 S_dbg,
 S_eqp,
 S_pcl,
 S_alm,
 S_al2,
 S_via,
 S_mac,
 S_mdc,
 S_nio,
 S_nby,
 S_mps,
 S_srq,	//software request
 S_srp, //software request parameter
 S_srs,	//software result
 S_srg,	//set/request software register
 S_srb,	//set software register bit
 S_smb,	//set software register bit mutex
 S_nvs,
 S_nmv,
 S_swr,
 S_cst,
 S_ffi,	//flag fifo iso
 S_flt, //fault
 S_fls,	//fault_s
 S_flp,	//fault_p
 S_cbx, //collision box
 S_msh,	//messaggio da host
 S_smp,	//set mapping point (tastatura): imposta punto della matrice TST
 S_gmp,	//get mapping point (tastatura): ritorna punto della matrice TST
 S_csp,	//custom parameter	
 S_oid,
 S_cnt,
 S_atp,
 S_plg, 	//richiesta invio lettura corrente/settaggio calibro 
 S_occ,
 S_oci,
 S_lst,		//Parametri intestatrice F25
 S_Asx,
 S_Adx,
 S_Bsx,
 S_Bdx,
 S_Hsx,
 S_Hdx,
 S_F25,
 S_lwt,
 S_o99,
 S_sfp
};



segment("seg_msg") char	xer_fmt[]="\\xer=%.3f\r\n";
segment("seg_msg") char	comet_fmt[]="COMET\r\\nby=%i\r";
segment("seg_msg") char	prb_fmt[]="\\%s=%i,%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%.3f\r\n";
segment("seg_msg") char	lca_fmt[]="\\%s=%.3f,%.3f,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	par_fmt[]="\\%s=%.3f,%.3f,%i,%.3f,%i,%.3f\r\n";
segment("seg_msg") char	cfa_fmt[]="\\%s=%i,%i,%i,%.3f,%.3f,%g,%i,%i,%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	dst_fmt[]="\\%s=%.3f,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	dcu_fmt[]="\\%s=%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	map_fmt[]="[%d]	x=%.3f y=%.3f z=%.3f";
segment("seg_msg") char	mcu_fmt[]="\\%s=%i,%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%i,%i\r\n";
segment("seg_msg") char	ddm_fmt[]="\\%s=%i,%i,%i,%i,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	vct_fmt[]="[%.4d] %.f,%.f,%.f Lx %.3f Ly %.3f Dx %.3f Dy %.3f Cx %.3f Cy %.3f";
segment("seg_msg") char	mpl_fmt[]="\\%s=%i,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	dal_fmt[]="\\%s=%i,%i,%i,%.3f,%.3f,%.3f\r\n";
segment("seg_msg") char	snf_fmt[]="\\%s=%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%.3f\r\n";
segment("seg_msg") char	mlc_fmt[] = "\\mlc=r%d z%.3f\r\n";
segment("seg_msg") char	gmp_fmt[] = "\\%s=%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\r";


// eof
