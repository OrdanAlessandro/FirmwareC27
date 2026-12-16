# Comunicazione – USB/host e Modbus/PLC

## USB / host (`Usb_C.c`, `msg_usb.c`, `Usb.asm`)

- Protocollo **testuale** `nome=valore`, con nomi definiti in `msg_usb.c` e id in `Include/RxTx.h`. `Cmd_serial_input()`/`cmd_serial_input()` (chiamato da `Polling`) legge i caratteri; `Gestione_Str_*` smista stringhe di comando, ISO e flash.
- Invio dello stato verso l'host con `Send_Iparm(valore, RxTx_xxx)` (interi) e varianti float. Alcuni campi (`Fault`, `Fault_p`, `Fault_s`, `status`, `flag_fifo_iso`) sono inviati fuori dal filtro di polling a 200 ms (release 2026-05-14).
- La ricezione è un grande `switch` sui codici `RxTx_*` (circa 200 casi). Aggiungere un messaggio: voce in `RxTx.h` (in fondo), nome in `msg_usb.c` nello stesso ordine, case in `Usb_C.c`.
- `Usb_C.c` include `msg_usb.c`: **non** compilarli separatamente.
- Parametri: `RxTx_Agg_par` (aggiornamento runtime) e `RxTx_Reg_par` (`=2` salva in flash `AREA_PARAMETRI_EXT`).
- Comandi (`RxTx_cmd`): `cmd_agg_par_motori`, `cmd_pos_assi`, `cmd_req_io`, ecc.

## Hardware USB: FT245BM a cavo scollegato (note, da verificare)

- Sintomo: senza cavo USB la scheda riceve di continuo i byte `0x2d 0x75 0x05 0x0d` (`0x0d` = fine comando, quindi `cnt_stringa_cmd` si incrementa a vuoto). Non documentato nel datasheet FTDI (da confermare).
- **Origine dei 4 byte (trovata dal codice):** in coda a `timer_int` (`Bolina.asm`, `_exit_int`) si chiamano in sequenza `_Ciclo_FSB` e `Read_Usb_Run`. `Ciclo_FSB` scrive in `OSU` la parola di richiesta FSB della porta corrente (`Componi_FSB` in `Kb.asm`: `n_disp | n_porta<<3 | R_w<<6`, con `n_disp`=5). Le porte in sequenza (`Init_seq_porte`, `Routine_fsb.c`) sono 0,1,5,6 (la 7, display, è saltata se `scrivi_lcd`≠1), cioè i byte bassi `0x05, 0x0d, 0x2d, 0x75`: esattamente la sequenza letta. Quindi a cavo scollegato il DSP legge `USBRD` con il bus `D0-D7` non pilotato dal chip e legge l'ultimo valore lasciato sul bus dalla scrittura di `OSU`. Si conferma che `FLAG2` (RXF#) viene letto come "dato presente" (ipotesi, da misurare).
- **Rimedio software (2026-12-16, da verificare su scheda):** in `Read_Usb_Run` (`Usb.asm`), dopo il test di `FLG2`, si scrive 0 in `usb_bus_dummy` (variabile in `dm_sdram`, solo asm) prima di leggere `USBRD`: il bus ricorda lo 0 e `Usb.asm` scarta il byte nullo. Hardware non modificabile (scheda di vecchia generazione). Non scrivere mai a scopo di prova nel banco 1 (FTDI) né nel banco 2 (FLASH); la CPLD (banco 3) non è sicura perché non si conosce la decodifica degli indirizzi non usati.
- Schema (`Doc/USB.pdf`): `RXF#`/`TXE#` passano da inverter 74LVC14 e diventano `FLAG2`/`FLAG3` (attivi alti). Su `RXF#`, `TXE#` e sul bus `D0-D7` **non ci sono pull-up/pull-down**. `RESET#` del chip è alimentato dal cavo (`+5V_PC`): senza cavo il chip resta in reset e i pin non hanno un livello garantito. Ipotesi: `FLAG2` va a 1 e `Usb.asm` legge `USBRD` con il bus non pilotato.
- Prima verifica da fare: misurare `RXF#` (pin 12) e `FLAG2` a cavo scollegato. Soluzione hardware candidata: pull-up 10K a 3,3V su `RXF#`.
- `PWREN#` (pin 10, basso a chip configurato dall'host) va a `FLAG9` tramite R233 (0 ohm). **R233 è non montata** sulle schede attuali, quindi `PWREN#` non è collegato al DSP. `SI/WU` (pin 11) va a `FLAG10` tramite R230, senza problemi.
- Il firmware (`Bolina.asm`, `_Init_hw`) configura `FLAG9` come **uscita** (`IOCTL = 0xA87298FF`, `IOSTAT` bit 5 = 1) e non la legge mai.
- Idea scartata per ora: usare `PWREN#` per leggere solo a cavo collegato, con `FLAG9` ingresso (`IOCTL = 0xA87298DF`) e test del bit 5 di `IOSTAT` in `Usb.asm`. Incompatibilità:
  - su schede **senza R233** `FLAG9` resterebbe flottante e potrebbero comparire problemi di ricezione dati;
  - un firmware **precedente** su una scheda **con R233** montata avrebbe `FLAG9` come uscita alta contro `PWREN#` (uscita del chip): contrasto tra le due uscite, con rischio di cortocircuito tra le tensioni.
- Qualunque modifica a `Bolina.asm`/`Usb.asm` richiede consenso esplicito (vedi `CLAUDE.md` di radice).

## Aggiornamento firmware via host (zona critica)

Sequenza gestita con `\flash=...`:

- Nuova: `\flash=1` → invio file → `\flash=2` (verifica dimensione, cancella e riprogramma).
- Legacy: `\flash=1` → file → `\erase_blk=1` → `\flash=0`.
- `\flash<0` annulla e svuota la fifo ISO.
- Il file passa nella stessa fifo dei programmi ISO (`isof_pnt_in`): durante l'aggiornamento non devono essere eseguiti programmi.
- **Non modificare questa logica né `Hardware/Flash_C.c` senza conferma esplicita**: un errore può lasciare la scheda non avviabile.

## Modbus PLC (`Modbus_C.c`, `Modbus.asm`)

- Modbus RTU su UART a **19200 baud** (`Setup_UART(66000000.0, 19200.0)`), indirizzo PLC `PLC_MODBUS_ADDRESS` (=1).
- Comunicazione **asincrona**: si invia la richiesta (`tipo_com` = `MODBUS_WRITE`/`MODBUS_READ`), si memorizza `time_modbus` e `async_rx_len`, `Plc_Handler(false)` (da `Polling`) controlla risposta (CRC16 con `Plc_CheckCRC`) e timeout `TIMEOUT_MODBUS` (500 ms).
- Variabili chiave: `plc_ingressi`, `plc_uscite`, `plc_timeout_error`, e le versioni `_old`/`_host` per rilevare variazioni.
- Buffer `MB_tx[20]`, `MB_rx[20]` in `seg_dmda1`: la lunghezza massima delle trame è 20 parole.
- I ritardi dell'`Plc_Handler(true)` sono bloccanti: usare solo dove esistono già.

## Attenzione

- `Usb_C.c` è grande (circa 110 KB) e include testi: modifiche locali, evitare refactoring.
- I testi/stringhe vanno sempre nei segmenti `seg_msg` (spazio limitato, circa 20K parole).
- Tutte le modifiche che toccano sicurezza (allarmi, emergenze inviati all'host) richiedono conferma.

## Da chiarire

- Formato esatto dei frame verso l'host (terminatori, ack) e documentazione lato PC.
- Ruolo di `Usb.asm` e di `IRQ1` (nel vettore è commentato `jump usb_int`).
