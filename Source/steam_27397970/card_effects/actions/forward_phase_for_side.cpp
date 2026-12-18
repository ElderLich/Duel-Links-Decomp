#include "actions.hpp"

namespace steam_actions
{
extern "C" int forwardPhaseForSide(unsigned player, int cardID, unsigned mode) noexcept
{
    return phaseForPlayer(player ^ duelState->sideFlag, cardID, mode);
}
}
