#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitHandRow8594(const SelectionRow* row, unsigned player, int slot) noexcept
{
    checkHandSlot(player, row->cardID, slot, 0x200f, nullptr, nullptr, 14, 1);
    return checkHandSlot(player, row->cardID, slot, 70, nullptr, nullptr, 2, 1);
}
}
