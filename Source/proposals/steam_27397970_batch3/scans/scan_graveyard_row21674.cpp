#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow21674(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow21595,
                         &parameter, row->mask, 0);
}
}
