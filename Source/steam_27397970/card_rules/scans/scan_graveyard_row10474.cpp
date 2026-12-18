#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow10474(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow10474,
                         &parameter, row->mask, 0x8000);
}
}
