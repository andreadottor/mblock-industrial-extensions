# Lezione 04 · Ricevere testo e qualità radio

Usa il secondo Uno con radio e antenna. Crea `testo`, `rssi`, `snr`,
`lunghezza` e `led`. Collega un LED su D4.

1. All'avvio imposta `led` a 0 e inizializza LoRa a 868,3 MHz con gli
   stessi parametri del mittente. Se fallisce, segnala l'errore su D4.
2. Nel ramo di inizializzazione riuscita, dentro **per sempre**, inserisci
   **aggiorna ricezione LoRa** e subito dopo **se nuovo messaggio LoRa
   disponibile?**. Evita un'attesa lunga in questo ciclo.
3. In quel ramo copia i reporter testo, RSSI, SNR e lunghezza nelle
   quattro variabili. Imposta `led` a `1 − led` e scrivilo su D4. Il LED
   cambia stato a ogni messaggio ricevuto.
4. Se la tua palette Uno offre output seriale in Upload, imposta la
   seriale a 9600 e stampa le variabili nel ramo di ricezione. L'Uno
   ricevitore è solo LoRa. In alternativa usa un display compatibile.

Verifica che il LED non cambi stato tra due aggiornamenti con lo stesso
messaggio in memoria. Invia di nuovo `ciao` per osservare un secondo
cambio anche se il testo è identico.
