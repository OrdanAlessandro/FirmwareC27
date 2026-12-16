# Accessori

`AC_accessori.c` è l'unico file compilato: include gli altri `AC_*.c` (Preset, Spindle, Lastra, cambio_ut, probe, diamantatrice, lama, carica_lastra, cambio_anelli, Satinatrice, Custom_tool, pompa_vuoto, iF25, Probe3D). Un nuovo accessorio = nuovo `AC_xxx.c` + `#include` in `AC_accessori.c`, non una voce nel progetto.
`AC_controllo_morse.c` è **eliminato** (funzioni obsolete): non reintrodurlo; `Controllo_morse` e `cm_*` restano in `Define.h`/`Data_C.c` come residui.

## Configurazione

Gli accessori presenti sono scelti da parametri macchina in flash, in `Define.h`:

- `acs` (bitmask accessori: `Tastatore`, `Satinatrice`, `Cambio_anelli`, `Pompa_vuoto`, `Carica_lastra*`, `Morse_pneumatiche`...)
- `cgm` (gruppo mandrino: `TGM_MONO/ATC/MULTI/MULTI_PNEU`)
- `cmu` (magazzino utensili: `TMU_STD/GS/DS/VPE`)
- `cgd` (diamantatrice: `GD_DIASTD_C/A/B`, `GD_DIACU`, `GD_DIALAMA`)
- `csl` (tipo macchina: `CSL_F25`, `CSL_F29`, `CSL_CL`, `CSL_F1TRS`, `CSL_F1TRM`)

Ogni accessorio è un modulo con proprio stato (`cm_stato_*`, `cm_fase_*`, ecc.) e viene aggiornato da `Polling()`.

## Regole di modifica

- Gli I/O si accedono solo con le macro di `Reference.h` (`CHK_*`, `*_ON/OFF`), mai con indirizzi porta, salvo moduli già così.
- I valori `_R` (copia runtime) e quelli salvati vanno tenuti allineati (es. `nud = nud_R = tool`).
- Il sollevamento/abbassamento mandrini e lama: `Gruppo_Mandrino(GM_*)` con flag `GM_ARRESTO`, `GM_ARRESTO_ACS`, `GM_START`, `GM_PAUSA`, `GM_ALLARME`. **Zona di sicurezza**: non cambiare senza conferma.
- Preset utensile: reset integrità gestito da `M709` del sottoprogramma `M_PRESET_UT`.
- Probe: `Probe.asm` e `AC_probe.c`, `AC_Probe3D.c` condividono segnali (`BITPROBE3D`, `SENSZDW`).

## Attenzione

- Su macchine TRS (`CSL_F1TRS/F1TRM`) T4 è anche la lama (release 2025-12-01): non sollevarla insieme ai mandrini.
- I timeout dei sensori (es. attesa 500 ms su `CageUp` senza sensore UP, `CHK_CAGE_UP/DW`) sono stati oggetto di bug: verificare le condizioni quando si toccano le sequenze.
- Alcune funzioni sono usate dall'interrupt (flag `cage_*`, `_pos_intermedia_cage`): non cambiare nomi o tipi senza controllare gli `.asm`.

## Da chiarire

- Elenco accessori realmente in uso (alcuni file sono quasi vuoti, es. `AC_caricatore_yumi.c` non è nel progetto).
- Relazione tra `acs`, `E_acs`/`X_acs` (commento in `Define.h` ~riga 1853).
