#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkDeckIdentity4909(int side, int slot) noexcept
{
    return sameCard(listedID(side, slot, deckCards), 4909);
}
}
