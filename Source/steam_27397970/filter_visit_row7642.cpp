#include "duel_selection.h"

namespace steam_pairs
{
extern "C" __declspec(dllexport) int filterVisitRow7642(
    int, int, int, int, const SelectionCard* card, const int*) noexcept
{
    switch (card->cardID)
    {
    case 20743:
    case 20744:
    case 20771:
    case 23143:
    case 23431:
        return 0;
    default:
        return 1;
    }
}
}
