#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow15312(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow15312Mode0,
                         &parameter, row->mask, 0);
}
}
