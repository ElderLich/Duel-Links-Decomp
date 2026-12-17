#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow15515(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow15515,
                         &parameter, row->mask, 0x1000);
}
}
