# Variabili – Parametri in flash e dati runtime

**Zona critica**: ogni modifica ai parametri salvati in flash richiede **conferma esplicita dell'utente**. Un errore rende illeggibili i parametri dei clienti già installati (checksum errato, valori spostati).

## Come funzionano i parametri

- `Parms.c` dichiara i parametri persistenti con `segment("seg_par")` (es. `segment("seg_par") float xpi;`) e, subito dopo ogni gruppo, la **copia runtime `_R`** con `segment("dm_sdram")` (es. `xpi_R`).
- Il blocco contiguo da `&xpi` fino a `&cksumm` (compreso) è l'area dati flash. `Npar` è calcolato come `(char*)&cksumm - (char*)&xpi + 1`, in parole da 32 bit.
- Il salvataggio (`SalvaParametri`, in `Hardware/Flash_C.c`) fa `memmove` del blocco `seg_par` in quello `_R` a partire da `&xpi_R`, calcola `cksumm_R` e scrive. Lettura: legge `Npar` parole in `&xpi`, controlla il checksum, copia in `_R`.
- **L'ordine delle variabili nel `seg_par` e nell'area `_R` deve essere identico** (la copia è per offset). Le variabili `_R` si dichiarano nello stesso ordine delle loro gemelle.
- Il linker mette `seg_par` in `0x0006a981…0x0006b151` (circa 2K parole): lo spazio è limitato, controllare nel `.map` che l'area non trabocchi.
- Le aree flash (`AREA_PARAMETRI_EXT` ecc.) e la tabella offset iniziano con `CHECK_TABELLA` (0x4641524F, "FARO"). Ogni salvataggio scrive in un nuovo offset nella tabella: l'offset corrente è l'ultimo valore valido.

## Compatibilità tra versioni (checksum)

Se il checksum letto non torna, `Flash_C.c` (circa riga 495) tenta la compatibilità con formati precedenti: a seconda della data firmware salvata (`fvrs`) ricalcola il checksum **escludendo gli ultimi `offs` parole**, pensando ai parametri aggiunti dopo quella data. Per questo:

- **I nuovi parametri vanno aggiunti sempre in fondo all'area, subito prima di `cksumm`**, mai in mezzo.
- Per ogni parametro (o struttura) aggiunto va aggiunta in `Flash_C.c` una riga `if(fvrs<AAAAMMGG) offs+=...` con la data della release e la dimensione corretta in parole (`sizeof(...)`). Esempi presenti: `probe_massima_ricerca`, `safety_position`, `NUM_COLLISION_BOX*sizeof(COLLISION_BOX)`.
- Va aggiornata `DATA_LOADER` in `Define.h`, che identifica la data del formato.
- Non cambiare tipo, dimensione o ordine di un parametro esistente. Non rimuoverne uno senza una migrazione.

## `Data_C.c` – dati runtime

- Variabili non persistenti, tutte in `segment("dm_sdram")` salvo quelle condivise con l'asm (`seg_dmda1`, es. `csl_asm`), ordinate alfabeticamente per iniziale (blocchi `// A`, `// C`...). Mantenere l'ordine alfabetico a blocchi.
- Ogni variabile usata altrove va dichiarata `extern` in `Include/Extern.h` (vedi `Include/CLAUDE.md`).

## Checklist: nuovo parametro persistente

1. Dichiarare `x` in `Parms.c` (`seg_par`) **subito prima di `cksumm`** e `x_R` (`dm_sdram`) nello stesso ordine.
2. Dichiarare `extern` in `Extern.h` (entrambe).
3. Aggiungere la riga di compatibilità in `Flash_C.c` con data e `sizeof` corretti.
4. Se esposto all'host: nome in `msg_usb.c`, voce in `RxTx.h`, gestione in `Usb_C.c` (case in `RxTx_*`, ricezione/invio).
5. Se visibile/editabile da menu: testi in 4 lingue nei `msg_*`.
6. Valore di default sensato (l'area viene azzerata in `Start_Up` prima della lettura).
7. Aggiungere voce in `RELEASE_NOTES.txt`.
8. Chiedere conferma all'utente prima di toccare `Flash_C.c` o il layout.

## Attenzione

- `memmove` e checksum lavorano in parole da 32 bit: strutture con padding o tipi diversi da `int`/`float` (es. `double` = 32 bit qui) richiedono controllo di `sizeof`.
- `cksumm` è nel blocco ma **esclusa** dal calcolo (`Npar-1`).
- Un accessorio non configurato ha parametri a zero: i controlli in interrupt non devono scattare con tutto a zero.

## Da chiarire

- Se i parametri `_R` sono sempre solo copie di lavoro o se esistono casi in cui il valore runtime diverge da quello salvato in modo voluto (es. `nud = nud_R = tool`).
- Procedura di migrazione quando un parametro viene eliminato.
