#include "queries.hpp"

namespace steam_queries
{
extern "C" int defaultCardClass(int cardID) noexcept
{
    return classifyCard(cardID, 0);
}
}
