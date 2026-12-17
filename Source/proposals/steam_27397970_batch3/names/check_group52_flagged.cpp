#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup52Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 52) && hasKindFlag(cardID) != 0;
}
}
