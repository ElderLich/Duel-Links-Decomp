#include "queries.hpp"

namespace steam_queries
{
extern "C" int instanceCardProperty(int instance, int cardID) noexcept
{
    return readCardProperty(cardID, instance);
}
}
