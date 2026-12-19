namespace steam_queries
{
extern "C" __declspec(dllexport) unsigned countSetBits(unsigned value) noexcept
{
    // Combine neighbouring bit counts in progressively wider groups.
    value = (value & 0x55555555u) + ((value >> 1) & 0x55555555u);
    value = (value & 0x33333333u) + ((value >> 2) & 0x33333333u);
    value = (value & 0x0f0f0f0fu) + ((value >> 4) & 0x0f0f0f0fu);
    value = (value & 0x00ff00ffu) + ((value >> 8) & 0x00ff00ffu);
    return static_cast<unsigned short>(value) + (value >> 16);
}

extern "C" __declspec(dllexport) unsigned countSetBits64(unsigned long long value) noexcept
{
    const unsigned low = countSetBits(static_cast<unsigned>(value));
    const unsigned high = countSetBits(static_cast<unsigned>(value >> 32));
    return low + high;
}

extern "C" __declspec(dllexport) int firstMarkedPosition(unsigned mask) noexcept
{
    // Each player has a 16-bit half. Only positions 0 through 12 are scanned.
    for (int player = 0; player < 2; ++player)
    {
        for (int position = 0; position <= 12; ++position)
        {
            const unsigned char bit = static_cast<unsigned char>(16 * player + position);
            if (mask & (1u << bit))
                return (static_cast<unsigned char>(position) << 8) | static_cast<unsigned char>(player);
        }
    }
    return -1;
}
}
