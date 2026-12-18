#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow21037(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow21037,
                         &parameter, row->mask, 0x2000);
}
}
