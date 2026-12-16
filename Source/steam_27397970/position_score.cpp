// The visitor supplies the side first and the position second.
extern "C" __declspec(dllexport) int signedThresholdSix(int, int position) noexcept
{
    return 1 + (position <= 6);
}
