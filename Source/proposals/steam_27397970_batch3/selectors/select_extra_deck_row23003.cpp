#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow23003(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow23003, nullptr, row->mask, 0x101);
}
}
