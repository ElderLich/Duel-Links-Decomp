#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow9949(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, deckIdentityRule,
                    &parameter, row->mask, 4);
}
}
