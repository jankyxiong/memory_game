#include "Rubis.h"

Rubis::Rubis(int n) : value(n) {
}

Rubis::operator int() const {
    return value;
}

std::ostream& operator<<(std::ostream& os, const Rubis& r) {
    os << r.value << (r.value == 1 ? " ruby" : " rubies");
    return os;
}