#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int hasMatchingAttachment(unsigned player, unsigned position, int key) noexcept
{
    return countMatchingAttachments(player, position, key) > 0;
}
}
