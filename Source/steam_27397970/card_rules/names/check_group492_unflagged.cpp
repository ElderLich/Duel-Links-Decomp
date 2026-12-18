#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup492Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 492) && hasKindFlag(cardID) == 0;
}
}
