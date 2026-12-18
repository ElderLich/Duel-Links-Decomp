#include "queries.hpp"

namespace steam_queries
{
extern "C" int processFieldUpdates() noexcept
{
    return updateFieldEffects(0);
}
}
