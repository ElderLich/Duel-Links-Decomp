#include "filters.hpp"

namespace steam_filters
{
extern "C" int requestFieldToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 16, 0, 0, mode);
}
}
