#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow15243(const SelectionRow* row, int player, int) noexcept
{
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow15243, nullptr, row->mask, 0);
}
}
