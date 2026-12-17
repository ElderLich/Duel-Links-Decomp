#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule19627(const SelectionRow* row, int player, unsigned value) noexcept
{
    if (!value)
        return;
    const unsigned limit = value < 12 ? value : 12;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    scanGraveyard(player, row->cardID, row->variant, nullptr,
                  nullptr, mask, 0x1000);
}
}
