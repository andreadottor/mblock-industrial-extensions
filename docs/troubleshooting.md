# Diagnostica

| Sintomo | Verifica sul banco |
|---|---|
| Caricamento fallito con DFR0259 | Passa a PROG/OFF, chiudi altri programmi che usano la porta, seleziona l'Uno e ripeti. Poi torna a RUN/ON |
| Modbus 4 | Controlla alimentazione sonda, RUN/ON, AUTO, massa, indirizzo, 9600/8N1 e polarità A/B |
| Modbus 5, 6, 7 o 8 | Controlla che gli indirizzi siano unici e che A/B e terminazioni siano corretti. Se usi un analizzatore RS485, cerca framing, rumore e collisioni |
| Modbus 9 | Leggi il codice eccezione. Verifica FC03/FC04, indirizzo iniziale e quantità sulla mappa del dispositivo |
| Valori sonda sbagliati | Verifica esito, indice relativo e conversione. Per la temperatura usa il registro letto con segno |
| LoRa 4 | Controlla alimentazione, CS, RESET, MOSI, MISO, SCK e livello logico |
| LoRa 7 o 8 | Verifica stabilità dell'alimentazione durante TX e continuità SPI. Leggi il codice subito dopo l'invio |
| LoRa riceve di rado o mai | Verifica antenna, frequenza, SF, bandwidth, sync word e CRC di entrambi i nodi. Usa un ciclo rapido di aggiornamento |
| LoRa riceve una volta sola | Chiama il blocco di aggiornamento a ogni iterazione e testa il flag subito dopo. Leggere il testo non aggiorna la radio |
| I blocchi non compaiono | Controlla di aver importato gli export del Builder e aggiunto le estensioni all'Uno in mBlock desktop. Seleziona Upload |
| Due shield causano instabilità | Togli alimentazione, verifica AUTO e la continuità di D2, misura le tensioni di alimentazione in TX. Prova il collegamento cablato con DIO0 fisicamente isolato |

I codici completi sono nella [guida Modbus](modbus-rtu.md) e nella
[guida LoRa](lora.md).
