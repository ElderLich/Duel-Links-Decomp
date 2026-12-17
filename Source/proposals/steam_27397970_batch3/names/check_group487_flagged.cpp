#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup487Flagged(int cardID) noexcept
{
    return belongsTo(cardID, 487) && hasKindFlag(cardID) != 0;
}
}
