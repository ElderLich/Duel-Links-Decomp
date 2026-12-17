#include "filters.hpp"

namespace steam_filters
{
extern "C" int requestFieldBanish(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 17, 0, 0, mode);
}
}
