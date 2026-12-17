#include "search.hpp"

namespace steam_search
{
extern "C" int searchOtherBanishedMode64(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanBanished(player, row->cardID, row->variant, differentSelectionKey,
                        &parameter, row->mask, 64);
}
}
