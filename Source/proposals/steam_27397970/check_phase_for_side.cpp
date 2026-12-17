#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkPhaseForSide(unsigned player, unsigned cardID, int mode, int flags) noexcept
{
    // Unlike the admission checks, this combines the full side values.
    return checkPhase(player ^ duelState->sideFlag, cardID, mode, flags);
}
}
