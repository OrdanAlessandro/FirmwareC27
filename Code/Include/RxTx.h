#ifndef RXTX_H
#define RXTX_H

enum {

 RxTx_dir,		// movimento manuale assi
 RxTx_trq,
 RxTx_opv,
 RxTx_req,
 RxTx_lrq,
 RxTx_jma,
 
 RxTx_sts,		// stato
 
 RxTx_cfi,		// stato fifo
 RxTx_fpt,
 RxTx_nci,
 RxTx_nbi,
 RxTx_iso,
 RxTx_nbk,
 RxTx_nbe,
 
 RxTx_prc,
 
 RxTx_ipa,		// richieste da host
 RxTx_all,
 RxTx_pos,
 RxTx_err,
 RxTx_cks,
 RxTx_enc,
 RxTx_edi,
 RxTx_rid,
 RxTx_cmd,
 RxTx_bch,
 RxTx_Agg_par,			            
 RxTx_Reg_par,
 RxTx_flash,
 RxTx_addr,
 RxTx_erase,
 
 RxTx_xpi,		// posizione iniziale assi
 RxTx_ypi,
 RxTx_zpi,
 RxTx_api,
 RxTx_bpi,
 RxTx_cpi,
 RxTx_dyi,
 
 RxTx_G54,		// posizioni iniziali predefinite
 
 RxTx_xpl,		// dimensione piano
 RxTx_ypl,
 
 RxTx_vxi,		// velocità assi
 RxTx_vxr,
 RxTx_vzi,
 RxTx_vzr,
 RxTx_vlx,
 RxTx_vlz,
 
 RxTx_raf,		// fresa & nebulizzazione
 RxTx_vmf,
 RxTx_vcf,
 RxTx_neb,
 
 RxTx_opt,		// setup
 RxTx_upa,  	// utensile da prelevare per uso accessori
 RxTx_lng,
 RxTx_acs,
 RxTx_flv,		//flag configurazione pompa a vuoto
 RxTx_asw,
 RxTx_cgm,
 RxTx_cmu,
 RxTx_cgd,
 RxTx_csl,
 
 RxTx_ddm,		// dati multi mandrino
 
 RxTx_xsp,		// preset utensile
 RxTx_ysp,
 RxTx_zsp,
 RxTx_asp,
 RxTx_dzs,
 RxTx_mdz,
 RxTx_zam,
 RxTx_Ram,
 RxTx_opp,
 RxTx_tpu,
 
 RxTx_cka,		// controllo allarmi
 RxTx_saz,
 RxTx_maz,
 
 RxTx_ins,		// porte di I/O
 RxTx_iax,
 RxTx_ina,
 RxTx_iav,
 RxTx_saa,
 RxTx_ou1,
 RxTx_ou2,
 RxTx_ru1,
 RxTx_ru2,
 RxTx_of1,
 RxTx_of2,
 RxTx_ipl,
 RxTx_upl,
 RxTx_rpl,
 
 RxTx_ntc,		// cambio utensile
 RxTx_nts,
 RxTx_sdc,
 RxTx_acu,
 RxTx_ciu, 
 RxTx_cil, 
 RxTx_cld,
 RxTx_MCU,
 RxTx_PCU,
 
 RxTx_aar,		// assi di rotazione
 RxTx_cra,        
    			
 RxTx_Rpa,		// ripetizioni
 RxTx_Rip,
 RxTx_npr,
 
 RxTx_cma,		// multi
 RxTx_cmi,
 RxTx_nmi,
 RxTx_rdp,
 RxTx_pxp,
 RxTx_pyp,
 RxTx_pzp,
 
 RxTx_msg,		// invio a Host
 RxTx_seq,
 RxTx_inf,
 
 RxTx_cfa,		// configurazione assi 
 
 RxTx_sTR,		// tavola rotante
 RxTx_csm,
 RxTx_ppm,
 RxTx_dl1,
 RxTx_dl2,
 RxTx_dl3,
 
 RxTx_dst,		// diamantatrice
 RxTx_dcu,
 
 RxTx_exi,		// pos iniziali assi in esecuzione
 RxTx_eyi,
 RxTx_ezi,
 RxTx_eki,
 RxTx_ehi,
 RxTx_eci,
 RxTx_evi,
 RxTx_ewi,
 
 RxTx_vrs,
 RxTx_TTM,
 
 RxTx_xds,		// distanza assi in esecuzione 
 RxTx_yds,
 RxTx_zds,
 RxTx_kds,
 RxTx_hds,
 RxTx_lds,
 
 RxTx_aal,		// allineamento lastre
 RxTx_fal,
 RxTx_cha,
 RxTx_DAL,
 RxTx_DAX,
 RxTx_DAE,
 RxTx_MPL,
 
 RxTx_prb,		// tastatore
 RxTx_cal,
 RxTx_sir,
 RxTx_daa,
 
 RxTx_sat,		// satinatrice
 
 RxTx_PRG,		// programma residente
 RxTx_NSP,		// numero sottoprogrammi
 RxTx_SPR,		// salva prg residenti
 RxTx_RPR,		// richiesta prg
 RxTx_XPR,		// richiesta invio prg

 RxTx_REF,		// reference
 RxTx_NRF,		// set/get numero reference in memoria
 RxTx_REI,		// esegue reference read
 RxTx_REO,		// esegue reference write
 
 RxTx_lca,		// carica anelli
 RxTx_pca,
 RxTx_dca,
 
 RxTx_ycl,		// carica lastra
 
 RxTx_map,		// mappatura
 RxTx_mmc,		// mappatura meccanica
 RxTx_fsa,		// flag spegnimento accessori
 RxTx_ntl,		// n.ro trascina lastre
 RxTx_mre,
 RxTx_mr1,
 RxTx_mr2,
 RxTx_mr3,
 RxTx_mr4,
 RxTx_mr5,
 RxTx_mr6,
 
 RxTx_snf,		// sensore a forcella 
 RxTx_F29,		// parametri F29
 RxTx_clk,
 
 RxTx_m3d,
 RxTx_rfo,
 RxTx_cis,
 
 RxTx_tmr,		// invio o set time counter
 RxTx_tms,		// timer produzione pezzo
 RxTx_tpc,		// timer produzione ciclo
 
 RxTx_pwd,
 RxTx_tpp,
 RxTx_trc,		//tolleranza ricerca centro (allinea lastra)
 RxTx_dbg,		//attivazione debug
 RxTx_eqp,		//equipment
 RxTx_pcl,		//Preset calibro
 RxTx_alm,		//Segnalazione allarmi
 RxTx_al2,
 
 RxTx_via,		//Velocita intersezione assi
 RxTx_mac,		//Massima accelerazione
 RxTx_mdc,		//Massima deviazione
 RxTx_nio,		//Numero schede di IO/PLC
 RxTx_nby,		//Numero byte disponibili in fifo iso
 RxTx_mps,		//Dati matrice posizioni
 RxTx_srq,		//software request
 RxTx_srp,		//software parameter
 RxTx_srs,		//software result
 RxTx_srg,		//software register (imposta o riceve)
 RxTx_srb,		//set software register bit
 RxTx_smb,		//set software register bit mutex
 RxTx_nvs,		//Numero minimo vettori per elaborazione sequenza
 RxTx_nmv,		//Numero minimo vettori per inizio esecuzione
 RxTx_swr,		//Software reset
 RxTx_cst,		//Custom tool
 RxTx_ffi,		//flag fifo iso
 RxTx_flt,		//fault
 RxTx_fls,		//fault_s
 RxTx_flp,		//fault_p
 RxTx_cbx,		//collision box
 RxTx_msh,		//messaggio da host
 RxTx_smp,		//mapping point: setta punto della matrice TST
 RxTx_gmp,		//mapping point: ritorna punto della matrice TST
 RxTx_csp,		//Custom parameter
 RxTx_oid,		//trasmissione order id
 RxTx_cnt,		//contatore cicli cycle counter
 RxTx_atp,		//abilitazioni timer produzione
 RxTx_plg,		//richiesta invio lettura corrente/settaggio calibro 
 
 RxTx_occ,
 RxTx_oci,
 
//Intestatrice F25
RxTx_lst,
RxTx_Asx,
RxTx_Adx,
RxTx_Bsx,
RxTx_Bdx,
RxTx_Hsx,
RxTx_Hdx,
RxTx_F25,

 RxTx_lwt,		//Load wait timeout: timeout in attesa carico
 RxTx_o99,		//Offset XY diamante o lama T99
 RxTx_sfp,		//Safe position
RxTx_end
};

#endif

