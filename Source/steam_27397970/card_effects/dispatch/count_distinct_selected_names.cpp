#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int countDistinctSelectedNames(Effect* effect, unsigned player, unsigned short cardID, unsigned variant) noexcept
{
    return countSelectionNames(effect, player, cardID, variant, 0);
}
}
