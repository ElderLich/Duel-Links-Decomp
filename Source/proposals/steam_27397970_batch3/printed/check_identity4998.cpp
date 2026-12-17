#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4998(int cardID) noexcept
{
    return sameCard(cardID, 4998);
}
}
