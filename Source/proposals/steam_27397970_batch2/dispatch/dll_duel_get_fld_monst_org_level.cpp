#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int DLL_DuelGetFldMonstOrgLevel(unsigned player, int position) noexcept
{
    return resolveMonsterLevel(nullptr, player, position, 1);
}
}
