#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkDeckIdentity9198(int side, int slot) noexcept
{
    return sameCard(listedID(side, slot, deckCards), 9198);
}
}
