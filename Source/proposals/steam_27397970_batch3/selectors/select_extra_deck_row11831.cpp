#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow11831(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow11831, nullptr, row->mask, 0x800);
}
}
