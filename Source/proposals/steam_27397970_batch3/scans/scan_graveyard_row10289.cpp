#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow10289(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow10289,
                         &parameter, row->mask, 8);
}
}
