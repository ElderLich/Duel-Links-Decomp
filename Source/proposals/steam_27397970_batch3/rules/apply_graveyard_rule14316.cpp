#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule14316(const SelectionRow* row, int player, int parameter) noexcept
{
    const int mode = row->cardID == 14316 ? 9 : 8;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule14316,
                         &parameter, row->mask, mode);
}
}
