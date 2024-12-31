#include "../include/funzioni.h"
#include "../include/punto.h"
#include "../include/nave.h"

// Funzione per calcolare le possibili seconde coordinate
std::vector<punto> calcolaPossibiliSecondeCoordinate(const punto &start, int lunghezza, const std::vector<punto> &puntiOccupati) {
    std::vector<punto> possibili;
    int x = start.getX();
    int y = start.getY();

    // Genera le quattro possibili direzioni
    std::vector<punto> candidati = {
        punto(x + lunghezza - 1, y), // Destra
        punto(x - lunghezza + 1, y), // Sinistra
        punto(x, y + lunghezza - 1), // Sopra
        punto(x, y - lunghezza + 1)  // Sotto
    };

    // Verifica che i punti siano validi e non occupati
    for (const auto &candidato : candidati) {
        bool occupato = false;
        for (const auto &p : puntiOccupati) {
            if (p.getX() == candidato.getX() && p.getY() == candidato.getY()) {
                occupato = true;
                break;
            }
        }
        if (!occupato) {
            possibili.push_back(candidato);
        }
    }

    return possibili;
}

// Funzione per verificare se le coordinate sono valide
bool coordinateValide(int x, int y, int dimensioneGriglia) {
    return x >= 0 && x < dimensioneGriglia && y >= 0 && y < dimensioneGriglia;
}

// Funzione per stampare lo stato attuale della griglia
void stampaGriglia(int dimensioneGriglia, const std::vector<punto> &puntiOccupati) {
  std::cout << "_" << "_" << "___";
  for (int k = 0; k < dimensioneGriglia ; ++k){
    std::cout << "__" << k << "__";
  }
  std::cout<<std::endl;
    for (int i = 0; i < dimensioneGriglia; ++i) {
      std::cout << "_" << "_" << i << "_" << "_";
        for (int j = 0; j < dimensioneGriglia; ++j) {
            bool occupato = false;
            for (const auto &p : puntiOccupati) {
                if (p.getX() == j && p.getY() == i) {
                    occupato = true;
                    break;
                }
            }
            if (occupato) {
                std::cout << "  #  ";
            } else {
                std::cout << "  *  ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

// Funzione per inserire navi automaticamente per il secondo giocatore
void inserisciNaviAutomatiche(int dimensioneGriglia, std::vector<nave> &naviGiocatore, std::vector<punto> &puntiOccupatiGiocatore) {
    int naviDiLunghezza1 = 4;
    int naviDiLunghezza2 = 3;
    int naviDiLunghezza3 = 2;
    int naviDiLunghezza4 = 1;
    int naveIndex = 0;

    auto coordinataNonOccupata = [&](const punto &p) -> bool {
        for (const auto &pOccupato : puntiOccupatiGiocatore) {
            if (pOccupato.getX() == p.getX() && pOccupato.getY() == p.getY()) {
                return false;
            }
        }
        return true;
    };

    auto generaPuntoCasuale = [&]() -> punto {
        int x = rand() % dimensioneGriglia;
        int y = rand() % dimensioneGriglia;
        return punto(x, y);
    };

    auto inserisciNave = [&](int lunghezza, int numeroNavi) {
        for (int i = 0; i < numeroNavi; ++i, ++naveIndex) {
            while (true) {
                punto start = generaPuntoCasuale();

                if (!coordinataNonOccupata(start)) {
                    continue;
                }

                auto possibiliSeconde = calcolaPossibiliSecondeCoordinate(start, lunghezza, puntiOccupatiGiocatore);

                possibiliSeconde.erase(std::remove_if(possibiliSeconde.begin(), possibiliSeconde.end(), [&](const punto &p) {
                    return !coordinateValide(p.getX(), p.getY(), dimensioneGriglia) || !coordinataNonOccupata(p);
                }), possibiliSeconde.end());

                if (possibiliSeconde.empty()) {
                    continue;
                }

                punto end = possibiliSeconde[rand() % possibiliSeconde.size()];

                try {
                    nave nuovaNave(start, end);
                    naviGiocatore.emplace_back(nuovaNave);
                    std::vector<punto> puntiNave = nuovaNave.getPuntiOccupati();
                    puntiOccupatiGiocatore.insert(puntiOccupatiGiocatore.end(), puntiNave.begin(), puntiNave.end());
                    break;
                } catch (const std::invalid_argument &e) {
                    continue;
                }
            }
        }
    };

    inserisciNave(1, naviDiLunghezza1);
    inserisciNave(2, naviDiLunghezza2);
    inserisciNave(3, naviDiLunghezza3);
    inserisciNave(4, naviDiLunghezza4);

    std::cout << "Campo da gioco del secondo giocatore dopo l'inserimento automatico:\n";
    stampaGriglia(dimensioneGriglia, puntiOccupatiGiocatore);
}

// Modifica del codice esistente
void inserisciNavi(int numNavi, std::vector<nave> &naviGiocatore, std::vector<punto> &puntiOccupatiGiocatore, const std::string &nomeGiocatore) {
    const int dimensioneGriglia = 10; // Dimensione della griglia di gioco

    std::cout << "Inserisci le coordinate per le navi di " << nomeGiocatore << ":\n";

    // Definizione del numero di navi per ciascuna lunghezza
    int naviDiLunghezza1 = 4;
    int naviDiLunghezza2 = 3;
    int naviDiLunghezza3 = 2;
    int naviDiLunghezza4 = 1;

    int naveIndex = 0;

    auto coordinataNonOccupata = [&](const punto &p) -> bool {
        for (const auto &pOccupato : puntiOccupatiGiocatore) {
            if (pOccupato.getX() == p.getX() && pOccupato.getY() == p.getY()) {
                return false;
            }
        }
        return true;
    };

    // Inserimento navi di lunghezza 1
    for (int i = 0; i < naviDiLunghezza1; ++i, ++naveIndex) {
        while (true) {
            int x, y;
            std::cout << "Nave " << naveIndex + 1 << " (lunghezza 1) - Inserisci le coordinate (x, y): ";
            std::cin >> x >> y;

            // Controlla che le coordinate siano valide
            if (!coordinateValide(x, y, dimensioneGriglia)) {
                std::cout << "Errore: le coordinate devono essere comprese tra 0 e " << dimensioneGriglia - 1 << ". Riprova.\n";
                continue;
            }

            punto start(x, y);

            if (!coordinataNonOccupata(start)) {
                std::cout << "Errore: la coordinata (" << x << ", " << y << ") è già occupata. Riprova.\n";
                continue;
            }

            try {
                punto end(x, y);
                nave nuovaNave(start, end);
                naviGiocatore.emplace_back(nuovaNave);
                puntiOccupatiGiocatore.push_back(start);
                stampaGriglia(dimensioneGriglia, puntiOccupatiGiocatore);
                break; // Esci dal ciclo
            } catch (const std::invalid_argument &e) {
                std::cerr << "Errore: " << e.what() << ". Riprova.\n";
            }
        }
    }

    // Inserimento navi di lunghezza maggiore di 1
    auto inserisciNaveDiLunghezza = [&](int lunghezza, int numeroNavi) {
        for (int i = 0; i < numeroNavi; ++i, ++naveIndex) {
            while (true) {
                int x1, y1;
                std::cout << "Nave " << naveIndex + 1 << " (lunghezza " << lunghezza << ") - Inserisci la prima coordinata (x1, y1): ";
                std::cin >> x1 >> y1;

                // Controlla che le coordinate siano valide
                if (!coordinateValide(x1, y1, dimensioneGriglia)) {
                    std::cout << "Errore: le coordinate devono essere comprese tra 0 e " << dimensioneGriglia - 1 << ". Riprova.\n";
                    continue;
                }

                punto start(x1, y1);

                if (!coordinataNonOccupata(start)) {
                    std::cout << "Errore: la coordinata (" << x1 << ", " << y1 << ") è già occupata. Riprova.\n";
                    continue;
                }

                // Calcola le possibili seconde coordinate
                auto possibiliSeconde = calcolaPossibiliSecondeCoordinate(start, lunghezza, puntiOccupatiGiocatore);

                // Filtra le coordinate fuori dalla griglia o già occupate
                possibiliSeconde.erase(std::remove_if(possibiliSeconde.begin(), possibiliSeconde.end(), [&](const punto &p) {
                    return !coordinateValide(p.getX(), p.getY(), dimensioneGriglia) || !coordinataNonOccupata(p);
                }), possibiliSeconde.end());

                if (possibiliSeconde.empty()) {
                    std::cout << "Errore: nessuna seconda coordinata valida trovata. Inserisci di nuovo la prima coordinata.\n";
                    continue;
                }

                std::cout << "Scegli una delle seguenti coordinate valide per il secondo punto:\n";
                for (size_t j = 0; j < possibiliSeconde.size(); ++j) {
                    std::cout << j + 1 << ") (" << possibiliSeconde[j].getX() << ", " << possibiliSeconde[j].getY() << ")\n";
                }

                int scelta;
                while (true) {
                    std::cin >> scelta;
                    if (scelta >= 1 && scelta <= static_cast<int>(possibiliSeconde.size())) {
                        break; // Esce dal ciclo solo se la scelta è valida
                    }
                    std::cout << "Errore: scelta non valida. Riprova inserendo un numero tra 1 e " << possibiliSeconde.size() << ":\n";
                }

                punto end = possibiliSeconde[scelta - 1];

                try {
                    nave nuovaNave(start, end);
                    naviGiocatore.emplace_back(nuovaNave);
                    std::vector<punto> puntiNave = nuovaNave.getPuntiOccupati();
                    puntiOccupatiGiocatore.insert(puntiOccupatiGiocatore.end(), puntiNave.begin(), puntiNave.end());
                    stampaGriglia(dimensioneGriglia, puntiOccupatiGiocatore);
                    break; // Esci dal ciclo
                } catch (const std::invalid_argument &e) {
                    std::cerr << "Errore: " << e.what() << ". Riprova.\n";
                }
            }
        }
    };

    inserisciNaveDiLunghezza(2, naviDiLunghezza2);
    inserisciNaveDiLunghezza(3, naviDiLunghezza3);
    inserisciNaveDiLunghezza(4, naviDiLunghezza4);
}

// funzione che stampa i punti inseriti ogni volta che un giocatore fa una mossa
void stampaPuntiInseriti(const std::string &nomeGiocatore, const std::vector<punto> &colpiMancati, const std::vector<punto> &colpiASegno) {
    std::cout << "Punti inseriti da " << nomeGiocatore << ":\n";
    std::cout << " - Colpi a segno: ";
    for (const auto &p : colpiASegno) {
        std::cout << "(" << p.getX() << ", " << p.getY() << ") ";
    }
    std::cout << "\n - Colpi mancati: ";
    for (const auto &p : colpiMancati) {
        std::cout << "(" << p.getX() << ", " << p.getY() << ") ";
    }
    std::cout << "\n";
}

// funzione che serve per gestrire se il giocatore gioca contro il computer
void gestisciTurno(const std::string &nomeGiocatore, 
                   std::vector<punto> &puntiOccupatiAvversario, 
                   std::vector<punto> &colpiMancatiGiocatore, 
                   std::vector<punto> &codaAttacchiGiocatore, 
                   std::vector<punto> &colpiASegnoGiocatore,
                   bool attaccoCasuale) {
    int x, y;
    while (true) {
        punto attacco(0, 0);

        if (attaccoCasuale && !codaAttacchiGiocatore.empty()) {
            // Se ci sono punti nella coda, colpisci il primo
            attacco = codaAttacchiGiocatore.back();
            codaAttacchiGiocatore.pop_back();
            x = attacco.getX();
            y = attacco.getY();
            std::cout << nomeGiocatore << " attacca prioritariamente le coordinate: (" << x << ", " << y << ")\n";
        } else if (attaccoCasuale) {
            // Genera coordinate casuali
            x = rand() % 10;
            y = rand() % 10;
            std::cout << nomeGiocatore << " attacca casualmente le coordinate: (" << x << ", " << y << ")\n";
            attacco = punto(x, y);
        } else {
            // Input manuale
            std::cout << nomeGiocatore << ", inserisci le coordinate da attaccare (x y): ";
            std::cin >> x >> y;
            attacco = punto(x, y);
        }

        if (x >= 0 && x < 10 && y >= 0 && y < 10) {
            if (std::find(colpiMancatiGiocatore.begin(), colpiMancatiGiocatore.end(), attacco) == colpiMancatiGiocatore.end()) {
                auto it = std::find(puntiOccupatiAvversario.begin(), puntiOccupatiAvversario.end(), attacco);
                if (it != puntiOccupatiAvversario.end()) {
                    // Colpo a segno
                    std::cout << "Colpito!\n";
                    puntiOccupatiAvversario.erase(it);

                    // Aggiungi il punto a colpi a segno
                    colpiASegnoGiocatore.push_back(attacco);

                    // Aggiungi i punti adiacenti alla coda
                    std::vector<punto> adiacenti = {
                        punto(x + 1, y), punto(x - 1, y),
                        punto(x, y + 1), punto(x, y - 1)
                    };

                    for (const auto &p : adiacenti) {
                        if (p.getX() >= 0 && p.getX() < 10 && p.getY() >= 0 && p.getY() < 10 &&
                            std::find(colpiMancatiGiocatore.begin(), colpiMancatiGiocatore.end(), p) == colpiMancatiGiocatore.end() &&
                            std::find(codaAttacchiGiocatore.begin(), codaAttacchiGiocatore.end(), p) == codaAttacchiGiocatore.end()) {
                            codaAttacchiGiocatore.push_back(p);
                        }
                    }

                } else {
                    // Colpo mancato
                    std::cout << "Mancato.\n";
                    colpiMancatiGiocatore.push_back(attacco);
                }

                // Stampa dei punti inseriti
                // stampaPuntiInseriti(nomeGiocatore, colpiMancatiGiocatore, colpiASegnoGiocatore);
                
                break;
            } else if (!attaccoCasuale) {
                std::cout << "Coordinate già attaccate. Riprova.\n";
            }
        } else if (!attaccoCasuale) {
            std::cout << "Coordinate fuori dal campo di gioco. Riprova.\n";
        }

        if (attaccoCasuale && codaAttacchiGiocatore.empty()) break; // Termina il turno casuale se non ci sono più priorità
    }
    stampaPuntiInseriti(nomeGiocatore, colpiMancatiGiocatore, colpiASegnoGiocatore);
}
