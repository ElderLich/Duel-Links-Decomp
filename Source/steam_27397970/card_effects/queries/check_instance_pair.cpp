#include "queries.hpp"

namespace steam_queries
{
extern "C" int checkInstancePair(unsigned instance, unsigned option) noexcept
{
    return matchInstancePair(instance, option, 0);
}
}
