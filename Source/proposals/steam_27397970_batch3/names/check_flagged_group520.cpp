#include "names.hpp"

namespace steam_names
{
extern "C" int checkFlaggedGroup520(int cardID) noexcept
{
    return hasKindFlag(cardID) != 0 && belongsTo(cardID, 520);
}
}
