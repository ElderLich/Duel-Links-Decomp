#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkBackRowWithoutReversal(unsigned player, unsigned cardID, int mode, int flags) noexcept
{
    if (duelState->sideFlag)
        return 1;
    return visitPhaseBackRow(player, cardID, 0, mode, flags);
}
}
