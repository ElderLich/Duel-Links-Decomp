#include "duel_choice_output.h"

extern "C" __declspec(dllexport) int initializeChoiceOutput(
    const ActivationContext* effect, ChoiceOutput* output) noexcept
{
    output->active = 1;
    switch (effect->cardID)
    {
    case 6517: case 11078: case 12625: case 13113:
    case 13791: case 13825: case 14781: case 17988:
    case 19458: case 20037: case 20492: case 21444:
    case 21490: case 21600: case 22147: case 22995:
    case 24365: case 25646:
        output->state = 0;
        break;
    case 22352:
        output->state = 0;
        output->choice = effect->choice;
        break;
    }
    return 0;
}
