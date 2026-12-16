// Proposed internal activation callbacks for Steam 27397970.
// All function and field names are inferred. Two pointer arguments follow
// the observed x64 dispatcher. The original source types remain unknown.
// The exports make the compiled bodies individually addressable for comparison.
// Only the prefix through eventData has been modeled.
#include "duel_activation.h"

extern "C" __declspec(dllexport) int event8(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->event == 8;
}

extern "C" __declspec(dllexport) int event24(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->event == 24;
}

extern "C" __declspec(dllexport) int event26(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->event == 26;
}

extern "C" __declspec(dllexport) int event36Or38(const ActivationContext* context, const ActivationContext*) noexcept
{
    if (context->event != 36)
        return context->event == 38;
    return 1;
}

extern "C" __declspec(dllexport) int event18FlagClear(const ActivationContext* context, const ActivationContext*) noexcept
{
    if (context->event == 18)
        return ((context->eventData >> 13) & 1) == 0;
    return 0;
}

extern "C" __declspec(dllexport) int positionAboveFour(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->position > 4;
}

extern "C" __declspec(dllexport) int noOtherContext(const ActivationContext*, const ActivationContext* other) noexcept
{
    return other == nullptr;
}

extern "C" __declspec(dllexport) int opponentMonsterSlot(const ActivationContext* context, const ActivationContext* other) noexcept
{
    if (other && other->player == 1 - context->player)
        return other->position < 7;
    return 0;
}

extern "C" __declspec(dllexport) int clearEventData(ActivationContext* context, const ActivationContext*) noexcept
{
    context->eventData = 0;
    return 1;
}

// The activation table contains this predicate for CIDs 11481 and 11482.
// Their ordinary registration path has not been linked to that table.
extern "C" __declspec(dllexport) int eventDataBitOne(const ActivationContext* context, const ActivationContext*) noexcept
{
    return (context->eventData >> 1) & 1;
}

extern "C" __declspec(dllexport) int event28SamePlayer(const ActivationContext* context, const ActivationContext*) noexcept
{
    return context->event == 28 && ((context->eventData >> 9) & 1) == context->player;
}

extern "C" __declspec(dllexport) int differentPosition(const ActivationContext* context, const ActivationContext*) noexcept
{
    const unsigned int data = context->eventData;
    if (context->player == ((data >> 9) & 1))
        return context->position != ((data >> 10) & 31);
    return 1;
}

extern "C" __declspec(dllexport) int opposingEvent7To9(const ActivationContext* context, const ActivationContext*) noexcept
{
    switch (context->event)
    {
        case 7:
        case 8:
        case 9:
            break;
        default:
            return 0;
    }
    const unsigned int data = context->eventData;
    // The player comparison combines bits 9 and 17.
    const unsigned int playerBit = (((data >> 8) ^ data) >> 9) & 1;
    return playerBit != context->player;
}

extern "C" __declspec(dllexport) int choiceFlagSet(const ActivationContext* context, const ActivationContext*) noexcept
{
    const unsigned int data = context->eventData;
    if (context->choice == 1)
    {
        if (data & 1)
            return 1;
        return 0;
    }
    else if (context->choice == 2)
    {
        if (data & 2)
            return 1;
        return 0;
    }
    else if (context->choice == 3)
        return (data & 4) != 0;
    return 0;
}

extern "C" __declspec(dllexport) int event41Card8139(const ActivationContext* context, const ActivationContext*) noexcept
{
    if (context->event != 41)
        return 0;

    const unsigned int data = context->eventData;
    const unsigned int cardID = (data >> 9) & 65535;
    const unsigned int player = (data >> 25) & 1;
    if (cardID != 8139 || player != context->player)
        return 0;
    // CID 6410 also requires a nonzero low field.
    if (context->cardID == 6410)
        return (data & 511) != 0;
    return 1;
}
