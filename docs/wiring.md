# Collegamenti

Togli l'alimentazione prima di inserire gli shield o cambiare i cablaggi.
D4/D5 negli esempi pilotano LED esterni, ciascuno con resistenza da 220–330 Ω
in serie e ritorno a GND. Con LoRa riserva D13 per il clock SPI.

## RS485 con una o due sonde

```text
Uno + DFR0259 AUTO                        SEN0604
A ─────────── coppia intrecciata A ────── giallo (A)
B ─────────── coppia intrecciata B ────── blu (B)
GND ───────── riferimento comune ─────── nero (−)
DC 5–30 V regolata, negativo ───────────── nero (−)
DC 5–30 V regolata, positivo ───────────── marrone (+)
```

Ad esempio usa un alimentatore DC regolato da 12 V per la sonda. Il positivo
va alla sonda. La massa della sorgente va al riferimento RS485 e alla sonda.
L'Uno e lo shield usano la propria alimentazione. Per due sonde collega A
ad A e B a B lungo un unico tronco, con derivazioni corte e un riferimento
comune. Configura gli indirizzi separatamente prima di collegarle in
parallelo. Usa terminazioni da circa 120 Ω ai due estremi fisici del bus
quando richieste dalla lunghezza e qualità del segnale, contando quelle già
presenti sullo shield o sull'adattatore. Verifica la polarizzazione del bus
e la corrispondenza dei morsetti A/B nelle schede tecniche. Evita la topologia
a stella. Usa **AUTO** per la direzione e il selettore **PROG/OFF** durante il
caricamento. Riporta il selettore su **RUN/ON** al termine.

## LoRa

Per Dragino 868 MHz verifica i pin e le opzioni della revisione con la
[tabella hardware](hardware.md). Con un breakout 868 MHz usa il seguente
schema. Scegli traslatori adatti a SPI e al verso di ciascuna linea, piste
corte e un regolatore 3,3 V dimensionato per il picco di corrente del modulo.
Metti i condensatori di disaccoppiamento vicino al modulo secondo datasheet.

```text
Arduino Uno R3                  SX1276/RFM95 breakout
D10 -> traslatore 5 V → 3,3 V -> CS/NSS
D9  -> traslatore 5 V → 3,3 V -> RESET
D11 -> traslatore 5 V → 3,3 V -> MOSI
D13 -> traslatore 5 V → 3,3 V -> SCK
D12 <- traslatore 3,3 V → 5 V <- MISO
GND --------------------------- GND e massa regolatore
                                VCC <- regolatore 3,3 V
                                RF  -> antenna 868 MHz
```

Lascia DIO0 scollegato (valore predefinito −1). Collega l'antenna corretta
prima di alimentare un nodo che trasmette. Verifica che il modulo, la
sorgente, il guadagno d'antenna e il tempo in trasmissione rispettino le
condizioni indicate nella [guida LoRa](lora.md).

## nRF24L01+ PA+LNA

Usa lo [schema nella guida docente](nrf24-teacher.md#preparazione-dei-banchi)
per il modulo a 2,4 GHz. D9 e D10 sono riservati alla radio. Con lo shield
RS485 in AUTO si usano D0/D1 per Modbus e D11–D13 per il bus SPI della radio.
