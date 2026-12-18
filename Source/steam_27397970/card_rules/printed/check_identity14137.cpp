#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity14137(int cardID) noexcept
{
    return sameCard(cardID, 14137);
}
}
