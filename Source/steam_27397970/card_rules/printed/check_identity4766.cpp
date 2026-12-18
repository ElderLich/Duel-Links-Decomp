#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4766(int cardID) noexcept
{
    return sameCard(cardID, 4766);
}
}
