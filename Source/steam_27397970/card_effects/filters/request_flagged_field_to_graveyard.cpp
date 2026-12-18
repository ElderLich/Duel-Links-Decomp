#include "filters.hpp"

namespace steam_filters
{
extern "C" int requestFlaggedFieldToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 16, 2, 0, mode);
}
}
