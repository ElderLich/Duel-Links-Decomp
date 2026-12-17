#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkDeckIdentity17259(int side, int slot) noexcept
{
    return sameCard(listedID(side, slot, deckCards), 17259);
}
}
