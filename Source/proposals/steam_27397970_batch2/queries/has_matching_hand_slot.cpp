#include "queries.hpp"

namespace steam_queries
{
extern "C" int hasMatchingHandSlot(int cardID, unsigned player) noexcept
{
    return testHandSlots(nullptr, cardID, player);
}
}
