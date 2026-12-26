# OLED 1,3″ su Arduino Uno R3

Con il display blu da 128×64 pixel puoi mostrare il nome del progetto, una
descrizione e lo stato di un sensore. Nella seconda attività disegni una
sinusoide e confronti quattro valori con barre verticali. Entrambe le prove
funzionano con il solo display e valori di esempio.

## Prima di collegare il modulo

Il [modulo indicato](https://www.amazon.it/dp/B0DFCFYS4Z) è descritto come
“SSH1106”. Per questa estensione verifica che il controller sia **SH1106**,
con interfaccia **I²C** e risoluzione **128×64**. Controlla la scheda tecnica
del tuo esemplare, la tensione di alimentazione e la compatibilità delle linee
I²C con l'Uno a 5 V. Se il modulo richiede livelli logici a 3,3 V, usa un
adattatore bidirezionale per I²C. Controlla anche le resistenze di pull-up
sul bus.

A scheda scollegata, segui le sigle stampate sul modulo. L'ordine dei pin
può variare.

| OLED | Arduino Uno R3 |
|---|---|
| GND | GND |
| VCC | Alimentazione prevista dal modulo |
| SDA | A4 o SDA |
| SCL | A5 o SCL |

A4 e A5 sono dedicati al bus I²C. Se usi uno shield, controlla il suo
schema e i collegamenti effettivi prima di sovrapporlo all'Uno.

## Preparare mBlock 5

Usa il file `oled.mext` ottenuto con [Extension Builder](mblock-extension-builder.md#oled-export).
Per una prova locale, `bash scripts/package.sh` produce anche un candidato
in `dist/oled.mext` da verificare nel client desktop.

1. In mBlock 5 desktop aggiungi **Arduino Uno** in **Dispositivi**.
2. Trascina il file nella finestra. In **Estensioni → Estensioni dispositivo**
   aggiungi **OLED SH1106**.
3. Seleziona **Carica**. Sotto l'evento di avvio Arduino inserisci **avvia OLED
   all'indirizzo I²C 60**. In decimale, 60 corrisponde a `0x3C` e 61 a `0x3D`.
4. Usa **OLED pronto?** come condizione per il disegno. Se è falso, controlla
   cablaggio, alimentazione e indirizzo. Prova 61 se il modulo usa `0x3D`.
5. Carica lo script sull'Uno. All'avvio il display viene cancellato e acceso.

## Disegnare una schermata

L'Uno conserva in RAM una fascia di 128×8 pixel. Per comporre l'immagine
ripeti **tutti** i blocchi di disegno otto volte. Ogni volta il display riceve
la fascia corrente. Le coordinate si riferiscono sempre all'intero schermo.

```text
quando Arduino si avvia
  avvia OLED all'indirizzo I²C 60
  se OLED pronto? allora
    inizia nuova schermata OLED
    ripeti 8 volte
      scrivi a x 0 y 0 larghezza 128 scala 1 testo "Serra smart"
      linea da x 0 y 10 a x 127 y 10
      mostra fascia OLED e passa alla successiva
```

Per aggiornare la schermata, leggi il sensore **una volta prima** di
iniziare la nuova schermata. Conserva il valore in una variabile e usalo
in tutte le ripetizioni. Anche i contatori dei grafici vanno riportati al
valore iniziale dentro il ciclo delle otto fasce. Per cancellare tutto,
ripeti otto volte il solo blocco **mostra fascia** dopo **inizia nuova
schermata**.

## Comporre testi e disegni

L'angolo in alto a sinistra è (0, 0), quello in basso a destra (127, 63).
X cresce verso destra e Y verso il basso. Il testo usa una cella di
6×8 pixel alla scala 1, 12×16 alla scala 2 e 18×24 alla scala 3.
A tutta larghezza entrano rispettivamente 21, 10 o 7 caratteri per riga.

La **larghezza** del testo è in pixel. Con x 0 e larghezza 96 restano
32 pixel a destra per un simbolo. Alla scala 1 il testo va a capo ogni
16 caratteri al massimo, preferendo gli spazi. Le parole lunghe vengono
spezzate. Puoi usare à, è, é, ì, ò, ù e °. Per scegliere esattamente
dove iniziare una nuova riga, usa un secondo blocco con una Y diversa.

| Blocco | Uso |
|---|---|
| Scrivi numero | Scegli da 0 a 3 decimali. Il separatore è il punto. |
| Pixel | Usa 1 per accendere il punto e 0 per cancellarlo. |
| Linea | Indica le coordinate dei due estremi. |
| Rettangolo e cerchio | Scegli 0 per il contorno, 1 per il pieno. Per il cerchio indica il centro. |
| Batteria | Occupa 22×10 pixel. Passa una carica da 0 a 100 calcolata nel progetto. |
| Simbolo | 1 spunta, 2 avviso, 3 goccia. Lascia 11×9 pixel liberi. |
| Barra verticale | La base è la riga inferiore. La barra cresce verso l'alto. |
| Inizia nuova curva | Interrompe il collegamento con l'ultimo punto. |
| Aggiungi punto alla curva | Unisce il punto al precedente con una linea. |
| Contrasto | Prova valori tra 0 e 255. Il valore iniziale è 127. |
| Schermo | Usa 0 per spegnere e 1 per riaccendere. |

## Attività e collaudo

- [08 · Presentare il progetto e il suo stato](../examples/08-oled-project/README.md)
- [09 · Disegnare una funzione e quattro barre](../examples/09-oled-charts/README.md)

Verifica che il testo sia leggibile, che le linee attraversino le fasce
senza interruzioni e che l'icona della batteria sia visibile fino al bordo
destro. Se l'immagine è spostata o tagliata, controlla il controller e
l'allineamento delle colonne. **OLED pronto?** indica la risposta sul bus,
quindi verifica anche ciò che appare sul pannello.

Per confrontare i consumi misura la corrente con la stessa alimentazione,
prima con la schermata di progetto, poi con un contrasto inferiore e infine
con lo schermo spento. Annota anche quanti pixel sono accesi. Il risparmio
rispetto al display precedente va misurato sul tuo montaggio.
