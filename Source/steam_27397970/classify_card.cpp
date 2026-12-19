#include "duel_card_class.h"

namespace steam_queries
{
int classifyCard(int cardID, int mode) noexcept
{
    switch (cardID)
    {
    case 6453: case 8222: case 10421:
    case 12724: case 12725: case 12726: case 12727:
    case 14195: case 15259: case 18540: case 19049:
    case 19384: case 21963: case 22139: case 22206:
        return 1;
    case 17044:
    case 17834:
        if (mode != 0)
            break;
        // Fall through for these two IDs only in mode zero.
    case 6206: case 8528: case 8606: case 12021: case 12026:
    case 14830: case 14944: case 15384: case 15553:
    case 16483: case 16523: case 16843: case 16878: case 17043:
    case 17371: case 18508: case 19381: case 19382:
    case 21184: case 21434: case 21960: case 22211: case 23166:
        return 2;
    }
    return 0;
}
}
