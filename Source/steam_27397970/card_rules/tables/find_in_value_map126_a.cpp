#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap126A(int key) noexcept
{
    return readValue(valueMap126A, key);
}
}
