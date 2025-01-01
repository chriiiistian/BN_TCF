#ifndef NAVE_H
#define NAVE_H

#include "punto.h"
#include <vector> // Per std::vector

class nave
{
private:
  punto inizio;
  punto fine;
  int lunghezza;
public:
  nave(const punto &, const punto &, int = 0);
  int getLunghezza() const;
  void print() const;
  std::vector<punto> getPuntiOccupati() const; // Metodo per ottenere i punti occupati
  ~nave();
};

#endif