# 🃏 Poker AI Simulator (C)

Un simulatore di Poker (giocabile da terminale) sviluppato interamente in **C Vanilla**, in cui l'utente sfida un'Intelligenza Artificiale che agisce come mazziere e avversario. Il progetto si concentra sull'implementazione della logica di gioco, sulla valutazione algoritmica delle mani e sulle decisioni autonome del computer.

## ⚙️ Caratteristiche Tecniche
* **Valutazione delle Mani (Sliding Window):** Algoritmi customizzati che analizzano le frequenze di semi e valori tramite array di appoggio, riconoscendo i punti (dalla Coppia alla Scala Reale) seguendo rigorosamente l'ordine di forza per evitare falsi positivi.
* **Intelligenza Artificiale (Dealer Logic):** L'avversario non compie scelte casuali. Il motore decisionale valuta la propria mano in tempo reale: mantiene le carte vincenti e scarta selettivamente quelle inutili (es. in un tris, riconosce e scambia solo le due carte estranee).
* **Memory Management:** Utilizzo attento dei puntatori per la gestione dinamica del mazzo e lo scambio delle carte senza duplicazioni o perdite di stato.

## 🚀 Come avviare il gioco
Il codice utilizza solo le librerie standard del C (`stdio.h`, `stdlib.h`, `time.h`, `string.h`), rendendolo compilabile su qualsiasi sistema operativo.

**Compilazione (tramite GCC):**
```bash
gcc main.c -o poker
