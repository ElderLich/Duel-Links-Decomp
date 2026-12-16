// The Steam export is a no-op. The callback type is inferred from the
// CN delegate declaration. This target never invokes or stores it.
using DebugPrintCallback = void (*)(void*);

extern "C" __declspec(dllexport) void DLL_SetDbgPrint(DebugPrintCallback) noexcept
{
}
