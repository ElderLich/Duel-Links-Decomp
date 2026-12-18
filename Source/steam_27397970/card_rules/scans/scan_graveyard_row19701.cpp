#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow19701(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow19701,
                         &parameter, row->mask, 8);
}
}
