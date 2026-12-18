#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkHandIdentity16808(int side, int slot) noexcept
{
    return sameCard(listedID(side, slot, handCards), 16808);
}
}
