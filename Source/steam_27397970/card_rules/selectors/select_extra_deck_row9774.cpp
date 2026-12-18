#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow9774(const SelectionRow* row, int player, unsigned value) noexcept
{
    const unsigned mask = row->mask | (static_cast<unsigned>(value) << 17);
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, mask, 0);
}
}
