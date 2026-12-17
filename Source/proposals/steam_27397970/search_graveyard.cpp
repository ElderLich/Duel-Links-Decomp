#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int searchGraveyard(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int key = row->parameter == -1 ? value : row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, row->predicate,
                         &key, row->mask, 0x1000);
}
}
