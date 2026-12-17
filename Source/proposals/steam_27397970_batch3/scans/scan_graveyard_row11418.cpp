#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow11418(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow11418,
                         &parameter, row->mask, 0x1000);
}
}
