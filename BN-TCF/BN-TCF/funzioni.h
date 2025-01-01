#ifndef FUNZIONI_H
#define FUNZIONI_H

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "nave.h"
#include "punto.h"

std::vector<punto> calcolaPossibiliSecondeCoordinate(const punto &, int , const std::vector<punto> &);
bool coordinateValide(int , int , int);
void stampaGriglia(int, const std::vector<punto> &);
void inserisciNaviAutomatiche(int, std::vector<nave> &, std::vector<punto> &);
void inserisciNavi(int, std::vector<nave> &, std::vector<punto> &, const std::string &);
void stampaPuntiInseriti(const std::string &, const std::vector<punto> &, const std::vector<punto> &);
void gestisciTurno(const std::string &, std::vector<punto> &, std::vector<punto> &, std::vector<punto> &, std::vector<punto> &,bool attaccoCasuale = false);

#endif