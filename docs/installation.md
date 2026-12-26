# Installare in mBlock 5

Queste estensioni si usano con **mBlock 5 desktop**, scheda **Arduino Uno**
e modalità **Caricamento (Upload)**. Scarica i file verificati
`modbus-rtu.mext` e `lora.mext` dalle
[GitHub Releases](https://github.com/andreadottor/mblock-industrial-extensions/releases)
quando disponibili. Se la release non contiene ancora gli asset, il
manutentore può prepararli seguendo la [guida al Builder](mblock-extension-builder.md).

Per il corso con il modulo a 2,4 GHz segui la
[guida docente nRF24L01+](nrf24-teacher.md). L’installazione della relativa
estensione usa il file `nrf24.mext` e la categoria **nRF24L01+**.

Per il display da 1,3″ segui la [guida OLED](oled-teacher.md). Il file
`oled.mext` aggiunge la categoria **OLED SH1106**.

1. Apri mBlock 5 desktop. In **Dispositivi** aggiungi **Arduino Uno**.
2. Trascina i file `.mext` richiesti dalla lezione nella finestra. Con l'Uno selezionato,
   apri **Estensioni → Estensioni dispositivo**. Aggiungi le categorie
   richieste dalla lezione.
3. Collega l'Uno via USB e seleziona la porta. Se c'è lo shield RS485,
   porta il selettore su **PROG/OFF**.
4. Seleziona **Upload**. Crea uno script sotto l'evento di avvio Arduino.
   Inserisci i blocchi di inizializzazione prima dei blocchi di lettura
   o trasmissione. Clicca **Carica**.
5. Con RS485, passa a **RUN/ON** a caricamento concluso. I blocchi
   operano ora sul dispositivo. Usa LED esterni, un display compatibile
   o, per un Uno solo LoRa, un'uscita seriale disponibile in Upload.
   I reporter dell'estensione restituiscono dati alla logica eseguita
   sul microcontrollore.

Ricostruisci i progetti seguendo le [lezioni](teaching-guide.md), quindi
salvali dal client come `.mblock`. Le schede delle lezioni rappresentano
i blocchi da trascinare. Gli sketch Arduino servono alle verifiche del
progetto e non sono necessari in classe.
