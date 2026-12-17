#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4007(int cardID) noexcept
{
    return sameCard(cardID, 4007);
}
}
