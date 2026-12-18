#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow10374(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow10374,
                         &parameter, row->mask, 0);
}
}
