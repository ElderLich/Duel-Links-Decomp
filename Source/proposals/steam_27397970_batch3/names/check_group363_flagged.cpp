#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup363Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 363) && hasKindFlag(cardID) != 0;
}
}
