#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestBackRowToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 7, cardID, 16, 0, 0, mode);
}
}
