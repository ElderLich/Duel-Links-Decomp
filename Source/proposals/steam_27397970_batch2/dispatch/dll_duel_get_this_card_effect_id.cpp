#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int DLL_DuelGetThisCardEffectID(unsigned player, int position) noexcept
{
    return readCardEffectID(player, position, 1, nullptr);
}
}
