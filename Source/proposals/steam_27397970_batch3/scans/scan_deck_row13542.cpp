#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow13542(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, differentSelectionKey,
                    &parameter, row->mask, 4);
}
}
