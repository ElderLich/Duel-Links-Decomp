// Steam 27397970 position table, zero-based slots 22, 23 and 25.
// Comparison exports for otherwise unnamed internal callbacks. The six
// observed call sites pass player, position and a filter argument. Only
// the second 32-bit argument participates in these predicates.
extern "C" __declspec(dllexport) int signedPositionAtMostFour(int, int position, int) noexcept
{
    return position <= 4;
}

extern "C" __declspec(dllexport) int positionFiveOrSix(int, int position, int) noexcept
{
    return position == 5 || position == 6;
}

extern "C" __declspec(dllexport) int positionTwelve(int, int position, int) noexcept
{
    return position == 12;
}
