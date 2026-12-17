#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup299Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 299) && hasKindFlag(cardID) != 0;
}
}
