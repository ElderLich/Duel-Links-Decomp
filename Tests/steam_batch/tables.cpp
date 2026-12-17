#include "tables.hpp"

namespace steam_tables
{
static unsigned short testKey(int i) noexcept
{
    int key = 33001;
    for (int step = 0; step < i; ++step)
        key += (key & 1) ? 3 : 5;
    return static_cast<unsigned short>(key);
}

template<int Count>
static bool check(int (*fn)(int) noexcept, unsigned short (&rows)[Count])
{
    for (int i = 0; i < Count; ++i)
        rows[i] = testKey(i);
    for (int i = 0; i < Count; ++i)
        if (fn(testKey(i)) != 1 || fn(testKey(i) - 1) != 0)
            return false;
    return !fn(65536) && !fn(-1) && !fn(testKey(Count));
}

template<int Count>
static bool check(int (*fn)(int) noexcept, ValueRow (&rows)[Count])
{
    for (int i = 0; i < Count; ++i)
        rows[i] = {testKey(i), static_cast<short>((i & 1) ? i + 1 : -i - 1)};
    for (int i = 0; i < Count; ++i)
        if (fn(testKey(i)) != rows[i].value || fn(testKey(i) - 1) != 0)
            return false;
    rows[1].key = rows[0].key;
    return fn(testKey(0)) == -1 && !fn(testKey(1)) && !fn(-1) && !fn(testKey(Count));
}

template<int Count>
static bool checkColumn(int (*fn)(int) noexcept, ExtendedRow (&rows)[Count], bool primary)
{
    for (int i = 0; i < Count; ++i)
        rows[i] = {testKey(i), static_cast<short>(i + 1), static_cast<short>(-i - 1)};
    for (int i = 0; i < Count; ++i)
        if (fn(testKey(i)) != (primary ? i + 1 : -i - 1) || fn(testKey(i) - 1) != (primary ? 0 : 2))
            return false;
    rows[1].key = rows[0].key;
    const int missing = primary ? 0 : 2;
    return fn(testKey(0)) == (primary ? 1 : -1) && fn(testKey(1)) == missing
        && fn(-1) == missing && fn(testKey(Count)) == missing;
}

unsigned short keySet50A[50];
unsigned short keySet12A[12];
unsigned short keySet12B[12];
unsigned short keySet12C[12];
unsigned short keySet10A[10];
unsigned short keySet5A[5];
unsigned short keySet27A[27];
unsigned short keySet6A[6];
unsigned short keySet30A[30];
unsigned short keySet4A[4];
unsigned short keySet2A[2];
unsigned short keySet10B[10];
unsigned short keySet261A[261];
unsigned short keySet486A[486];
unsigned short keySet44A[44];
unsigned short keySet28A[28];
unsigned short keySet43A[43];
unsigned short keySet200A[200];
unsigned short keySet1203A[1203];
unsigned short keySet335A[335];
unsigned short keySet6B[6];
unsigned short keySet62A[62];
unsigned short keySet60A[60];
unsigned short keySet3A[3];
unsigned short keySet38A[38];
ValueRow valueMap80A[80];
ValueRow valueMap53A[53];
ValueRow valueMap6A[6];
ValueRow valueMap23A[23];
ValueRow valueMap4A[4];
ValueRow valueMap4B[4];
ValueRow valueMap4C[4];
ValueRow valueMap126A[126];
ValueRow valueMap41A[41];
ExtendedRow valueMap311A[311];
ExtendedRow valueMap178A[178];

extern "C" __declspec(dllexport) int runTablesTests()
{
    if (!check(containsInKeySet50A, keySet50A)) return 1;
    if (!check(containsInKeySet12A, keySet12A)) return 2;
    if (!check(containsInKeySet12B, keySet12B)) return 3;
    if (!check(containsInKeySet12C, keySet12C)) return 4;
    if (!check(containsInKeySet10A, keySet10A)) return 5;
    if (!check(containsInKeySet5A, keySet5A)) return 6;
    if (!check(containsInKeySet27A, keySet27A)) return 7;
    if (!check(containsInKeySet6A, keySet6A)) return 8;
    if (!check(containsInKeySet30A, keySet30A)) return 9;
    if (!check(containsInKeySet4A, keySet4A)) return 10;
    if (!check(containsInKeySet2A, keySet2A)) return 11;
    if (!check(containsInKeySet10B, keySet10B)) return 12;
    if (!check(containsInKeySet261A, keySet261A)) return 13;
    if (!check(containsInKeySet486A, keySet486A)) return 14;
    if (!check(containsInKeySet44A, keySet44A)) return 15;
    if (!check(containsInKeySet28A, keySet28A)) return 16;
    if (!check(containsInKeySet43A, keySet43A)) return 17;
    if (!check(containsInKeySet200A, keySet200A)) return 18;
    if (!check(containsInKeySet1203A, keySet1203A)) return 19;
    if (!check(containsInKeySet335A, keySet335A)) return 20;
    if (!check(containsInKeySet6B, keySet6B)) return 21;
    if (!check(containsInKeySet62A, keySet62A)) return 22;
    if (!check(containsInKeySet60A, keySet60A)) return 23;
    if (!check(containsInKeySet3A, keySet3A)) return 24;
    if (!check(containsInKeySet38A, keySet38A)) return 25;
    if (!check(findInValueMap80A, valueMap80A)) return 26;
    if (!check(findInValueMap53A, valueMap53A)) return 27;
    if (!check(findInValueMap6A, valueMap6A)) return 28;
    if (!check(findInValueMap23A, valueMap23A)) return 29;
    if (!check(findInValueMap4A, valueMap4A)) return 30;
    if (!check(findInValueMap4B, valueMap4B)) return 31;
    if (!check(findInValueMap4C, valueMap4C)) return 32;
    if (!check(findInValueMap126A, valueMap126A)) return 33;
    if (!check(findInValueMap41A, valueMap41A)) return 34;
    if (!checkColumn(findSecondaryInValueMap311A, valueMap311A, false)) return 35;
    if (!checkColumn(findSecondaryInValueMap178A, valueMap178A, false)) return 36;
    if (!checkColumn(findPrimaryInValueMap311A, valueMap311A, true)) return 37;
    return 0;
}
}
