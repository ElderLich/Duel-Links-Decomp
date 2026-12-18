#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" FieldTest effectFieldTest(Effect* effect) noexcept
{
    const RegistryRow* row = findEffectRow(effect, nullptr);
    return row ? row->fieldTest : nullptr;
}
}
