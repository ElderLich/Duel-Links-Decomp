#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule12412(const SelectionRow* row, int player, int limit) noexcept
{
    if (limit > 12)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(limit) << 17);
    scanGraveyard(player, row->cardID, row->variant, nullptr,
                  nullptr, mask, 8);
}
}
