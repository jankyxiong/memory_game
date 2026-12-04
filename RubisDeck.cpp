#include "RubisDeck.h"
#include <array>

// Builds the 7 rubies: three 1s, two 2s, one 3, one 4.
RubisDeck::RubisDeck()
{
    // {value, how many}
    const std::array<std::pair<int, int>, 4> distribution{{
        {1, 3}, {2, 2}, {3, 1}, {4, 1}
    }};

    for (const auto& d : distribution)
        for (int i = 0; i < d.second; ++i)
            items.push_back(new Rubis(d.first));
}

RubisDeck& RubisDeck::make_RubisDeck()
{
    static RubisDeck deck;   // created on first call, same object every time after
    return deck;
}