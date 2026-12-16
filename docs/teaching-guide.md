# Guida per studenti e insegnanti

Per le attività radio con il kit nRF24L01+ a 2,4 GHz, vedi la
[guida docente nRF24L01+](nrf24-teacher.md).

## Dal filo alla misura

**RS485** descrive come viaggiano i segnali elettrici su una coppia di
fili, A e B. Permette a più dispositivi di condividere lo stesso cavo.
**Modbus RTU** descrive i messaggi scambiati su quel cavo. L'Uno fa una
domanda, la sonda con l'indirizzo chiamato risponde e il controllo CRC
permette di scartare risposte danneggiate.

Un **indirizzo dispositivo** identifica una sonda sul bus. Un
**registro** è una posizione numerata che contiene un valore intero.
L'indirizzo del registro è nella mappa della sonda. L'indice nei
reporter indica la posizione nella lista appena ricevuta, a partire da
zero. Se leggi quattro registri dal 12, il reporter con indice 0
restituisce il registro 12. Il registro della temperatura può
contenere un numero negativo, quindi usa il blocco con segno.

**LoRa** trasmette piccoli pacchetti radio. Qui due schede si parlano
direttamente e devono condividere frequenza, velocità radio e parola
di sincronizzazione. **LoRaWAN** aggiunge regole di rete, gateway e
server. In queste lezioni si usa il collegamento diretto. RSSI misura
la potenza del segnale ricevuto in dBm. SNR misura il rapporto tra
segnale e rumore in dB. Un invio riuscito da un lato non dimostra che
l'altro lato abbia ricevuto il messaggio.

## Preparare la lezione

1. Segui i [collegamenti e le alimentazioni](wiring.md) e
   [installa le estensioni](installation.md).
2. In [Upload](installation.md), poni lo script sotto il blocco di
   avvio dell'Uno e usa i normali blocchi **per sempre**, **se / altrimenti**,
   **imposta variabile**, operatori e uscite digitali.
3. Prova prima ciascun collegamento da solo. Apri le schede delle
   lezioni nell'ordine suggerito. Con lo shield RS485 usa i LED per
   il debug, così la porta resta dedicata alla sonda.

## Lezioni

1. [Una sonda per il terreno](../examples/01-soil-sensor/README.md)
2. [Due sonde sullo stesso cavo](../examples/02-multiple-sensors/README.md)
3. [Trasmettere un saluto LoRa](../examples/03-lora-transmitter/README.md)
4. [Ricevere testo e qualità radio](../examples/04-lora-receiver/README.md)
5. [Trasmettere e interpretare misure da remoto](../examples/05-remote-soil-monitoring/README.md)

Il segnale d'errore deve essere distinto da un valore misurato pari a zero.
Per Modbus verifica la riuscita e leggi l'errore o l'eccezione dopo
una lettura fallita. Per LoRa verifica la riuscita dopo ogni invio.
Usa i dati ricevuti solo quando il blocco di aggiornamento segnala una
novità. Vedi [diagnostica](troubleshooting.md).

## Trasparenza nelle competizioni

Il progetto rende visibile il C++ delle estensioni. Questo codice gestisce
seriale e radio, protocolli, validazione, memoria temporanea e accesso ai
dati. Gli studenti realizzano in blocchi l'intera applicazione: variabili,
conversioni, condizioni, cicli, soglie, automazioni, composizione e
interpretazione dei messaggi, decisioni su quando trasmettere, gestione
applicativa degli errori e visualizzazione. Gli sketch equivalenti servono
a controllare la compilazione. Prima di iscrivere un progetto, verifica
con gli organizzatori se il regolamento ammette estensioni personalizzate
e come dichiararle o consegnarne i sorgenti.
