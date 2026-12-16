# Include – Header comuni

Regola generale: **nessuna modifica a `Bolina.h` (porte CPLD) senza consenso**; per le variabili condivise con l'asm vedi sotto e ricorda che i `.asm` si modificano solo dopo conferma esplicita dell'utente.

## Ruolo dei file

| File | Ruolo |
|---|---|
| `Define.h` | Costanti di configurazione e `#define` globali (config macchina: `cgm`, `cmu`, `cgd`, `acs`; ID sottoprogrammi; `DATA_LOADER`; `COMPACT_MEMORY`; `NUM_CUSTOM_PAR`, `NUM_PROG_M200`). Incluso anche dagli `.asm`: solo `#define` semplici, niente costrutti C. |
| `Bolina.h` | Indirizzi porte CPLD (`SPD`, `OUT1`, `INS`, `INA`, `IAX`, `SAA`, `IAV`), encoder (`EN_XY`…), timer impulsi (`P1X`…), bit segnali. Incluso anche dagli `.asm`. |
| `Structure.h` | Tipi e `struct` (es. `CFG_ASSI`, `POSG`, `SOTTOPROGRAMMA`). |
| `Extern.h` | Dichiarazioni `extern` di **tutte** le variabili globali C. Include `Structure.h`, `Subprogram.h`, `Utility\V3.h`, `V9.h`, `Matrix.h`. |
| `Prototype.h` | Prototipi di funzione. |
| `Reference.h` | Macro `CHK_*`/`*_ON`/`*_OFF` che mappano I/O **programmabili** su indici numerici di `Read_IO(n)`/`Write_IO(n)` (configurati dal PLC/host in `reference_io`). I reference "non programmabili" (es. `CHK_SENSORE_PRESET`) leggono direttamente la porta. |
| `RxTx.h` | `enum` dei messaggi con l'host USB. |
| `Subprogram.h` | Strutture e flag dei sottoprogrammi (flag 0–15 resettati al caricamento, 16–31 mai). |
| `Flash(H2).h` | Mappa aree/blocchi flash (`AREA_*`, `DIM_BLK*`, `Addr_BLK*`). |
| `def21065l.h`, `Def21065.h`, `Sig_glob.h`, `mth_glob.h`, `str_glob.h`, `save_reg_i.h` | Header del DSP/ADI. **Non modificare.** |
| `Arc3.h`, `Crc.h` (vuoto) | Copie/segnaposto: gli header attuali delle utility sono in `Code/Utility/`. |

`Reference.h` e i valori di `Read_IO` non sono costanti hardware: gli indici (0, 1, 2…) devono restare stabili perché l'host li configura per numero. **Non rinumerare**, aggiungere in coda.

## Variabili condivise con asm

Due casi:

1. **Variabile definita in asm** (`Data.asm`, segmento `seg_dmda1`: `.var _nome; .global _nome;`). Per usarla in C: `extern` in `Extern.h`; per usarla in altri `.asm`: `.extern _nome;` in `Extern.asm` (organizzato per iniziale).
2. **Variabile definita in C ma usata dall'asm** (es. `csl_asm`): dichiarata in `Data_C.c` con `segment("seg_dmda1")`, `.extern` in `Extern.asm`.

Il nome asm ha il prefisso `_` rispetto al nome C. Il codice interno/dati interni è limitato: non spostare variabili in `seg_dmda1` senza motivo.

**Qualsiasi nuova variabile condivisa richiede toccare un `.asm` → segnalare e chiedere consenso.**

## Regole di modifica

- **Nuova variabile globale C**: definizione in `Variabili/Data_C.c` (runtime) o `Parms.c` (persistente, vedi `Variabili/CLAUDE.md`), `extern` in `Extern.h`, ordine alfabetico a blocchi.
- **Nuova funzione**: prototipo in `Prototype.h` (compilazione con `-warn-protos`).
- **Nuovo messaggio host**: voce in `RxTx.h`, **stringa corrispondente in `msg_usb.c` nello stesso ordine** (la tabella dei nomi segue l'ordine dell'enum), gestione in `Usb_C.c`. Aggiungere in fondo all'enum, non in mezzo (il PC usa gli stessi nomi, l'ordine è la corrispondenza).
- **Nuovo reference I/O**: macro in `Reference.h` con un nuovo indice; documentare lato host.
- **Nuova struttura**: `Structure.h`; se finisce in flash, vedi la checklist parametri.
- Gli header includono altri header con path relativi diversi (`..\Utility\V3.h`): non cambiare la struttura delle cartelle.

## Attenzione

- Dipendenze nel `.mak`: una modifica a un header ricompila quasi tutto; verificare che il build completo sia pulito (nessun nuovo warning di prototipo).
- Le `#define` condivise con gli `.asm` devono essere semplici (il preprocessore asm non è quello C).
- Evitare `.bak` come riferimento: ignorarli.

## Da chiarire

- Confermare che l'ordine di `RxTx.h` e dei nomi in `msg_usb.c` sia davvero 1:1 (dal codice letto sembra di sì).
- Ruolo preciso di `Arc3.h` e `Crc.h` in `Include/` rispetto a `Utility/`.
