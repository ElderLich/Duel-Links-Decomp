#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule8198(const SelectionRow* row, int player, unsigned char value) noexcept
{
    const unsigned limit = value > 12 ? 12 : value;
    if (!limit)
        return;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    scanGraveyard(player, row->cardID, row->variant, nullptr,
                  nullptr, mask, 0);
}
}
