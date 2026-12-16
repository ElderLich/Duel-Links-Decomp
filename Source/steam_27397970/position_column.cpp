// Position is signed. Out-of-range positions above eleven use the sentinel -1.
extern "C" __declspec(dllexport) int sameColumn(int player, int position, int column) noexcept
{
    int index = -1;
    if (position <= 4)
        index = position;
    else if (position <= 6)
        index = position == 6 ? 3 : 1;
    else if (position <= 11)
        index = position - 7;
    // Reflection wraps in 32 bits even at the signed lower bound.
    const unsigned int raw = static_cast<unsigned int>(index);
    const unsigned int reflected = player ? 4u - raw : raw;
    return reflected == static_cast<unsigned int>(column);
}
