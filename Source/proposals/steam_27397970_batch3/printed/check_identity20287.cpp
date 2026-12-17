#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity20287(int cardID) noexcept
{
    return sameCard(cardID, 20287);
}
}
