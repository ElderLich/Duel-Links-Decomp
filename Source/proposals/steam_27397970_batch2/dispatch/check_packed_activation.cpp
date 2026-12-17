#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int checkPackedActivation(unsigned descriptor, unsigned short cardID, unsigned data) noexcept
{
    return evaluatePackedActivation(descriptor, cardID, data, 0);
}
}
