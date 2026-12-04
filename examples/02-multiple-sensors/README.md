# Lezione 02 · Due sonde sullo stesso cavo

Configura la seconda sonda come dispositivo 2 con la
[procedura di messa in servizio](../../docs/modbus-rtu.md#commission-a-second-probe).
Collega entrambe allo stesso tronco A/B/GND. Crea due gruppi di variabili
distinti, ad esempio `umidità1`, `temperatura1`, `ec1`, `pH1`, `errore1`
e le stesse con suffisso 2. Usa D4 per l'errore della prima sonda, D5 per la seconda.

1. All'avvio inizializza Modbus a 9600, timeout 500 ms. Predisponi le uscite LED.
2. In **per sempre** leggi holding dall'indirizzo 1, inizio 0, quantità 4.
   Copia subito il codice di errore in `errore1` e, se la lettura riesce,
   imposta il primo gruppo con le conversioni della lezione 01.
3. Accendi D4 solo se `errore1 ≠ 0`.
4. Ripeti i due passaggi per l'indirizzo 2, usando il secondo gruppo e D5.
   Copia i risultati prima della richiesta seguente, perché i reporter
   espongono solo l'ultima lettura.
5. Attendi 1 secondo e ripeti. Scollega una sonda alla volta e verifica che
   l'altra continui a fornire dati e che si accenda soltanto il LED previsto.
