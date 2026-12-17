#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule12657(const SelectionRow* row, int player, unsigned char limit) noexcept
{
    if (!limit || limit > 12)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(limit) << 17);
    scanGraveyard(player, row->cardID, row->variant, nullptr,
                  nullptr, mask, 0x1000);
}
}
