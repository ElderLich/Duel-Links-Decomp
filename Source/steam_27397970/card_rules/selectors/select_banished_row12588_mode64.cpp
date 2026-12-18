#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow12588Mode64(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow12588Mode68, nullptr, row->mask, 0x40);
}
}
