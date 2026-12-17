#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow12586(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterGraveyardRow8806,
                    &parameter, row->mask, 0x80);
}
}
