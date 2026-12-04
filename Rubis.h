#ifndef RUBIS_H
#define RUBIS_H

#include <iostream>

class RubisDeck;

// Only RubisDeck can create Rubis objects.
class Rubis {
  friend class RubisDeck;

private:
  int value; 

  // Creates a Rubis worth n rubies (1-4).
  explicit Rubis(int n);

public:
  operator int() const;

  friend std::ostream& operator<<(std:: ostream& os, const Rubis& r);
};

#endif // DEBUG