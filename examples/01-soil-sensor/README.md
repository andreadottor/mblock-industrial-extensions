# Lezione 01 · Una sonda per il terreno

Usa Uno, DFR0259 in AUTO, SEN0604 (indirizzo 1), e due LED su D4/D5.
Per l'alimentazione e i colori dei fili segui
[Collegamenti](../../docs/wiring.md). Crea le variabili `umidità`,
`temperatura`, `conducibilità`, `pH` ed `errore`.

| Dentro lo script Upload | Blocchi da trascinare |
|---|---|
| Avvio | Imposta D4 e D5 come uscite se il blocco digitale lo richiede. Inizializza Modbus a 9600 baud e imposta timeout 500 ms |
| Per sempre | Leggi holding register dal dispositivo 1, inizio 0, quantità 4 |
| Se l'ultima lettura è riuscita | Imposta `umidità` a unsigned 0 ÷ 10, `temperatura` a signed 1 ÷ 10, `conducibilità` a unsigned 2 e `pH` a unsigned 3 ÷ 10. Poni `errore` a 0 e spegni D5 |
| Nel ramo riuscito | Se `umidità < 35`, accendi D4, altrimenti spegnilo. Cambia la soglia per l'esercizio |
| Altrimenti | Copia il codice dell'ultimo errore in `errore`, spegni D4 e accendi D5. Per codice 9 leggi anche l'eccezione |
| Fine del ciclo | Attendi 1 secondo |

Con una sonda scollegata, D5 deve rimanere acceso e l'ultimo valore delle
variabili resta storico. Puoi visualizzare le quattro variabili con un
display supportato dal dispositivo in Upload, senza usare D0/D1 o i pin già
occupati. D4 offre una verifica di funzionalità senza display.
