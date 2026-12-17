#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectGraveyardRow13988(const SelectionRow* row, int player, int choice) noexcept
{
    const auto predicate = choice ? filterGraveyardRow11203 : filterGraveyardRow13988;
    return scanGraveyard(player, row->cardID, choice,
                         predicate, nullptr, row->mask, 0x8000);
}
}
