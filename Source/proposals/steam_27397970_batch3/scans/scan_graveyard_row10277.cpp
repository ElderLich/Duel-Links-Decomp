#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow10277(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow10277,
                         &parameter, row->mask, 8);
}
}
