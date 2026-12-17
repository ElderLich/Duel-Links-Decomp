#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity5069(int cardID) noexcept
{
    return sameCard(cardID, 5069);
}
}
