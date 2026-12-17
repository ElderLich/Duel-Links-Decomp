#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule13864(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant, filterGraveyardRow15312Mode0,
                         &parameter, row->mask, 0x42);
}
}
