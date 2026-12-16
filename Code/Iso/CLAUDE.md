# Iso – Interprete ISO/G-code ed esecuzione

`Get_iso.c` è l'unico file compilato: include gli altri 10 (`Elab_iso`, `Exec_iso`, `Int_lineare_iso`, `Int_circolare_iso`, `Int_elicoidale_iso`, `Analisi_iso`, `Rtn_iso`, `M200`, `PosAssi`, `Limiti`). Nuovi file → `#include` in `Get_iso.c`.

## Pipeline (indicativa)

1. I blocchi ISO arrivano dall'host nella **fifo ISO** (`iso_fifo`, puntatori `isof_pnt_in`/`isof_pnt_out`, contatori di caratteri/blocchi).
2. `Get_iso.c` legge e interpreta i blocchi (`Genera_Vettori`), con funzioni di analisi (`Analisi_iso`), elaborazione (`Elab_iso`) e interpolazione (`Int_lineare/circolare/elicoidale_iso`) che producono **vettori** di movimento.
3. `Exec_iso.c` esegue i vettori e li passa all'interrupt di Run (`_Run_int` in `Run.asm`), che genera gli impulsi.
4. Sequenze di movimento: `flag_seq_elab` e `agg_nro_vettori` chiudono/concatenano sequenze di G0/G1.
5. `M200.c`: programmi/sottoprogrammi M200 con comandi `M701`+ (elenco nel commento in testa al file).

`PosAssi.c` e `Limiti.c` gestiscono posizioni assi e limiti/collisioni.

## Regole di modifica

- Nuova G/M: analisi in `Analisi_iso.c`/`Get_iso.c`, esecuzione in `Exec_iso.c` o in un sottoprogramma; aggiungere voce alle release notes.
- Nuovo comando M7xx: aggiornare l'elenco nel commento di `M200.c`.
- Se il comando richiede nuovi dati per l'interrupt (`Run.asm`) → asm, **chiedere consenso**.
- Il codice G con decimali (es. `G53.1`) e i comandi `#...` hanno regole particolari (non convertire in maiuscolo i comandi `#`): verificare prima di toccare il parser.
- G54 non va applicata se è attivo l'allineamento lastra.

## Attenzione (storia di bug)

- **Velocità di G0 ereditata** da una sequenza G1 precedente (release 2025-12-01): se si cambia l'elaborazione di sequenze controllare `flag_seq_elab`/`agg_nro_vettori`.
- **Inversione di segno degli assi ABCVW** (2026-09-04) ha causato parametri errati.
- Analisi dei movimenti M200 durante la preparazione vettori (2026-03-05).
- Inseguimento finestra calibro (`gage_on`): problema noto descritto in `Agenda.txt` (potenziale perdita di contatto).
- Remapping assi W->V, U->W (2025-11-19) e `F1TRM` (V su Y, W su Z).

## Da chiarire

- Struttura precisa della fifo vettori e dimensioni massime.
- Quali funzioni sono eseguite nel contesto di interrupt oltre a quelle in `Run.asm`.
