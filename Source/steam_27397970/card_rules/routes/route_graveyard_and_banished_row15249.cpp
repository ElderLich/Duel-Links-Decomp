#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow15249(const SelectionRow* row, int player, int value) noexcept
{
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant,
                  filterDeckRow15247, &parameter, row->mask, 0x2000);
    return scanBanished(player, row->cardID, row->variant,
                        filterDeckRow15247, &parameter, row->mask, 0x440);
}
}
