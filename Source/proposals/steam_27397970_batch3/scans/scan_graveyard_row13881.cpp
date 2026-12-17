#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow13881(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow15312Mode0,
                         &parameter, row->mask, 8);
}
}
