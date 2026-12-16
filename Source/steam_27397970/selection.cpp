// Inferred Steam selection callbacks. The fifth argument points to one four-byte record.
// Bit 5 blocks the three guarded checks. The final callback reads bit 2 directly.
#include "duel_selection.h"

extern "C" __declspec(dllexport) int sameSelectionPlayer(int player, int, int, int, const SelectionCard* card, const int*) noexcept
{
    return (card->flags & 1) == player;
}

extern "C" __declspec(dllexport) int selectionBitTwo(int, int, int, int, const SelectionCard* card, const int*) noexcept
{
    if ((card->flags & 32) == 0)
        return (card->flags >> 2) & 1;
    return 0;
}

extern "C" __declspec(dllexport) int selectionBitThree(int, int, int, int, const SelectionCard* card, const int*) noexcept
{
    if ((card->flags & 32) == 0)
        return (card->flags >> 3) & 1;
    return 0;
}

extern "C" __declspec(dllexport) int selectionBitFour(int, int, int, int, const SelectionCard* card, const int*) noexcept
{
    if (card->flags & 32)
        return 0;
    if ((card->flags & 16) == 0)
        return 0;
    return (card->flags & 12) != 0;
}

extern "C" __declspec(dllexport) int rawSelectionBitTwo(int, int, int, int, const SelectionCard* card, const int*) noexcept
{
    return (card->flags >> 2) & 1;
}
