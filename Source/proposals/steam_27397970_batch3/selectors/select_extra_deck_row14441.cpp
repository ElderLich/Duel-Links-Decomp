#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow14441(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterHandRow14440, nullptr, row->mask, 0x42);
}
}
