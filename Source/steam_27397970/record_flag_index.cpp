#include "duel_property_record.h"
#include "duel_flag_index.h"

namespace
{
constexpr unsigned lowFlags = 0x1fu;
constexpr unsigned alternateGroups = 0xfe01798au;
}

extern "C" __declspec(dllexport) int classifyFlag(const PropertyRecord* row, FlagIndex bit) noexcept
{
    if (!row)
        return 0;
    const unsigned flags = row->flags;
    if (!((flags >> bit) & 1))
        return 0;

    const unsigned pairs = (flags & 0x55555555u) + ((flags >> 1) & 0x55555555u);
    const unsigned nibbles = (pairs & 0x33333333u) + ((pairs >> 2) & 0x33333333u);
    const unsigned bytes = (nibbles & 0x0f0f0f0fu) + ((nibbles >> 4) & 0x0f0f0f0fu);
    const unsigned halves = (bytes & 0x00ff00ffu) + ((bytes >> 8) & 0x00ff00ffu);
    const unsigned count = static_cast<unsigned short>(halves) + (halves >> 16);
    if (count <= 1)
    {
        if (!(flags & ~lowFlags))
            return 1 + ((static_cast<unsigned>(row->groups) & alternateGroups) != 0);
        return 1;
    }
    return 2;
}
