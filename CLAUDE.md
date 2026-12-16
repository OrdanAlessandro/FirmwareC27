# C27 – Firmware controllo CNC (SCNC)

Firmware Faro per controllo numerico su DSP **ADSP-21065L** (SHARC), scritto in C (`cc21k`) e assembly (`easm21k`).
Toolchain: **VisualDSP++ 5.1.2** (`C:\Program Files (x86)\Analog Devices\VisualDSP 5.1.2`).

## Regole d'oro (leggere prima di modificare)

1. **File `.asm`: non modificarli mai senza segnalarlo e ottenere il consenso esplicito dell'utente.** Dire quale file, quale routine e perché, poi attendere il via.
2. **Parti critiche: nessuna modifica senza conferma esplicita dell'utente**:
   - `timer_int` e tutto il codice che gira in interrupt (`Bolina.asm`, `Run.asm`, `Jog.asm`, `Encoder.asm`, `Probe.asm`, `GB_filtro.asm`, `Axes.asm`);
   - gestione emergenza, allarmi e sicurezza (`Allarmi.c`, `Menu/msg_allarme.c`, `chk_*`, `Gruppo_Mandrino`, `CHK_EMERGENZA`);
   - parametri salvati in flash e loro layout (vedi `Code/Variabili/CLAUDE.md`);
   - procedura di aggiornamento firmware (`Hardware/Flash_C.c`, `Aggiornamento_FW`).
3. Non toccare le modifiche non committate esistenti e non annullarle (`git checkout`/`reset`/`stash` vietati senza richiesta).
4. Non inventare: se un comportamento hardware non è chiaro dal codice, chiedere.

## Build e rilascio

- Si compila **dall'IDE VisualDSP++** aprendo `C27.dpj`. Comandi da shell: **da verificare** (esiste `C27.mak`, ma è generato dall'IDE e contiene un solo target alla volta, `C27_Debug`/`C27_Version`).
- Configurazioni nel `.dpj`: `Debug` (output `Debug\C27.dxe`), `Release`, `Version`.
- **Rilascio = configurazione "Version"**: produce `Version\C27.SCNC.ldr`; il post-build esegue `MakeVersion.bat`, che copia il `.ldr` (anche con nome datato `C27_AAAA.MM.GG.SCNC.ldr`) e `RELEASE_NOTES.txt` in `..\..\..\Bin\Firmware\SCNC` e `..\..\..\Inst\Firmware\SCNC` (fuori dal repo).
- `C27.mak`, `C27.dpj`, `C27.pcf` sono **rigenerati/riscritti dall'IDE**: modifiche manuali si perdono. Aggiungere un `.c` al progetto si fa dall'IDE.
- Flag di compilazione C principali: `-proc ADSP-21065L -si-revision 0.3 -double-size-32 -structs-do-not-overlap -no-multiline -warn-protos -I .\Code\Include`. Nota: **`double` è a 32 bit**.
- Memoria: mappa e segmenti in `Bolina.ldf`. Il codice interno è pochissimo (circa 7,5K parole da 48 bit), il resto va in SDRAM (`segment("pm_sdram")`). Esiste `COMPACT_MEMORY` in `Define.h`.
- Artefatti ignorati da git: `*.doj`, `*.dxe`, `*.ldr`, `*.bak`, `Debug/`, `Release/`, `Version/`. I `.bak` in `Code/` si ignorano.

## Mappa cartelle

| Percorso | Contenuto |
|---|---|
| `Code/*.asm`, `Code/Main.c`, `Main_funct.c`, `Allarmi.c` | Cuore: interrupt, loop, stati, allarmi (vedi `Code/CLAUDE.md`) |
| `Code/Include/` | Header comuni (vedi `Code/Include/CLAUDE.md`) |
| `Code/Variabili/` | `Parms.c` (parametri in flash), `Data_C.c` (dati runtime) |
| `Code/Comunicazione/` | USB/host, Modbus PLC |
| `Code/Iso/` | Interprete ISO/G-code ed esecuzione |
| `Code/Accessori/` | Accessori macchina (cambio utensile, preset, probe, lama...) |
| `Code/Menu/`, `Code/Stati/`, `Code/Quadri/` | Menu/display, stati Jog/Gohome, schermate posizione/velocità |
| `Code/Hardware/` | Flash, motori, FSB, LCD |
| `Code/Utility/` | Matematica 3D (V3, V9, Matrix, Quaternion, Plane, Arc3, Circle3), `Subprogram.c`, `Reference.c` |
| `Agenda.txt` | Storico vecchio (intestato C17). **Non aggiornarlo**: le novità vanno in `RELEASE_NOTES.txt` |

## Convenzioni globali

- Sorgenti in **ISO-8859 con CRLF**. Non convertire in UTF-8 e non cambiare i fine riga (attenzione agli accenti: salvare come ISO-8859-1).
- Commenti nuovi in **italiano**. Nomi di simboli, funzioni e variabili restano come nel codice esistente.
- Codice di funzione in SDRAM: `segment("pm_sdram")`; dati: `segment("dm_sdram")` (runtime), `segment("seg_par")` (parametri), `segment("seg_msg")` (testi), `segment("seg_dmda1")` (memoria interna, condivisa con asm).
- Molti `.c` sono inclusi da un file padre (`#include "xxx.c"`) e non compilati da soli: vedi `Code/CLAUDE.md`.

## Release notes (`RELEASE_NOTES.txt`)

Ogni modifica funzionale va registrata, **in inglese**, con voce più recente in cima:

```
AAAA-MM-GG
[Bugfix]
	Descrizione...
```

Categorie: `[New]`, `[Improvement]`, `[Bugfix]`, `[Change]`, `[Deprecated]`, `[Package]`. Per un rilascio aggiornare anche `DATA_LOADER` in `Code/Include/Define.h` (formato `AAAAMMGG`).

## Da chiarire

- Comandi di build da shell (se desiderati) e percorso reale delle cartelle `Bin`/`Inst`.
- Riferimenti a "C17"/"EWR" nel `.dpj`, in `Agenda.txt` e nei nomi di output (`C17_EWR.dxe`) sono refusi: da rimuovere in futuro, non farne uso.
