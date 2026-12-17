#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup111Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 111) && hasKindFlag(cardID) == 0;
}
}
