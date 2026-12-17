#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow14474(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow14474, nullptr, row->mask, 0x40);
}
}
