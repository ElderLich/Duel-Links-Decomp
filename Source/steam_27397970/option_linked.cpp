#include "duel_option.h"

extern "C" __declspec(dllexport) int optionLinked(
    const ActivationContext*, const ActivationContext*, int, unsigned int, unsigned int,
    unsigned short, unsigned int, int, unsigned short, int, int, int, const void*, const OptionRow* option,
    unsigned int) noexcept
{
    return option && option->value;
}
