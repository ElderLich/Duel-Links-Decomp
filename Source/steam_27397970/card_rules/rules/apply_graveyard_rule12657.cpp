#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule12657(const SelectionRow* row, int player, unsigned char limit) noexcept
{
    const int count = limit;
    if (!limit)
        return;
    if (count > 12)
        return;
    const unsigned mask = row->mask | (count << 17);
    scanGraveyard(player, row->cardID, row->variant, nullptr,
                  nullptr, mask, 0x1000);
}
}
