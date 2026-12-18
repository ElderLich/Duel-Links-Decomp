#include "fields.hpp"

namespace steam_fields
{
extern "C" int fieldOnEitherSide(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x70, 0, 0);
}
}
