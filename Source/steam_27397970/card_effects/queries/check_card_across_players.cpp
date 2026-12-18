#include "queries.hpp"

namespace steam_queries
{
extern "C" int checkCardAcrossPlayers(unsigned cardID) noexcept
{
    return testCardRestriction(-1, cardID);
}
}
