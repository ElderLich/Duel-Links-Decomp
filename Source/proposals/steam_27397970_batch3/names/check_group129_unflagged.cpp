#include "names.hpp"

namespace steam_names
{
extern "C" int checkGroup129Unflagged(int cardID) noexcept
{
    return belongsTo(cardID, 129) && hasKindFlag(cardID) == 0;
}
}
