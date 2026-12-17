#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow12168(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned mask = row->mask | (static_cast<unsigned>(value) << 26);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterGraveyardRow11203, nullptr, mask, 0x1001);
}
}
