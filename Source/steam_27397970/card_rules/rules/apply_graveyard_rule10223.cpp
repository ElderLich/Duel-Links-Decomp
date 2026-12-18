#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule10223(const SelectionRow* row, int player, int index) noexcept
{
    if (index < 0)
        return;
    int parameter = static_cast<int>(~(1u << (index & 31)));
    scanGraveyard(player, row->cardID, row->variant, matchesLevelMask,
                  &parameter, row->mask, 0x1000);
}
}
