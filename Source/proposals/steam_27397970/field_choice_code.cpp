#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int fieldChoiceCode(Effect* effect) noexcept
{
    const RegistryRow* row = findEffectRow(effect, nullptr);
    if (!row || !row->fieldTest)
        return 0;

    const int found = scanField(effect, row->fieldTest, 0, searchMode(*effect), 0);
    return found ? 2 : 0;
}
}
