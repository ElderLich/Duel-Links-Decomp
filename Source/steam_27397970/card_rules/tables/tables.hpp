#pragma once

namespace steam_tables
{
struct ValueRow
{
    unsigned short key;
    short value;
};
static_assert(sizeof(ValueRow) == 4, "Expected two words per row");

struct ExtendedRow
{
    unsigned short key;
    short primary;
    short secondary;
};
static_assert(sizeof(ExtendedRow) == 6, "Expected three words per row");
inline int rowKey(const ExtendedRow& row) noexcept { return row.key; }
inline int rowKey(unsigned short key) noexcept { return key; }
inline int rowKey(ValueRow row) noexcept { return row.key; }

// Composite rows use a signed byte stride. The search stays within the
// array, and the original row type and its alignment are preserved.
template<class T, int Count>
inline const T& tableRow(const T (&rows)[Count], int index) noexcept
{
    constexpr int stride = sizeof(T);
    const auto* start = reinterpret_cast<const unsigned char*>(&rows);
    return *reinterpret_cast<const T*>(start + index * stride);
}

inline const unsigned short& tableRow(const unsigned short* rows, int index) noexcept
{
    return rows[index];
}

// Keep both endpoints inclusive. A duplicate key selects its first row.
template<class T, int Count>
inline int lowerBound(const T (&rows)[Count], int key) noexcept
{
    int high = Count - 1;
    int low = 0;
    while (low < high)
    {
        const int middle = (low + high) >> 1;
        if (rowKey(tableRow(rows, middle)) < key)
            low = middle + 1;
        else
            high = middle;
    }
    return low;
}

template<class T, int Count>
inline const T* lookup(const T (&rows)[Count], int key) noexcept
{
    const int low = lowerBound(rows, key);
    return rowKey(tableRow(rows, low)) == key ? &tableRow(rows, low) : nullptr;
}

template<int Count>
inline int readValue(const ValueRow (&rows)[Count], int key) noexcept
{
    const ValueRow* row = lookup(rows, key);
    return row ? row->value : 0;
}

template<int Count>
inline int readExtended(const ExtendedRow (&rows)[Count], int key, short ExtendedRow::*field, int missing) noexcept
{
    const ExtendedRow* row = lookup(rows, key);
    return row ? row->*field : missing;
}

extern unsigned short keySet50A[50];
extern unsigned short keySet12A[12];
extern unsigned short keySet12B[12];
extern unsigned short keySet12C[12];
extern unsigned short keySet10A[10];
extern unsigned short keySet5A[5];
extern unsigned short keySet27A[27];
extern unsigned short keySet6A[6];
extern unsigned short keySet30A[30];
extern unsigned short keySet4A[4];
extern unsigned short keySet2A[2];
extern unsigned short keySet10B[10];
extern unsigned short keySet261A[261];
extern unsigned short keySet486A[486];
extern unsigned short keySet44A[44];
extern unsigned short keySet28A[28];
extern unsigned short keySet43A[43];
extern unsigned short keySet200A[200];
extern unsigned short keySet1203A[1203];
extern unsigned short keySet335A[335];
extern unsigned short keySet6B[6];
extern unsigned short keySet62A[62];
extern unsigned short keySet60A[60];
extern unsigned short keySet3A[3];
extern unsigned short keySet38A[38];
extern ValueRow valueMap80A[80];
extern ValueRow valueMap53A[53];
extern ValueRow valueMap6A[6];
extern ValueRow valueMap23A[23];
extern ValueRow valueMap4A[4];
extern ValueRow valueMap4B[4];
extern ValueRow valueMap4C[4];
extern ValueRow valueMap126A[126];
extern ValueRow valueMap41A[41];
extern ExtendedRow valueMap311A[311];
extern ExtendedRow valueMap178A[178];

extern "C"
{
    int containsInKeySet50A(int key) noexcept;
    int containsInKeySet12A(int key) noexcept;
    int containsInKeySet12B(int key) noexcept;
    int containsInKeySet12C(int key) noexcept;
    int containsInKeySet10A(int key) noexcept;
    int containsInKeySet5A(int key) noexcept;
    int containsInKeySet27A(int key) noexcept;
    int containsInKeySet6A(int key) noexcept;
    int containsInKeySet30A(int key) noexcept;
    int containsInKeySet4A(int key) noexcept;
    int containsInKeySet2A(int key) noexcept;
    int containsInKeySet10B(int key) noexcept;
    int containsInKeySet261A(int key) noexcept;
    int containsInKeySet486A(int key) noexcept;
    int containsInKeySet44A(int key) noexcept;
    int containsInKeySet28A(int key) noexcept;
    int containsInKeySet43A(int key) noexcept;
    int containsInKeySet200A(int key) noexcept;
    int containsInKeySet1203A(int key) noexcept;
    int containsInKeySet335A(int key) noexcept;
    int containsInKeySet6B(int key) noexcept;
    int containsInKeySet62A(int key) noexcept;
    int containsInKeySet60A(int key) noexcept;
    int containsInKeySet3A(int key) noexcept;
    int containsInKeySet38A(int key) noexcept;
    int findInValueMap80A(int key) noexcept;
    int findInValueMap53A(int key) noexcept;
    int findInValueMap6A(int key) noexcept;
    int findInValueMap23A(int key) noexcept;
    int findInValueMap4A(int key) noexcept;
    int findInValueMap4B(int key) noexcept;
    int findInValueMap4C(int key) noexcept;
    int findInValueMap126A(int key) noexcept;
    int findInValueMap41A(int key) noexcept;
    int findSecondaryInValueMap311A(int key) noexcept;
    int findSecondaryInValueMap178A(int key) noexcept;
    int findPrimaryInValueMap311A(int key) noexcept;
}
}
