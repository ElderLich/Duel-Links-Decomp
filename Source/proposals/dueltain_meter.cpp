// Candidate only. Steam uses the same signed 32-bit storage for both
// exports. Its position and other users still require verification.
namespace
{
    int dueltainMeter;
}

static_assert(sizeof(int) == 4, "Expected a 32-bit meter.");

extern "C" __declspec(dllexport) void DLL_DuelSkillSetDueltainMeter(int meter) noexcept
{
    dueltainMeter = meter > 0 ? meter : 0;
}

extern "C" __declspec(dllexport) int DLL_DuelSkillGetDueltainMeter() noexcept
{
    return dueltainMeter;
}
