#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int searchGraveyardByRule(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, graveyardCandidate,
                         &parameter, row->mask, 0x1000);
}
}
