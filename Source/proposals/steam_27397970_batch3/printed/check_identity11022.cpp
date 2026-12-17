#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity11022(int cardID) noexcept
{
    return sameCard(cardID, 11022);
}
}
