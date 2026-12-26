# 09 · Una funzione e quattro barre

[Prepara il display](../../docs/oled-teacher.md) e confronta i blocchi
con lo [sketch Arduino](09-oled-charts.ino). A sinistra disegnerai un
periodo di una sinusoide. A destra vedrai quattro livelli di esempio.

All'avvio Arduino avvia OLED all'indirizzo 60. Se **OLED pronto?**,
inizia una nuova schermata OLED e inserisci i seguenti blocchi dentro
**ripeti 8 volte**.

1. Scrivi “sin(x)” a (0, 0) con larghezza 78 e “Livelli” a (86, 0)
   con larghezza 42, entrambi in scala 1.
2. Disegna gli assi con una linea da (0, 36) a (79, 36) e una da
   (0, 12) a (0, 60).
3. Inserisci **inizia nuova curva OLED** e assegna 0 alla variabile `x`.
4. Dentro **ripeti 80 volte**, calcola `y = arrotonda(36 − 20 × sin(x × 4.5))`
   usando il seno in gradi. Aggiungi il punto (`x`, `y`) alla curva
   e aumenta `x` di 1. Lo sketch usa la formula equivalente in radianti.
5. Disegna la linea da (84, 60) a (127, 60). Aggiungi quattro barre con
   base y 59 e larghezza 8.

   | X | Altezza |
   |---:|---:|
   | 86 | 12 |
   | 97 | 34 |
   | 108 | 20 |
   | 119 | 44 |

6. **Mostra fascia OLED e passa alla successiva**.

Controlla che la curva passi per (0, 36), (20, 16), (40, 36) e (60, 56).
La quarta barra è la più alta. Per rappresentare percentuali da 0 a 100,
calcola l'altezza di ciascuna barra con `arrotonda(percentuale × 44 / 100)`.
Per sovrapporre una seconda funzione, inserisci **inizia nuova curva OLED**
prima del suo primo punto.
