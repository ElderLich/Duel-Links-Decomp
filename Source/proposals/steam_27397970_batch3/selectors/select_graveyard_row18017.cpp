#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow18017(const SelectionRow* row, int player, int) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow17825, nullptr, row->mask, 0x8000);
}
}
