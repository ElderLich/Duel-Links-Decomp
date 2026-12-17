#include "queries.hpp"

namespace steam_queries
{
extern "C" void DLL_DuelGetCardBasicVal(unsigned player, int zone, int index, BasicValues* output) noexcept
{
    readBasicValues(player, zone, index, output);
}
}
