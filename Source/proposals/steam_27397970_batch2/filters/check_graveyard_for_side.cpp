#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkGraveyardForSide(unsigned player, unsigned cardID, int mode, int flags) noexcept
{
    return visitPhasePile(player ^ duelState->sideFlag, cardID, 16, mode, flags);
}
}
