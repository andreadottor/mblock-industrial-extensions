# Lezione 03 · Trasmettere un saluto LoRa

Usa un Uno con modulo 868 MHz e antenna. Accendi il secondo nodo ricevitore
della lezione 04. Collega un LED d'errore su D4.

1. All'avvio inizializza LoRa a 868,3 MHz usando il valore numerico
   868.3 nel Builder. Con cablaggio differente, configura i pin prima di
   inizializzare. Lascia SF7, BW125, sync 18 e potenza 10 dBm per l'esercizio.
2. In **per sempre**, se LoRa è inizializzato, invia il testo `ciao`.
   Spegni D4 se l'ultima trasmissione è riuscita. Accendilo se fallisce
   e memorizza il codice d'errore in una variabile.
3. Se l'inizializzazione è fallita, accendi D4 e leggi il codice d'errore.
4. Metti il blocco **attendi 15 secondi** alla fine del ciclo. La durata del
   pacchetto dipende dalla configurazione, quindi mantieni quella indicata
   per questo esercizio. Consulta le [condizioni radio](../../docs/lora.md).
