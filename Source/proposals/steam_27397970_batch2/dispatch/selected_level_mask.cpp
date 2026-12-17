#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" unsigned selectedLevelMask(Effect* effect, unsigned player, unsigned short cardID, unsigned variant) noexcept
{
    return collectSelectionLevels(effect, player, cardID, variant, nullptr);
}
}
