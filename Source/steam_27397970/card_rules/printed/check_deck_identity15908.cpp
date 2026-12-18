#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkDeckIdentity15908(int side, int slot) noexcept
{
    return sameCard(listedID(side, slot, deckCards), 15908);
}
}
