#include "routes.hpp"

namespace steam_routes
{
extern "C" int routeGraveyardAndBanishedRow10799(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    scanGraveyard(player, row->cardID, row->variant,
                  row->predicate, &parameter, row->mask, 4);
    return scanBanished(player, row->cardID, row->variant,
                        row->predicate, &parameter, row->mask, 0x40);
}
}
