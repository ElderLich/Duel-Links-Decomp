// These callbacks share the same side, position and index arguments.
// The position comparison is signed, including negative values.
extern "C" __declspec(dllexport) int atMostSixWithZero(int, int position, int index) noexcept
{
    return position <= 6 && index == 0;
}

extern "C" __declspec(dllexport) int secondNotThirteen(int, int position, int) noexcept
{
    return position != 13;
}
