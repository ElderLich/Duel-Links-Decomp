#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity18825(int cardID) noexcept
{
    return sameCard(cardID, 18825);
}
}
