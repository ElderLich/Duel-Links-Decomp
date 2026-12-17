#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity4041(int cardID) noexcept
{
    return sameCard(cardID, 4041);
}
}
