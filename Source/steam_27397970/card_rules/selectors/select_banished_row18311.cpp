#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow18311(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        filterHandRow18311, nullptr, row->mask, 0x40);
}
}
