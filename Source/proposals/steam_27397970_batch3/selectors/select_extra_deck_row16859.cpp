#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow16859(const SelectionRow* row, int player, unsigned short selectedPlayer) noexcept
{
    const int mode = player == selectedPlayer ? 0 : 1;
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, mode);
}
}
