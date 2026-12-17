#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow18773(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow18773,
                         &parameter, row->mask, 0);
}
}
