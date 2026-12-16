# Guida docente per nRF24L01+ in mBlock

La prima attività fa comunicare due Arduino Uno R3 via radio. La seconda usa
lo stesso ricevitore per leggere a distanza l'umidità del terreno. Prepara un
trasmettitore e un ricevitore per coppia e assegna a ciascuna coppia un numero
di gruppo da 1 a 16. Usa lo stesso numero sui due nodi della coppia.

## Preparazione dei banchi

Per ogni coppia servono due Arduino Uno R3, due cavi USB dati, due moduli
nRF24L01+ PA+LNA con antenna SMA a 2,4 GHz, due alimentazioni regolate a
3,3 V dimensionate per i picchi dei moduli e i cavetti. Il LED esterno su D4,
con resistenza da 220–330 Ω verso GND, segnala l'esito sul trasmettitore e
cambia stato a ogni messaggio ricevuto sul ricevitore. Per la seconda attività
servono anche DFR0259, SEN0604 e la sua alimentazione.

Collega a schede spente e monta le antenne prima di alimentare. Segui le
sigle stampate sul modulo e verifica l'orientamento del connettore.

| Modulo | Collegamento |
|---|---|
| VCC | Uscita del regolatore dedicato a 3,3 V |
| GND | Massa comune tra regolatore, Arduino e modulo |
| CE | D9 |
| CSN | D10 |
| MOSI | D11 |
| MISO | D12 |
| SCK | D13 |
| IRQ | Lascia scollegato |

L'Uno R3 dichiara 50 mA sul proprio pin 3,3 V. I moduli PA+LNA possono
assorbire circa 115 mA di picco in trasmissione. Usa il regolatore dedicato
con disaccoppiamento vicino al modulo e cavi corti. Il PDF Handson Technology
indica ingressi tolleranti a 5 V per il modulo descritto. Verifica la
specifica del lotto acquistato e, in assenza di conferma, usa una traslazione
di livello adatta a SPI sulle linee interessate. VCC va alimentato a 3,3 V.
[Pinout Uno R3](https://docs.arduino.cc/static/c57a658e0f7afad334f6f73e82dfd83d/A000066-full-pinout.pdf) ·
[Note sull'alimentazione RF24](https://nrf24.github.io/RF24/md_COMMON__ISSUES.html)

## Installazione e progetti da distribuire

1. Nel client **mBlock 5 desktop** aggiungi il dispositivo **Arduino Uno**,
   trascina il file `nrf24.mext` nella finestra e aggiungi **nRF24L01+** da
   **Estensioni → Estensioni dispositivo**. Seleziona **Carica (Upload)**.
   Per preparare l'estensione ufficiale o provare il candidato locale,
   segui la [guida al Builder](mblock-extension-builder.md#nrf24-export).
2. Crea i due progetti sotto l'evento di avvio Arduino seguendo le ricette qui
   sotto. Carica prima il ricevitore e poi il trasmettitore. In mBlock salva
   i progetti come `nrf24-ricevitore.mblock` e `nrf24-trasmettitore.mblock`.
3. Riapri i progetti sul computer degli studenti con l'estensione installata.
   Verifica che il gruppo sia identico sui due nodi e diverso tra i banchi.
   Distribuisci i file salvati dopo il collaudo.

## Attività 1 · Un Arduino invia un messaggio

**Ricevitore.** All'avvio imposta D4 come uscita, avvia nRF24 con il gruppo
assegnato e inizializza una variabile `led` a 0. Nel blocco **per sempre**,
esegui **controlla ricezione nRF24**. Se **nuovo messaggio nRF24 ricevuto?**,
imposta `led` a `1 − led` e scrivi il valore su D4. Leggi **ultimo messaggio
nRF24 ricevuto** dentro lo stesso **se**. Se vuoi mostrare il testo dalla
seriale sul nodo ricevitore, aprila a 9600 baud e stampa il reporter nello
stesso punto.

**Trasmettitore.** All'avvio imposta D4 come uscita e avvia nRF24 con lo stesso
gruppo. Nel blocco **per sempre**, se **nRF24 pronto?**, invia `ciao`.
Spegni D4 se **ultimo invio nRF24 confermato?**, altrimenti accendilo.
Accendi D4 anche se la radio non è pronta. Aspetta un secondo prima
dell'invio successivo.

**Risultato atteso.** Il LED del ricevitore cambia stato circa ogni secondo.
Spegni il ricevitore per un momento durante il collaudo: il LED del
trasmettitore si accende. Riaccendilo e verifica il recupero. Fai infine
provare un invio con 33 lettere ASCII e controlla che il codice di errore
sia 4 e il LED del ricevitore non cambi stato per quel tentativo.

## Attività 2 · Inviare l'umidità letta via Modbus

1. Sul trasmettitore, collega il DFR0259 in AUTO e la sonda seguendo lo
   [schema RS485](wiring.md#rs485-con-una-o-due-sonde). Installa anche
   l'estensione Modbus RTU già usata durante il corso.
2. All'avvio, inizializza Modbus a 9600 e nRF24 con il gruppo assegnato.
   Nel ciclo leggi quattro registri holding a partire da 0, indirizzo
   sonda 1. Se la lettura riesce e nRF24 è pronto, leggi il valore senza
   segno all'indice 0, dividilo per 10 e usa **unisci** per creare un testo
   come `U=45.2`. Invia il testo e aggiorna D4 come nella prima attività.
   Se manca una lettura valida, segnala l'errore con D4. Attendi cinque secondi.
3. Per il caricamento porta lo shield su **PROG/OFF**. Dopo il caricamento
   rimettilo su **RUN/ON**. Usa lo stesso ricevitore della prima attività.
   Verifica che il valore cambi quando cambia la misura. Usa la seriale
   solo sul ricevitore, che non ha lo shield.
4. Salva il trasmettitore da mBlock come `nrf24-sonda.mblock`.

## Collaudo prima della lezione

| Controllo | Esito da annotare |
|---|---|
| Import e riapertura | Versioni di mBlock e del dispositivo Uno, lingua italiana, categoria, forme e argomenti degli otto blocchi, riapertura dei progetti dopo il riavvio del client |
| Caricamento | Compilazione e caricamento del ricevitore, del trasmettitore e del nodo Modbus + radio; Flash e SRAM riportate dal client |
| Coppia radio | Messaggio a 1 e 32 byte, rifiuto a 33 byte, errore con ricevitore spento, recupero, prova con gruppi diversi |
| Alimentazione e Modbus | Trasmissioni ripetute con entrambi i moduli alimentati, letture Modbus coerenti durante gli invii e assenza di reset; annotare alimentatore e cablaggio usati |

Con codice **3**, controlla VCC, massa, orientamento, CE/CSN e SPI. Con codice
**5**, controlla gruppo, alimentazione e ricevitore acceso. Con codice **4**,
accorcia il testo: il limite è 32 byte e le lettere accentate possono
occupare più byte. Se il ricevitore mostra solo il messaggio precedente,
controlla il blocco di ricezione e il test di freschezza nel ciclo.
La [scheda tecnica dell'estensione](nrf24.md) elenca tutti i codici.
