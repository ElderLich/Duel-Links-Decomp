#include "duel_selection.h"

// The fifth argument points to a two-word record. The sixth points to a local 32-bit key.
extern "C" __declspec(dllexport) int matchingCard(int, int, int, int, const SelectionCard* card, const int* key) noexcept
{
    return card->cardID == *key;
}

extern "C" __declspec(dllexport) int packedSelectionKey(int, int, int, int, const SelectionCard* card, const int* key) noexcept
{
    const int flags = card->flags;
    return ((flags >> 8) * 2 + (flags & 1)) == *key;
}
