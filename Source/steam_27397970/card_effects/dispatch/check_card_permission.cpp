#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int checkCardPermission(unsigned player, int action, int cardID) noexcept
{
    return checkActionPermission(player, action, cardID, -1, cardID);
}
}
