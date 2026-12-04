# Lezione 05 · Monitoraggio del terreno da remoto

La stazione remota usa Uno, RS485, SEN0604 e LoRa. La stazione centrale
usa Uno e LoRa. Segui la [tabella pin](../../docs/hardware.md) prima di
alimentare la stazione con entrambi i moduli. Usa le impostazioni radio
delle lezioni 03–04. Il messaggio `1;65.8;21.5;1000;5.6` rappresenta,
nell'ordine, ID della stazione, umidità percentuale, temperatura in °C,
conducibilità in µS/cm e pH. Il separatore è il punto e virgola, i decimali
usano il punto e la temperatura può iniziare con il segno meno.

## Stazione remota

1. Crea le quattro variabili di misura, `pacchetto` ed `errore`. All'avvio
   inizializza Modbus a 9600 e LoRa a 868,3 MHz. Predisponi D4 per l'errore.
2. In **per sempre** leggi quattro holding register della sonda 1 partendo
   da 0. Se l'ultima lettura è riuscita e LoRa è inizializzato, copia le
   quattro misure applicando le conversioni della lezione 01.
3. Con blocchi **unisci** annidati componi `pacchetto` nell'ordine
   `1;` + umidità + `;` + temperatura + `;` + conducibilità + `;` + pH.
   Usa il punto decimale e al massimo otto cifre per campo.
   Invia `pacchetto` con **invia messaggio LoRa** e controlla la riuscita.
4. In caso di errore accendi D4. Conserva subito il codice dal protocollo
   che ha fallito. Se la lettura della sonda fallisce, il ramo non invia
   misure. Spegni D4 dopo un invio riuscito.
5. Attendi almeno 15 secondi alla fine del ciclo. Mantieni le impostazioni
   delle lezioni 03–04 e la [verifica del duty cycle](../../docs/lora.md).

## Stazione centrale

Il blocco **byte @INDEX dell'ultimo messaggio LoRa** restituisce un numero.
Per questo formato i byte sono caratteri ASCII. I codici utili sono
45 per `-`, 46 per `.`, 59 per `;` e 48–57 per le cifre.
I passaggi seguenti si costruiscono con **imposta variabile**,
**cambia variabile**, **se**, **e/o/non**, confronti, operazioni e
**ripeti**. Non richiedono blocchi di parsing esterni.

1. All'avvio inizializza LoRa e predisponi D4 (segnalazione umidità) e
   D5 (dati non validi). Come nella lezione 04, aggiorna la ricezione
   continuamente. Esegui i seguenti passi soltanto se c'è un nuovo messaggio.
2. Imposta `validità = 1`, `indice = 0`, `campo = 0`, `cifre = 0`,
   `valore = 0`, `divisore = 1`, `segno = 1` e `punto = 0`.
   Crea cinque variabili di destinazione per ID e misure. Ripeti
   `lunghezza ultimo messaggio + 1` volte. Agisci soltanto se `validità = 1`.
3. Se `indice = lunghezza`, poni `b = 59` per chiudere l'ultimo campo.
   Altrimenti usa il reporter **byte** con `indice`. Incrementa `indice`.
4. Se `b` è tra 48 e 57 e ci sono meno di 8 cifre, poni
   `valore = valore × 10 + (b − 48)` e incrementa `cifre`.
   Se `punto = 1` moltiplica `divisore` per 10.
5. Altrimenti, gestisci i tre simboli con **se / altrimenti** annidati.
   - `b = 45`, `cifre = 0`, `punto = 0` e `segno = 1`:
     imposta `segno = −1`.
   - `b = 46`, `cifre > 0` e `punto = 0`: imposta `punto = 1`.
   - `b = 59`, `campo < 5`, `cifre > 0` e (`punto = 0` oppure
     `divisore > 1`): calcola `numero = segno × valore ÷ divisore`.
     Copialo nella variabile corrispondente usando cinque rami **se campo
     = 0, 1, 2, 3 o 4**. Aumenta `campo` e riporta `cifre`, `valore`,
     `divisore`, `segno`, `punto` ai valori iniziali.
   - In ogni altro caso imposta `validità = 0`.
6. Dopo il ciclo, accetta le misure solo con `validità = 1`, `campo = 5`
   e ID stazione uguale a 1. In quel ramo spegni D5 e accendi D4 se
   l'umidità è sotto la soglia scelta (ad esempio 35%). Visualizza i
   valori su un display o con la seriale della sola stazione centrale.
   Nell'altro ramo spegni D4 e accendi D5. Evita di usare i dati parziali.
7. Come prova, invia a turno il testo di esempio, un valore di
   temperatura negativo, un campo mancante e un ID diverso da 1.
   Verifica anche il comportamento con il trasmettitore spento.
