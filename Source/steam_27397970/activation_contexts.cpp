// Steam 27397970. Names and descriptor fields are inferred from the callers.
// A non-null second descriptor rules out the event 6 and event 2 checks.
#include "duel_activation.h"

extern "C" __declspec(dllexport) int event41SameCard(const ActivationContext* context, const ActivationContext*) noexcept
{
    if (context->event != 41)
        return 0;
    // The packed data is read only for event 41.
    const unsigned int data = context->eventData;
    if (((data >> 9) & 65535) == context->cardID &&
        ((data >> 25) & 1) == context->player)
        return (data & 511) == context->unknown[7];
    return 0;
}

// The caller receives a count of one or two.
extern "C" __declspec(dllexport) int word32Count(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->unknown[12] != 0 ? 2 : 1;
}

extern "C" __declspec(dllexport) int word40Present(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->extra[0] != 0;
}

extern "C" __declspec(dllexport) int eventSixWithoutOther(const ActivationContext* context, const ActivationContext* other) noexcept
{
    if (other)
        return 0;
    return context->event == 6;
}

extern "C" __declspec(dllexport) int eventTwoWithoutOther(const ActivationContext* context, const ActivationContext* other) noexcept
{
    if (other)
        return 0;
    return context->event == 2;
}

extern "C" __declspec(dllexport) int positionTwo(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->position == 2;
}
