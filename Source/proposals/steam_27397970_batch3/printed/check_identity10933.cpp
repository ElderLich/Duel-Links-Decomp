#include "printed.hpp"

namespace steam_printed
{
extern "C" int checkIdentity10933(int cardID) noexcept
{
    return sameCard(cardID, 10933);
}
}
