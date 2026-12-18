#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int scanEffectField(Effect* effect, FieldTest matches, unsigned excluded) noexcept
{
    return scanField(effect, matches, excluded, searchMode(*effect), 0);
}
}
