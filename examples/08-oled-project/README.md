# 08 · Serra smart

[Collega il display e prepara mBlock](../../docs/oled-teacher.md).
Lo [sketch Arduino](08-oled-project.ino) riproduce i blocchi qui sotto.
I valori di umidità e carica sono simulati.

Sotto l'evento di avvio Arduino, avvia OLED all'indirizzo 60. Se **OLED
pronto?**, assegna 42.5 a `umidità`, 75 a `carica` e il testo
“Irrigazione in pausa” a `stato`. Inizia una nuova schermata OLED.
Inserisci questi blocchi nell'ordine indicato dentro **ripeti 8 volte**.

| Blocco | Parametri |
|---|---|
| Scrivi testo | x 0, y 0, larghezza 102, scala 1, “Serra smart” |
| Batteria | x 106, y 0, carica `carica` |
| Linea | da (0, 11) a (127, 11) |
| Scrivi testo | x 0, y 15, larghezza 128, scala 1, “La serra misura l'umidità del terreno.” |
| Simbolo | x 0, y 35, tipo 3 |
| Scrivi numero | x 16, y 33, scala 2, numero `umidità`, 1 decimale |
| Scrivi testo | x 68, y 33, larghezza 60, scala 2, “%” |
| Scrivi testo | x 0, y 56, larghezza 128, scala 1, `stato` |
| Mostra fascia OLED e passa alla successiva | Nessun parametro |

La descrizione occupa due righe. Sotto la goccia e il valore 42.5 % appare
lo stato dell'irrigazione. Per personalizzare la schermata cambia titolo,
descrizione e stato. Con la scala 1 puoi usare fino a 17 caratteri per il
titolo e 21 per lo stato. Per una descrizione su tre righe, sposta la
goccia e il valore più in basso oppure riduci la scala del numero.

Per un progetto con il [sensore Modbus](../01-soil-sensor/README.md),
inserisci la lettura e la conversione prima di **inizia nuova schermata**.
In caso di errore mostra un messaggio al posto della misura. Ripeti
l'acquisizione e il disegno alla cadenza scelta per il progetto.
