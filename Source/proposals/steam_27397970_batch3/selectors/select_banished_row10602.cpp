#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow10602(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow10602, nullptr, row->mask, 0x40);
}
}
