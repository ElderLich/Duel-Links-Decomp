#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow11371(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow11371, nullptr, row->mask, 0x80);
}
}
