#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup167Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 167) && hasKindFlag(cardID) != 0;
}
}
