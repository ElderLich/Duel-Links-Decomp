#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow6439(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, differentSelectionKey,
                         &parameter, row->mask, 8);
}
}
