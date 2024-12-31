#include <iostream>
#include "../include/funzioni.h"

int main() {
    try {
        srand(static_cast<unsigned>(time(0))); // Inizializza il generatore di numeri casuali
        const int NUM_NAVI = 10; // Numero di navi per giocatore

        // Vettori per le navi dei due giocatori
        std::vector<nave> naviGiocatore1;
        std::vector<nave> naviGiocatore2;

        // Vettori per i punti occupati e mancati dei due giocatori
        std::vector<punto> puntiOccupatiGiocatore1;
        std::vector<punto> puntiOccupatiGiocatore2;
        std::vector<punto> colpiMancatiGiocatore1;
        std::vector<punto> colpiMancatiGiocatore2;
        std::vector<punto> codaAttacchiGiocatore2;
        std::vector<punto> colpiASegnoGiocatore1;
        std::vector<punto> colpiASegnoGiocatore2;

        // Scelta della modalità di inserimento delle navi del secondo giocatore
        std::cout << "Vuoi che le navi del secondo giocatore vengano inserite casualmente? (s/n): ";
        char scelta;
        std::cin >> scelta;

        bool naviSecondoGiocatoreCasuali = (scelta == 's' || scelta == 'S');

        // Inserimento navi per il Giocatore 1
        // inserisciNavi(NUM_NAVI, naviGiocatore1, puntiOccupatiGiocatore1, "Giocatore 1");
        inserisciNaviAutomatiche(NUM_NAVI, naviGiocatore1, puntiOccupatiGiocatore1);


        if (naviSecondoGiocatoreCasuali) {
            inserisciNaviAutomatiche(NUM_NAVI, naviGiocatore2, puntiOccupatiGiocatore2);
        } else {
            inserisciNavi(NUM_NAVI, naviGiocatore2, puntiOccupatiGiocatore2, "Giocatore 2");
        }

        // Inizio del ciclo di verifica dei punti inseriti dai giocatori
        while (!puntiOccupatiGiocatore1.empty() && !puntiOccupatiGiocatore2.empty()) {
            std::cout << "\n";
            std::vector<punto> codaAttacchiVuota;
            gestisciTurno("Giocatore 1", puntiOccupatiGiocatore2, colpiMancatiGiocatore1, codaAttacchiVuota, colpiASegnoGiocatore1, false);
            if (puntiOccupatiGiocatore2.empty()) break;

            gestisciTurno("Giocatore 2", puntiOccupatiGiocatore1, colpiMancatiGiocatore2, codaAttacchiGiocatore2, colpiASegnoGiocatore2, naviSecondoGiocatoreCasuali);
        }

        // Determinazione del vincitore
        if (puntiOccupatiGiocatore1.empty()) {
            std::cout << "Giocatore 2 ha vinto!\n";
        } else {
            std::cout << "Giocatore 1 ha vinto!\n";
        }

    } catch (const std::exception &e) {
        std::cerr << "Errore generico: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
