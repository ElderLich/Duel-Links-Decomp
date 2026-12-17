#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup33Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 33) && hasKindFlag(cardID) != 0;
}
}
