#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity5222(int cardID) noexcept
{
    return sameCard(cardID, 5222);
}
}
