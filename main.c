#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEMI 4
#define CARTE 13
#define MAZZO 52
#define MAX_MANO 5

#pragma region //Prototipi
void mescola(unsigned int cMazzo[][CARTE]);
//Aggiunto carta_iniziale per poter distribuire a più giocatori pescando da punti diversi del mazzo
void distribuisci(unsigned int cMazzo[][CARTE], const char *ccarte[], const char *cseme[], unsigned int cSmano[], unsigned int cCmano[], unsigned int Mazzomano[], unsigned int flag); 
//Questa fuznione ora restituisce int per poter passare il risultato a valutaMano
unsigned int controllaCoppia(unsigned int cCmano[]);
unsigned int TrisPoker(unsigned int cCmano[], unsigned int Cfrequenze[]);
unsigned int trovaColore (unsigned int cSmano[], unsigned int Sfrequenze[]);
unsigned int trovaScala (unsigned int Cfrequenze[]);
//funzione giudice che converte i risultati parziali in un unico punteggio numerico
unsigned int valutaMano (unsigned int COPPIA, unsigned int TRISPOKER, unsigned int SCALA_SR, unsigned int COLORE);
//funzione per sostituire carta specifica, scarti[] è un array di 0 e 1 dove se il scarti[] = 1 la carta va sostituita. La variabile puntatore punta alla prossima carta del mazzo.
void scambiaCarte (unsigned int  *successivo, size_t i, unsigned int Mazzomano[]);
void pulisciSchermo(void);
void attendiInvio(void);
#pragma endregion 

int main(void)
{
    unsigned int Mazzo[SEMI][CARTE] = {0};
    const char *seme[SEMI] = {"Cuori", "Quadri", "Fiori", "Picche"};
    const char *carte[CARTE] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    unsigned int Mazzomano1[MAX_MANO] = {1,3,5,7,9};
    

    srand((unsigned)time(NULL));

    // --- SCHERMATA 1: INTRO ---
    #pragma region 
    pulisciSchermo(); 
    printf("========================================\n");
    printf("       BENVENUTO AL POKER GAME\n");
    printf("========================================\n\n");
    mescola(Mazzo);
    printf("Ok ho mescolato il mazzo, distribuisco le carte.\n\n");
    attendiInvio(); // Aspetta
    pulisciSchermo();
    #pragma endregion
    //Giocatore 1
    // --- SCHERMATA 2: DISTRIBUZIONE G1 ---


    unsigned int successiva = 11;

    // Per confrontare le carte uso questi due array di appoggio per salvare le carte che distribuisco
    // Mano del giocatore 1
    //TODO: init 
    unsigned int Smano1[5]; // Conterrà i semi
    unsigned int Cmano1[5]; // Conterrà i valori carte

    distribuisci(Mazzo, carte, seme, Smano1, Cmano1, Mazzomano1, 0);
 

    //VALUTAZIONE INIZIALE
    //Catturiamo il risultato nella variabile per il punteggio
    unsigned int COPPIA1 = controllaCoppia(Cmano1);

    // controllo tris e coppia per la prima mano Array di frequenza, conta quanti Assi, Due, Tre...abbiamo
    unsigned int Cfrequenze1[13] = {0};

    //chiamata unica per Tris e Poker (restituisce 3 per Tris, 4 per Poker)
    unsigned int TRISPOKER1 = TrisPoker(Cmano1, Cfrequenze1); //chiamata funzione + assegnazione tris o poker

    //controllo colore per la prima mano
    unsigned int Sfrequenze1[4] = {0};

    unsigned int COLORE1 = trovaColore (Smano1, Sfrequenze1); //stessa cosa di tris e poker 

    //controllo scala per la prima mano
    unsigned int SCALA_SR1 = trovaScala(Cfrequenze1); //stessa cosa di tris e poker

    //Calcolo punteggio finale Giocatore 1
    unsigned int PUNTEGGIO1 = valutaMano (COPPIA1, TRISPOKER1, SCALA_SR1, COLORE1);

    //printf("\n(Analizza la tua mano e preparati a cambiare)");
    attendiInvio();

    //inizio fase decisionale G1
    int scarti1[5] = {0};

    // --- SCHERMATA 3: CAMBIO CARTE G1 (INTERATTIVO) ---
    pulisciSchermo();
    printf("\n\nFase cambio carte Giocatore 1\n");
    distribuisci(Mazzo, carte, seme, Smano1, Cmano1, Mazzomano1, 0);
    //array di caratteri che fa riferimento alla domanda del mazziere se vuoi cambiare la carta
    char risposta[10];//Buffer per contenere la parola scritto dall'utente

    //CICLO INTERATTIVO: Ti mostro la carta -> decidi -> cambio subito
    //Ciclo sempre da 0 a 4, cerchiamo nella mano
    for (size_t i = 0; i < 5; i++) 
    {
        printf("\n-------------------------------------------------\n");
        printf("\n\n%s di %s\n", carte[Cmano1[i]], seme[Smano1[i]]);
        printf("Vuoi cambiarla?(s o n) ");
        //legge la stringa, non metto & perchè l'array è già un indirizzo
        scanf("%s", risposta);

        // Mangia subito l'invio residuo!
        while(getchar() != '\n');

        //strcmp restituisce 0 se le stringhe sono uguali
        if(strcmp(risposta, "s") == 0 || strcmp(risposta, "S") == 0)
        {
            scarti1[i] = 1;
            printf("Ok, verra' cambiata e ne pescherai un'altra.\n");
            //SCAMBIO IMMEDIATO DELLE CARTE
            //Passo il puntatore senza * per dare alla funzone l'indirizzo del contatore
            scambiaCarte (&successiva, i, Mazzomano1);

            //Stampo la carta che pesco
            distribuisci(Mazzo, carte, seme, Smano1, Cmano1, Mazzomano1, 0);

            scarti1[i] = 0; // resetto a 0 così non la cambia più nei prossimi giri

            attendiInvio(); // Aspetta
            pulisciSchermo();
        }
        else
        {
            printf("Ok, mantenuta.\n");
            scarti1[i] = 0;
            pulisciSchermo();
            distribuisci(Mazzo, carte, seme, Smano1, Cmano1, Mazzomano1, 0);
        }
    }

    printf("\n\n-------------------------------------------------\n");
    printf("Cambio carte completato.");
    attendiInvio();

    // --- SCHERMATA 4: MANO FINALE G1 ---
    pulisciSchermo();

    printf("\t------La tua mano FINALE------\n");

    for (int i = 0; i < 5; i++) 
    {
        // Leggo direttamente dagli array della mano
        // i va da 0 a 4, quindi è perfetto.
        printf("%5s di %-8s%c", carte[Cmano1[i]], seme[Smano1[i]], i % 2 == 0 ? '\n' : '\t');
    }
    


    //reset di tutto e rivalutazione
    //reimposto a 0 le variabili di frequenza per evitare che prendano valori spazzatura
    for (size_t i = 0; i < 13; i++)
    {
        Cfrequenze1[i] = 0;
    }

    for (size_t i = 0; i < 4; i++)
    {
        Sfrequenze1[i] = 0;
    }

    COPPIA1 = 0;
    //RICHIAMO LE FUNZIONI DI ANALISI SULLE STESSE VARIABILI DI PUNTEGGIO PER AGGIORNARLE CON LA NUOVA MANO
    COPPIA1 = controllaCoppia(Cmano1);
    TRISPOKER1 = TrisPoker(Cmano1, Cfrequenze1);
    COLORE1 = trovaColore (Smano1, Sfrequenze1);
    SCALA_SR1 = trovaColore (Smano1, Sfrequenze1);

    //punteggio aggiornato dopo eventuali cambi di carte
    PUNTEGGIO1 = valutaMano (COPPIA1, TRISPOKER1, SCALA_SR1, COLORE1); 

    printf("\n(Ora tocca al mazziere...)");
    attendiInvio();

    // --- SCHERMATA 5: TURNO DEL MAZZIERE ---
    pulisciSchermo();
    printf("\n\n\t--- TURNO DEL MAZZIERE ---\n\n");

    printf("\n\n\t---La mano del tuo avversario---\n");

    unsigned int Mazzomano2[MAX_MANO] = {2, 4, 6, 8, 10}; 


    // Mano del giocatore 2
    unsigned int Smano2[5]; // Conterrà i semi
    unsigned int Cmano2[5]; // Conterrà i valori carte

    //chiamo la funzione distribuisci due volte con due carte inziali diverse per riempire entrambe le mani con carte dierse 
    distribuisci(Mazzo, carte, seme, Smano2, Cmano2, Mazzomano2, 1); 

    //chiamo la funzione controllaCoppia due volte per controllare entrambe le mani 
    unsigned int COPPIA2 = controllaCoppia(Cmano2);

    //Creo un nuovo array di frequenza pulito tutto a 0 per il G2
    unsigned int Cfrequenze2[13] = {0};

    unsigned int TRISPOKER2 = TrisPoker(Cmano2, Cfrequenze2); //chiamo la funzione TrisPoker per la seconda volta per controllare entrambe le mani e la assegno alla variabile  per il punteggio

    //Creo una variabile per la frequenza dei semi della seconda mano
    unsigned int Sfrequenze2[4] = {0};
    unsigned int COLORE2 = trovaColore (Smano2, Sfrequenze2); //chiamo la funzione trovaColore per la seconda volta per controllare entrambe le mani e la assegno alla variabile  per il punteggio

    unsigned int SCALA_SR2 = trovaScala(Cfrequenze2);

    //confronto iniziale della mano prima delle eventuali correzioni
    unsigned int PUNTEGGIO2 = valutaMano (COPPIA2, TRISPOKER2, SCALA_SR2, COLORE2); //punteggio giocatore 2

    //IA MAZZIERE
    //array di 0 e 1
    int scarti2[5] = {0};
    printf("\nIl mazziere sta valutando la sua mano...\n");

    //inizio decisione del mazziere
    //la strategia è che il punteggio è buono non cambi, mentre se è medio cambi ciò che ti è inutile
    if (PUNTEGGIO2 >= 4)
    {
        //Ho i punteggi migliori non faccio cambi
        for (size_t i = 0; i < 5; i++)
        {
            //l'array è tutto a 0
            scarti2[i] = 0;
        }
        printf("\n\nIl mazziere è servito, non cambia carte!");
    }

    else if (TRISPOKER2 == 3)
    {
        //Ho un tris in mano, il mazziere sceglie di cambiare le carte che non fanno parte del tris 
        printf("\n\nIl mazziere decide di cambiare le carte inutili!");
        for (size_t i = 0; i < 5; i++)
        {
            //stesso ragionamento della funzione TrisPoker
            unsigned int valore_carta = Cmano2[i]; //per ognuna delle 5 carte che ho in mano mi salvo il suo valore nella variabile
            unsigned int frequenza = Cfrequenze2[valore_carta]; //la variabile di prima mi funge da indice per Cfrequenza e la frequenza di ogni carta viene salvata

            if (frequenza != 3)//in base alla frequenza di una delle carte che ho in mano (se ho un tris quelle da scartare devono avere frequenza diversa da 3) 
            {
                scarti2[i] = 1; //riempio l'array scarti di 1 in modo tale da far capire quali scartare
            }

        }
    }

    //stessp ragionamento con la coppia o doppia coppia
    else if (COPPIA2 == 2 || COPPIA2 == 1)
    {
        printf("\n\nIl mazziere decide di cambiare le carte inutili!");
        for (size_t i = 0; i < 5; i++)
        {
            unsigned int valore_carta = Cmano2[i];
            unsigned int frequenza = Cfrequenze2[valore_carta];

            if (frequenza != 2)
            {
                scarti2[i] = 1;
            }

        }
    }

    //in questo caso non ho carte che mi servono quindi setto le prime 3 a 1
    else
    {
        printf("\n\nIl mazziere cambia le prime 3 carte");

        for (size_t i = 0; i < 3; i++)
        {
            scarti2[i] = 1;
        }
    }

    //il mazziere pesca le carte nuove e chiamo la funzione di scambio
    printf("\n\nIl mazziere sta pescando..");
    pulisciSchermo();
    attendiInvio();

    for(size_t i = 0; i < 5; i++)
    {
        if(scarti2[i] == 1)
        {
            scambiaCarte (&successiva, i, Mazzomano1);
            distribuisci(Mazzo, carte, seme, Smano2, Cmano2, Mazzomano2, 1);
        }
    }

    //reset di tutto e rivalutazione
    //reimposto a 0 le variabili di frequenza per evitare che prendano valori spazzatura
    for (size_t i = 0; i < 13; i++)
    {
        Cfrequenze2[i] = 0;
    }

    for (size_t i = 0; i < 4; i++)
    {
        Sfrequenze2[i] = 0;
    }

    COPPIA2 = 0;
    //RICHIAMO LE FUNZIONE SULLE STESSE VARIABILI DI PUNTEGGIO PER AGGIORNARLE CON LA NUOVA MANO
    COPPIA2 = controllaCoppia(Cmano2);
    TRISPOKER2 = TrisPoker(Cmano2, Cfrequenze2);
    COLORE2 = trovaColore (Smano2, Sfrequenze2);
    SCALA_SR2 = trovaColore (Smano2, Sfrequenze2);

    //punteggio aggiornato dopo eventuali cambi di carte
    PUNTEGGIO2 = valutaMano (COPPIA2, TRISPOKER2, SCALA_SR2, COLORE2); 

    // --- SCHERMATA 6: RISULTATO FINALE ---
    pulisciSchermo();
    printf("========================================\n");
    printf("           RISULTATO FINALE             \n");
    printf("========================================\n\n");

    //Confronto finale
    if (PUNTEGGIO1 > PUNTEGGIO2)
    {
        printf("\n\nHai vinto, tuo punteggio è:%d\n", PUNTEGGIO1);
    }

    else if (PUNTEGGIO2 > PUNTEGGIO1)
    {
        printf("\n\nIl tuo avversario ha vinto, il suo punteggio è:%d\n", PUNTEGGIO2);
    }

    else 
    {
        printf("\n\nLa partita è finita in parità, il tuo punteggio è %d mentre quello del tuo avversario è %d\n", PUNTEGGIO1, PUNTEGGIO2);
    }


    return 0;
}

void mescola(unsigned int cMazzo[][CARTE])
{
    for (size_t i = 1; i <= MAZZO; i++)
    {
        unsigned int riga;
        unsigned int colonna;

        do
        {
            riga = (unsigned int) rand() % SEMI;
            colonna = (unsigned int)rand() % CARTE;
        } while (cMazzo[riga][colonna] != 0);

        cMazzo[riga][colonna] = (unsigned int)i;
    }
}

void distribuisci(unsigned int cMazzo[][CARTE], const char *ccarte[], const char *cseme[], unsigned int cSmano[], unsigned int cCmano[], unsigned int Mazzomano[], unsigned int flag)
{
    int k = 0;  // Indice della mano che va da 0 a 4
    printf("\t------La tua mano------\n");
    //Il ciclo va da carta_iniziale a carta_iniziale + 5 (escluso).
    // Esempio: se start=1, i va da 1 a 5 (i < 6).
    for (size_t i = 0; i < 5; i++) // cerco la carta i dentro il mazzo con cicli di righe e colonne
    {
        for (size_t righe = 0; righe < SEMI; righe++)
        {
            for (size_t colonne = 0; colonne < CARTE; colonne++)
            {
                if (cMazzo[righe][colonne] == Mazzomano[i])
                {
                    if(flag == 0)
                    {
                        printf("%5s di %-8s%c", ccarte[colonne], cseme[righe], i % 2 == 0 ? '\n' : '\t');
                    }

                    // Salvo i dati nell'array
                    cSmano[k] = (unsigned int)righe;   // Salva il numero del seme (0-3)
                    cCmano[k] = (unsigned int)colonne; // Salva il numero della carta (0-12)
                    // Salvo righe e colonne perchè per ora non mi serve la stringa ma il valore
                    k++; //incremento k e lo uso come indice degli array
                }
            }
        }
    }
}

unsigned int controllaCoppia(unsigned int cCmano[])
{
    unsigned int coppia = 0;
    // Ciclo esterno: Prende la carta di riferimento (dalla 0 alla 3)
    // Ci fermiamo a < 5 perché l'ultima carta non ha nessuno "dopo" con cui confrontarsi
    for (size_t i = 0; i < 4; i++)
    {
        // Ciclo interno: Confronta con tutte le carte SUCCESSIVE
        // Parte da i + 1 per non ricontrollare indietro e non confrontare la carta con se stessa
        for (size_t j = i + 1; j < 5; j++)
        {
            if (cCmano[i] == cCmano[j])
            {
                coppia++;
            }
        }
    }

    return coppia;
}

unsigned int TrisPoker(unsigned int cCmano[], unsigned int Cfrequenze[])
{
    unsigned int valore = 0;
    unsigned int risultato = 0; //variabile che mi servirà per il return perchè questa funzione trova sia poker che tris, ma non posso returnare due variabili diverse quindi applico la logica che se è poker il risultato sarà 4 mentre se è tris sarà 3 

    //Riempimento dell'array di frequenza
    for (size_t mano = 0; mano < 5; mano++) //leggo la mano di 5 carte
    {
        // 1. Leggo che carta è (es. 12)
        valore = cCmano[mano];

        // 2. Vado nella scatola 12 e aggiungo uno
        Cfrequenze[valore] += 1;
    }

    for (size_t j = 0; j < CARTE; j++) //controllo per ogni carta se ho la frequenza adatta per essere un Tris o un Poker
    {
        if (Cfrequenze[j] == 3) //tris
        {
            risultato = 3;
        }

        else if (Cfrequenze[j] == 4) //poker
        {
            risultato = 4;
        }
    }
    //return singolo per due funzioni
    return risultato;

}

unsigned int trovaColore (unsigned int cSmano[], unsigned int Sfrequenze[])
{
    unsigned int valore = 0;
    unsigned int COLORE = 0;
    
    for (size_t mano = 0; mano < 5; mano++) //leggo la mano di 5 carte
    {
        // 1. Leggo il valore del seme(es. 3)
        valore = cSmano[mano]; //in questo caso il valore è il seme

        // 2. Vado nella scatola 3 e aggiungo uno
        Sfrequenze [valore] += 1 ;
    }

    for (size_t j = 0; j < SEMI; j++) //controllo per ogni seme se ho la frequenza adatta per essere un colore
    {
        if (Sfrequenze [j] == 5) //se la frequenza di un seme è 5
        {
            COLORE++;
        }
    }

    return COLORE;
}

unsigned int trovaScala (unsigned int Cfrequenze[])
{
    unsigned int risultato = 0; //variabile che mi serve per il punteggio, stesso meccanismo di TrisPoker
    //Algoritmo Sliding Window per trovare la scala, controllo se esistono 5 carte consecutive nell'array

    for(size_t i = 0; i <= 8; i++) //scorro tutti i possibili inizi della scala da 0 a 8 perchè l'ultima scala possibile inizia col 9
    {
        int contScala = 0; //constScala si resetta ad ogni conteggio di una posizione nuova per evitare di avere valori spazzatura

        for (size_t j = 0; j < 5; j++) //j controlla le 5 caselle consecutive da i se contengono valore 1
        {
            if (Cfrequenze[i + j] == 1)
            {
                contScala++;
            }
        }

        if (contScala == 5)
        {
            risultato = 1;
            break;
        }

    }

    //if per la scala reale massima che il mio algoritmo non può controllare
    if (Cfrequenze[0] == 1 && //Asso
        Cfrequenze[9] == 1 && //10
        Cfrequenze[10] == 1 && //J
        Cfrequenze[11] == 1 && //Q
        Cfrequenze[12] == 1) //K
        {
            risultato = 2;
        }

        return risultato;
}

unsigned int valutaMano (unsigned int COPPIA, unsigned int TRISPOKER, unsigned int SCALA_SR, unsigned int COLORE)
{
    unsigned int punteggio_calcolato = 0;

    //L'ordine degli If è fondamentale
    //Dobbiamo controllare prima i punti più forti per evitare che un punto forte 
    //venga mascherato da uno più debole

    if (SCALA_SR== 2)
    {
        punteggio_calcolato += 8;
    }

    else if (TRISPOKER == 4)
    {
        punteggio_calcolato += 7;
    }

    else if (COPPIA == 1 && TRISPOKER == 3)
    {
        punteggio_calcolato += 6;
    }

    else if (COLORE == 1)
    {
        punteggio_calcolato += 5;
    }

    else if (SCALA_SR == 1)
    {
        punteggio_calcolato += 4;
    }

    else if (TRISPOKER == 3)
    {
        punteggio_calcolato += 3;
    }

    else if (COPPIA == 2)
    {
        punteggio_calcolato += 2;
    }

    else if (COPPIA == 1)
    {
        punteggio_calcolato += 1;
    }

    return punteggio_calcolato;

}

void scambiaCarte (unsigned int *successivo, size_t i, unsigned int Mazzomano[])
{
 Mazzomano[i] = *successivo;
 (*successivo)++;
 
}

void pulisciSchermo(void) 
{
    system("clear");
}

void attendiInvio(void) 
{
    printf("\n\nPremi INVIO per continuare...");
    getchar();
}
