#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow15522(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow15522,
                    &parameter, row->mask, 4);
}
}
