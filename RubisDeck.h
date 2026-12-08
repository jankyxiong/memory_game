// rubis.h  (minimal version so RubisDeck compiles)
#ifndef RUBISDECK_H
#define RUBISDECK_H

#include <ostream>
#include "DeckFactory.h"
#include "Rubis.h"

class RubisDeck : public DeckFactory<Rubis> {
    RubisDeck();

public:
    static RubisDeck& make_RubisDeck();
};

#endif