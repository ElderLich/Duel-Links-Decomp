#include "filters.hpp"

namespace steam_filters
{
extern "C" int requestFieldToHand(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 13, 0, 0, mode);
}
}
