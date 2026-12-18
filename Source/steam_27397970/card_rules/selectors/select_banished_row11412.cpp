#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow11412(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        nullptr, nullptr, row->mask, 0x48);
}
}
