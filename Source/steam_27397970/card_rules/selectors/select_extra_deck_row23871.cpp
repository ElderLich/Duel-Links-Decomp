#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow23871(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 0x200);
}
}
