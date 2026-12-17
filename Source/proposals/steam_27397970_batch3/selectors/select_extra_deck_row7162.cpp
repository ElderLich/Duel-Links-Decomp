#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow7162(const SelectionRow* row, int player, int variant) noexcept
{
    return scanExtraDeck(player, row->cardID, variant,
                         nullptr, nullptr, row->mask, 0);
}
}
