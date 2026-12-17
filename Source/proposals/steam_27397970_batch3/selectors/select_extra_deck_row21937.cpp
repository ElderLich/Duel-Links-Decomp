#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow21937(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow21937, nullptr, row->mask, 0x1103);
}
}
