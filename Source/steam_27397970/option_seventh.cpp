struct ActivationContext;
struct OptionRow;

// The dispatcher passes fifteen arguments, with the full comparison value in slot seven.
extern "C" __declspec(dllexport) int equals3715(
    const ActivationContext*, const ActivationContext*, int, unsigned int, unsigned int,
    unsigned short, unsigned int value, int, unsigned short, int, int, int,
    const void*, const OptionRow*, unsigned int) noexcept
{
    return value == 3715;
}

extern "C" __declspec(dllexport) int nonzeroSeventhArgument(
    const ActivationContext*, const ActivationContext*, int, unsigned int, unsigned int,
    unsigned short, unsigned int value, int, unsigned short, int, int, int,
    const void*, const OptionRow*, unsigned int) noexcept
{
    return value != 0;
}
