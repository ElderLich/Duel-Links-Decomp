#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkStoredHandSelection(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->parameter;
    if (parameter == -1)
    {
        const Effect* active = effectState->activeEffect;
        parameter = active ? active->choice : 0;
    }

    return checkHandSlot(player, row->cardID, slot, row->variant, row->predicate,
                         &parameter, row->mask, 0);
}
}
