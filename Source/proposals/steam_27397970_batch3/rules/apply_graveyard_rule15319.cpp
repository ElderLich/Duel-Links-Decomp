#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule15319(const SelectionRow* row, int player, unsigned char value) noexcept
{
    int parameter = value | 0x400;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow11287,
                         &parameter, row->mask, 0x8000);
}
}
