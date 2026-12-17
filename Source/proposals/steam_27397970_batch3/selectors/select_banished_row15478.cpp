#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow15478(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterBanishedRow15478, nullptr, row->mask, 0x40);
}
}
