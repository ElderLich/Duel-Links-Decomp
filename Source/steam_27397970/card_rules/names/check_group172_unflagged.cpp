#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup172Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 172) && hasKindFlag(cardID) == 0;
}
}
