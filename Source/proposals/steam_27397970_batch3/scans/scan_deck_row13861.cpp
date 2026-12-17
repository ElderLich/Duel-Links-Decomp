#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow13861(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterGraveyardRow15312Mode0,
                    &parameter, row->mask, 4);
}
}
