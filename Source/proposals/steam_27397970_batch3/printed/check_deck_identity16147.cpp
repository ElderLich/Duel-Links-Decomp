#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkDeckIdentity16147(int side, int slot) noexcept
{
    return sameCard(listedID(side, slot, deckCards), 16147);
}
}
