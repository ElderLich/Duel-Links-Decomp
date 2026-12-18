#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow14056(const SelectionRow* row, int player, int selectedPlayer) noexcept
{
    const int mode = player == selectedPlayer ? 0x1004 : 0x1005;
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, mode);
}
}
