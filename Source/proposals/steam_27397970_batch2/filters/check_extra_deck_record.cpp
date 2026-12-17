#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkExtraDeckRecord(unsigned player, unsigned cardID, int mode, int flags) noexcept
{
    return visitPhaseRecord(player ^ duelState->sideFlag, cardID, 18, mode, flags);
}
}
