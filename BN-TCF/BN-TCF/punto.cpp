#include <iostream>

using namespace std;

#include "../include/punto.h"

punto::punto(int xValue, int yValue) {
  
    setX(xValue);
    setY(yValue);
    
}

void punto::setX(int xValue) {
  x = xValue;
}

int punto::getX() const {
  return x;
}

void punto::setY(int yValue) {
  y = yValue;
}

int punto::getY() const {
  return y;
}

bool punto::operator<(const punto &other) const {
        return x < other.x || (x == other.x && y < other.y);
    }

bool punto::operator==(const punto &other) const {
    return x == other.x && y == other.y;
}

void punto::print() const {
  cout << '[' << getX() << ", " << getY() << ']';

}

