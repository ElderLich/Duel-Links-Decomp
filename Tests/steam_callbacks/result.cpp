#include "steam_callbacks.hpp"

extern "C" __declspec(dllexport) int runResultTests() noexcept
{
    const steam_callbacks::Effect effect{};
    if (steam_callbacks::admissionCode(nullptr, nullptr) != 2u)
        return 1;
    return steam_callbacks::admissionCode(&effect, nullptr) == 2u ? 0 : 2;
}
