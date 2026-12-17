#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup444Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 444) && hasKindFlag(cardID) == 0;
}
}
