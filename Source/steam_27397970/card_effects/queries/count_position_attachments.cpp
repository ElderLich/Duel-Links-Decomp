#include "queries.hpp"

namespace steam_queries
{
extern "C" int countPositionAttachments(unsigned player, unsigned position) noexcept
{
    return countAttachments(player, position, -1);
}
}
