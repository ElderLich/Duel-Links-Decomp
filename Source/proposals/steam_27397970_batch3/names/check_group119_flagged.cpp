#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup119Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 119) && hasKindFlag(cardID) != 0;
}
}
