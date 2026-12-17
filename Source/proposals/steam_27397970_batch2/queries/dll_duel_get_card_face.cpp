#include "queries.hpp"

namespace steam_queries
{
extern "C" int DLL_DuelGetCardFace(unsigned player, int zone, int index) noexcept
{
    return readCardFace(player, zone, index);
}
}
