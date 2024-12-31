#ifndef POINT_H
#define POINT_H

class punto
{
private:
  int x;
  int y;
public:
  punto(int = 0, int = 0);

  void setX(int);
  int getX() const;

  void setY(int);
  int getY() const;

  bool operator<(const punto &other) const;
  bool operator==(const punto &other) const;

  void print() const;
};

#endif