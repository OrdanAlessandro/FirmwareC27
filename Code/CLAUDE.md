# Code – Architettura software

Vedi regole generali nel `CLAUDE.md` di radice (soprattutto: **asm e parti critiche solo con consenso esplicito**).

## Flusso generale

- `Main.c` è una **macchina a stati con `goto`**: `sNULLO` → `sGOHOME` → `sJOG`/run, `sEMERGENZA`, ecc. Ogni stato fa `SetStato(...)` e cicla chiamando `Polling()`.
- Le richieste arrivano tramite variabili globali (`request`, `request_alm`, `sw_request`/`sw_result`, `Fault`, `Fault_s`, `Fault_p`): cambiare stato significa impostare queste e fare `goto`, non chiamare funzioni di stato.
- `Polling()` (in `Comunicazione/Usb_C.c`) è chiamata da tutti gli stati: FSB, USB, tastiera, console, display, menu, PLC Modbus, allarmi, accessori. **Non inserire attese bloccanti** nei rami che ci passano; usare `Delay_Msec` solo dove già usato.
- All'avvio `Start_Up()` (in `Main_funct.c`) azzera tutta l'area parametri (`&xpi`…`&cksumm`) prima di leggere la flash, per evitare che i controlli di accessori non presenti scattino.

## Interrupt e assembly

- Tabella vettori in `Bolina.asm`. L'interrupt attivo e importante è il **timer ad alta priorità `TMZHI` → `timer_int`**: incrementa `time_counter`, scrive gli impulsi motori sulla CPLD (porte `P1X`…, accoppiamento assi X+B, Y+C, Z+V, A+W) e chiama le routine di Run, Jog, Encoder, Probe, filtro GB. Esce con `_exit_int`.
- In `timer_int` si lavora sui registri alternativi (`mode1 SRRFL/SRRFH/SRD1L...`); `STKY` viene salvato. **Non cambiare la durata o l'ordine** senza consenso: ogni modifica incide sulla frequenza degli impulsi.
- La variante macchina (`csl_asm`, copia in asm di `csl`) cambia il mapping impulsi: `CSL_F1TRM` sposta V su Y e W su Z con CPLD diversa.
- Varianti di `Run.asm`: `_Run_int` ha rami per asse (X/Y/Z/A/B/C/V/W) e per interpolazione circolare. Un nuovo asse o movimento implica modifiche asm: **segnalare**.
- File asm: `Bolina` (vettori, `timer_int`), `Run`, `Jog`, `Gohome`, `Axes`, `Encoder`, `Probe`, `GB_filtro` (filtro calibro/compressione), `Flash`, `Kb`, `Usb`, `Modbus`, `Data` (variabili interne), `Extern` (`.extern`).
- Variabili condivise C ↔ asm: vedi `Include/CLAUDE.md` (sezione "Variabili condivise con asm").

## Build a unità: file inclusi dai padri

Questi `.c` **non sono compilati da soli**: sono inclusi con `#include "x.c"` dal padre, che è l'unico a comparire nel progetto. Un nuovo `.c` in queste cartelle va aggiunto con un `#include` nel padre (e non nella lista dei sorgenti).

| Padre (compilato) | File inclusi |
|---|---|
| `Main.c` | `Main_funct.c` |
| `Iso/Get_iso.c` | `Elab_iso`, `Exec_iso`, `Int_lineare_iso`, `Int_circolare_iso`, `Int_elicoidale_iso`, `Analisi_iso`, `Rtn_iso`, `M200`, `PosAssi`, `Limiti` |
| `Menu/Menuh.c` | `msg_menu`, `msg_allarme`, `menu_JOG`, `menu_CU`, `menu_PRESET` |
| `Accessori/AC_accessori.c` | `AC_Preset`, `AC_Spindle`, `AC_Lastra`, `AC_cambio_ut`, `AC_probe`, `AC_diamantatrice`, `AC_lama`, `AC_carica_lastra`, `AC_cambio_anelli`, `AC_Satinatrice`, `AC_Custom_tool`, `AC_pompa_vuoto`, `AC_iF25`, `AC_Probe3D` |
| `Comunicazione/Usb_C.c` | `msg_usb.c` |

Conseguenze: i simboli `static`/le definizioni sono condivisi nell'unità; un include dimenticato o ripetuto dà errori di ridefinizione. Le dipendenze nel `.mak` elencano i file inclusi come dipendenze del padre. `AC_controllo_morse.c` è stato eliminato (funzioni obsolete): non reintrodurlo.

## Altre cartelle

- `Hardware/`: `Flash_C.c` (flash, parametri, FW update), `Motori.c`, `Routine_fsb.c` (bus FSB), `Routine_lcd.c`.
- `Stati/`: `Gohomeh.c`, `Jogh.c`. `Quadri/`: schermate posizione/velocità.
- `Menu/`: i testi sono in 4 lingue (`_it`, `_in`, `_sp`, terza/quarta lingua con `_td`/`_te` spesso vuota): ogni `txt_*` ha le quattro varianti nell'array, e le righe LCD sono di **16 o 32 caratteri** (righe di riferimento `0123456789ABCDEF...` nei commenti): rispettare la lunghezza.
- `Utility/`: matematica 3D (`V3`, `V9`, `Matrix`, `Quaternion`, `Plane`, `Arc3`, `Circle3`), `Reference.c` (lettura/scrittura I/O configurabile), `Subprogram.c` (interprete sottoprogrammi, circa 150 KB) con relativo `Subprogram.h`.

## Sottoprogrammi (`Subprogram.c`) e comandi M

- I sottoprogrammi sono sequenze di comandi interpretate (`CMD_IF`, `CMD_JMP`, ...). `M200.c` gestisce i programmi M200 (`NUM_PROG_M200` = 10) con comandi `M701`+ (elenco nel commento in testa a `M200.c`).
- ID dei sottoprogrammi di sistema in `Define.h` (es. `M_PRESET_UT 9008`).
- Un nuovo comando M richiede aggiornare: implementazione, elenco nel commento di `M200.c`, eventuale controllo in `Subprogram.c`, release notes.

## Attenzione

- Overflow e conversioni: `double` = 32 bit, quindi precisione ridotta nei calcoli 3D accumulati.
- Dati condivisi con l'interrupt: variabili in `seg_dmda1` e flag come `flag_run_int`, `flag_move`: non scriverle da C senza capire quando l'ISR le legge.
- Inversioni di segno degli assi ABCVW sono state fonte di bug (release notes 2026-09-04): controllare il segno quando si tocca la cinematica.
- Controlli di sicurezza (`chk_emergenza`, `chk_selettore`, `chk_drive`, `chk_encoder`, `chk_pressione`, `chk_user`) vengono passati ai sottoprogrammi: non rimuoverli per far funzionare un test.

## Da chiarire

- Significato esatto delle terze/quarte lingue (`_sp`, `_td`/`_te`) e lingue effettivamente supportate dall'host.
- Quali routine asm sono realmente eseguite a ogni tick di `timer_int` e con che frequenza (`SEC` = 66 MHz in `Bolina.h`).
