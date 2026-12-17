#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup63Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 63) && hasKindFlag(cardID) == 0;
}
}
