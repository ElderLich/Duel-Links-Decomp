#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow17267(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow17267,
                         &parameter, row->mask, 0);
}
}
