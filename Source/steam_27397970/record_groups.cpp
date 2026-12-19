#include "duel_property_record.h"

extern "C" __declspec(dllexport) int classifyGroup20Or21(const PropertyRecord* row) noexcept
{
    if (row)
    {
        if (row->groups & (1ull << 21))
            return 2;
        if (!(row->groups & (1ull << 20)))
            return 0;
        return 1;
    }
    return 0;
}

extern "C" __declspec(dllexport) int hasCombinedGroups(const PropertyRecord* row) noexcept
{
    return row && (row->groups & 0x1c)
        && (row->groups & (1ull << 22))
        && (row->groups & (1ull << 9));
}
