#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18183(const SelectionRow* row, int player, unsigned short variant) noexcept
{
    return scanGraveyard(player, row->cardID, variant,
                         nullptr, nullptr, row->mask, 1);
}
}
