#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow8806(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow8806,
                         &parameter, row->mask, 0x8000);
}
}
