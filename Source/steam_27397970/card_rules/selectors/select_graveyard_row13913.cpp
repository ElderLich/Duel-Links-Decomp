#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13913(const SelectionRow* row, int player, unsigned char value) noexcept
{
    const unsigned mask = row->mask & (0xfffffff1u | value);
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, mask, 0);
}
}
