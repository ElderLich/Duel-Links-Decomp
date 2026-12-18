#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup106Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 106) && hasKindFlag(cardID) != 0;
}
}
