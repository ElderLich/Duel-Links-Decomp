#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup329Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 329) && hasKindFlag(cardID) != 0;
}
}
