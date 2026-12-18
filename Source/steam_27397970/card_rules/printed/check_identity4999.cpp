#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4999(int cardID) noexcept
{
    return sameCard(cardID, 4999);
}
}
