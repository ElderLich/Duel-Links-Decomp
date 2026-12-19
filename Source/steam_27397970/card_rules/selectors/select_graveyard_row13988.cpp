#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13988(const SelectionRow* row, int player, int choice) noexcept
{
    const auto predicate = !choice ? filterGraveyardRow13988 : filterGraveyardRow11203;
    return scanGraveyard(player, row->cardID, choice,
                         predicate, nullptr, row->mask, 0x8000);
}
}
