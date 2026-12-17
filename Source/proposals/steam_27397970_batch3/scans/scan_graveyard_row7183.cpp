#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow7183(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, differentSelectionKey,
                         &parameter, row->mask, 0x1000);
}
}
