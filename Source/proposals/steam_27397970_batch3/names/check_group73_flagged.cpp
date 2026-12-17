#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup73Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 73) && hasKindFlag(cardID) != 0;
}
}
