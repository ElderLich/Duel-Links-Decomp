#include "duel_property_record.h"

extern "C" __declspec(dllexport) int hasProperty29(const PropertyRecord* row) noexcept
{
    return row && (row->properties & (1ull << 29));
}

extern "C" __declspec(dllexport) int hasProperty30(const PropertyRecord* row) noexcept
{
    return row && (row->properties & (1ull << 30));
}

extern "C" __declspec(dllexport) int hasProperty31(const PropertyRecord* row) noexcept
{
    return row && (row->properties & (1ull << 31));
}
