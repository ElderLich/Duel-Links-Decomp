#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup636Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 636) && hasKindFlag(cardID) == 0;
}
}
