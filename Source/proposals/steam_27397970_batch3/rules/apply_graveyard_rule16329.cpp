#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule16329(const SelectionRow* row, int player, int parameter) noexcept
{
    const auto predicate = parameter ? filterGraveyardRule16329Alternate : filterGraveyardRule16329;
    return scanGraveyard(player, row->cardID, row->variant, predicate,
                         parameter ? &parameter : nullptr, row->mask, 0x2000);
}
}
