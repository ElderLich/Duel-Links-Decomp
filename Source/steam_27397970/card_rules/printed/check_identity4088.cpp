#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4088(int cardID) noexcept
{
    return sameCard(cardID, 4088);
}
}
