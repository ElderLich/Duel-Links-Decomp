// Steam card tables are sorted by a leading unsigned 16-bit identifier.
// Every probed entry must be readable, including entry zero for count <= 1.
extern "C" void *memcpy(void *, const void *, unsigned __int64);

// Both searches reuse count as an inclusive high index. Unsigned arithmetic
// preserves the 32-bit intermediate sums before the signed midpoint shift.
extern "C" __declspec(dllexport) int containsCardId(int id, const unsigned short *ids, int count) noexcept
{
    int low = 0;
    count = static_cast<int>(static_cast<unsigned>(count) - 1);
    while (low < count) {
        const int middle = static_cast<int>(static_cast<unsigned>(low) + count) >> 1;
        if (ids[middle] < id)
            low = middle + 1;
        else
            count = middle;
    }
    return ids[low] == id;
}

extern "C" __declspec(dllexport) const unsigned char *findCardRecord(
    int id, const unsigned char *records, int count, int stride) noexcept
{
    int low = 0;
    count = static_cast<int>(static_cast<unsigned>(count) - 1);
    while (low < count) {
        const int middle = static_cast<int>(static_cast<unsigned>(low) + count) >> 1;
        const unsigned char *row = records + static_cast<int>(static_cast<unsigned>(middle) * stride);
        unsigned short key;
        memcpy(&key, row, sizeof(key));
        if (key < id)
            low = middle + 1;
        else
            count = middle;
    }
    const unsigned char *entry = records + static_cast<int>(static_cast<unsigned>(low) * stride);
    unsigned short key;
    memcpy(&key, entry, sizeof(key));
    return key == id ? entry : nullptr;
}
