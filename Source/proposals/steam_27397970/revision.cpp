#include "duel_exports.h"

// Steam build 27397970, observed unsigned revision identifier.
extern "C" __declspec(dllexport) unsigned int DLL_GetRevision() noexcept
{
    return 0x147b3u;
}
