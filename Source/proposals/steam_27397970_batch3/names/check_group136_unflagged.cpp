#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup136Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 136) && hasKindFlag(cardID) == 0;
}
}
