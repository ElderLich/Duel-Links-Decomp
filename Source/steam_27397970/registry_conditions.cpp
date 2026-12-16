// Steam 27397970 registry checks at offset 24. The dispatcher supplies two
// context pointers and consumes a 32-bit result. Names are inferred.
#include "duel_activation.h"

extern "C" __declspec(dllexport) int event32SamePlayer(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->event == 32 && ((context->eventData >> 9) & 1) == context->player;
}

extern "C" __declspec(dllexport) int positionAtMostFour(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->position <= 4;
}

extern "C" __declspec(dllexport) int event22MainPosition(const ActivationContext* context, const ActivationContext*) noexcept
{
    if (context->event == 22)
        return ((context->eventData >> 10) & 31) <= 4;
    return 0;
}

extern "C" __declspec(dllexport) int event12OpponentFlags(const ActivationContext* context, const ActivationContext*) noexcept
{
    const unsigned int data = context->eventData;
    if (context->event != 12 || ((data >> 9) & 1) != 1u - context->player)
        return 0;
    if ((data & (1u << 16)) == 0)
        return 0;
    if ((data & (1u << 15)) == 0)
        return 0;
    return 1;
}

extern "C" __declspec(dllexport) int event27OpposingPlayers(const ActivationContext* context, const ActivationContext*) noexcept
{
    if (context->event != 27)
        return 0;
    const unsigned int data = context->eventData;
    if (((data >> 20) & 1) == 1u - context->player && !(data & (1u << 26)))
        return context->player == ((data >> 9) & 1);
    return 0;
}
