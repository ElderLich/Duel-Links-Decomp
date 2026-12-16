// On Steam x64 a signed consumer tests bit 31. Arithmetic is unsigned before conversion.
extern "C" __declspec(dllexport) int positionColumn(int player, int position) noexcept
{
    int index = -1;
    if (position <= 4)
        index = position;
    else if (position <= 6)
        index = position == 6 ? 3 : 1;
    else if (position <= 11)
        index = position - 7;
    const unsigned int raw = static_cast<unsigned int>(index);
    return !player ? index : static_cast<int>(4u - raw);
}
