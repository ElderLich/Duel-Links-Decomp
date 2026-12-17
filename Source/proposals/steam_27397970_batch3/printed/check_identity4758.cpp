#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4758(int cardID) noexcept
{
    return sameCard(cardID, 4758);
}
}
