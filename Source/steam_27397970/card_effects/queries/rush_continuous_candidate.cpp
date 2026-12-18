#include "queries.hpp"

namespace steam_queries
{
extern "C" int rushContinuousCandidate(int, int, int, int, const SelectionCard* card, const int*) noexcept
{
    return isRushContinuous(card->cardID);
}
}
