#include "duel_selection.h"

namespace steam_state
{
extern "C" __declspec(dllexport) int differentSelectionKey(int, int, int, int, const SelectionCard* card, const int* excluded) noexcept
{
    const int flags = card->flags;
    const int instance = (flags >> 8) * 2 + (flags & 1);
    return instance != *excluded;
}
}

