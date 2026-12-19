#include "duel_property_record.h"

namespace
{
// The alternate group test applies only when all flags fit the low five bits.
constexpr unsigned lowFlags = 0x1fu;
constexpr unsigned alternateGroups = 0xfe01798au;
}

extern "C" __declspec(dllexport) int classifySpecialFlag(const PropertyRecord* row) noexcept
{
    if (!row)
        return 0;
    const unsigned flags = row->flags;
    const unsigned selected = (flags >> 12) & 1;
    if (!selected && ((flags & ~lowFlags) || !(static_cast<unsigned>(row->groups) & alternateGroups)))
        return 0;

    // Each reduction doubles the width of the partial counts.
    const unsigned pairs = (flags & 0x55555555u) + ((flags >> 1) & 0x55555555u);
    const unsigned nibbles = (pairs & 0x33333333u) + ((pairs >> 2) & 0x33333333u);
    const unsigned bytes = (nibbles & 0x0f0f0f0fu) + ((nibbles >> 4) & 0x0f0f0f0fu);
    const unsigned halves = (bytes & 0x00ff00ffu) + ((bytes >> 8) & 0x00ff00ffu);
    const unsigned count = static_cast<unsigned short>(halves) + (halves >> 16);
    return count > selected ? 2 : 1;
}

extern "C" __declspec(dllexport) int classifyFlag16(const PropertyRecord* row) noexcept
{
    if (!row)
        return 0;
    const unsigned flags = row->flags;
    if (!(flags & (1u << 16)))
        return 0;

    const unsigned pairs = (flags & 0x55555555u) + ((flags >> 1) & 0x55555555u);
    const unsigned nibbles = (pairs & 0x33333333u) + ((pairs >> 2) & 0x33333333u);
    const unsigned bytes = (nibbles & 0x0f0f0f0fu) + ((nibbles >> 4) & 0x0f0f0f0fu);
    const unsigned halves = (bytes & 0x00ff00ffu) + ((bytes >> 8) & 0x00ff00ffu);
    const unsigned count = static_cast<unsigned short>(halves) + (halves >> 16);
    if (count > 1)
        return 2;
    const bool special = !(flags & ~lowFlags) && (static_cast<unsigned>(row->groups) & alternateGroups);
    if (special)
        return 2;
    return 1;
}

extern "C" __declspec(dllexport) int classifyFlag13(const PropertyRecord* row) noexcept
{
    if (!row)
        return 0;
    const unsigned flags = row->flags;
    if (!(flags & (1u << 13)))
        return 0;

    const unsigned pairs = (flags & 0x55555555u) + ((flags >> 1) & 0x55555555u);
    const unsigned nibbles = (pairs & 0x33333333u) + ((pairs >> 2) & 0x33333333u);
    const unsigned bytes = (nibbles & 0x0f0f0f0fu) + ((nibbles >> 4) & 0x0f0f0f0fu);
    const unsigned halves = (bytes & 0x00ff00ffu) + ((bytes >> 8) & 0x00ff00ffu);
    const unsigned count = static_cast<unsigned short>(halves) + (halves >> 16);
    if (count > 1)
        return 2;
    const bool special = !(flags & ~lowFlags) && (static_cast<unsigned>(row->groups) & alternateGroups);
    if (special)
        return 2;
    return 1;
}

extern "C" __declspec(dllexport) int classifyFlag15(const PropertyRecord* row) noexcept
{
    if (!row)
        return 0;
    const unsigned flags = row->flags;
    if (!(flags & (1u << 15)))
        return 0;

    const unsigned pairs = (flags & 0x55555555u) + ((flags >> 1) & 0x55555555u);
    const unsigned nibbles = (pairs & 0x33333333u) + ((pairs >> 2) & 0x33333333u);
    const unsigned bytes = (nibbles & 0x0f0f0f0fu) + ((nibbles >> 4) & 0x0f0f0f0fu);
    const unsigned halves = (bytes & 0x00ff00ffu) + ((bytes >> 8) & 0x00ff00ffu);
    const unsigned count = static_cast<unsigned short>(halves) + (halves >> 16);
    if (count > 1)
        return 2;
    const bool special = !(flags & ~lowFlags) && (static_cast<unsigned>(row->groups) & alternateGroups);
    if (special)
        return 2;
    return 1;
}
