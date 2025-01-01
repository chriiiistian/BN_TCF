#include <iostream>
#include <cmath> // Per abs()
#include <stdexcept> // Per std::invalid_argument

using namespace std;

#include "../include/nave.h"
#include "../include/punto.h"

// Costruttore
nave::nave(const punto &inizio, const punto &fine, int lunghezza)
    : inizio(inizio), fine(fine) {
    // Calcolo automatico della lunghezza
    if (inizio.getX() == fine.getX()) {
        this->lunghezza = std::abs(fine.getY() - inizio.getY()) + 1;
    } else if (inizio.getY() == fine.getY()) {
        this->lunghezza = std::abs(fine.getX() - inizio.getX()) + 1;
    } else {
        throw std::invalid_argument("La nave deve essere orizzontale o verticale.");
    }

    // Verifica opzionale della lunghezza passata
    if (lunghezza != 0 && this->lunghezza != lunghezza) {
        throw std::invalid_argument("Lunghezza specificata non corrisponde alle coordinate.");
    }
}

// Metodo per calcolare i punti occupati
std::vector<punto> nave::getPuntiOccupati() const {
    std::vector<punto> punti;

    if (inizio.getX() == fine.getX()) {
        // Segmento verticale
        int minY = std::min(inizio.getY(), fine.getY());
        for (int i = 0; i < lunghezza; ++i) {
            punti.emplace_back(inizio.getX(), minY + i);
        }
    } else if (inizio.getY() == fine.getY()) {
        // Segmento orizzontale
        int minX = std::min(inizio.getX(), fine.getX());
        for (int i = 0; i < lunghezza; ++i) {
            punti.emplace_back(minX + i, inizio.getY());
        }
    }

    return punti;
}

int nave::getLunghezza() const {
  return lunghezza;
}

// Metodo per stampare la nave
void nave::print() const {
    std::cout << "Nave: Inizio (" << inizio.getX() << ", " << inizio.getY() << ") - "
              << "Fine (" << fine.getX() << ", " << fine.getY() << ") - "
              << "Lunghezza: " << lunghezza << std::endl;
}

// Distruttore
nave::~nave() {}
