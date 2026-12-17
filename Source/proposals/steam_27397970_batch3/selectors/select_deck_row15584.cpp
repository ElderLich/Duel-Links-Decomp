#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectDeckRow15584(const SelectionRow* row, int player, int variant) noexcept
{
    return scanDeck(player, row->cardID, static_cast<int>(0u - static_cast<unsigned>(variant)),
                    nullptr, nullptr, row->mask, 0);
}
}
