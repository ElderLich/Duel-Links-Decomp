#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectBanishedRow18318(const SelectionRow* row, int player, int) noexcept
{
    return scanBanished(player, row->cardID, row->variant,
                        nullptr, nullptr, row->mask, 0x45);
}
}
