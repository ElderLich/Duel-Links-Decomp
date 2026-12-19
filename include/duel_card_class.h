#pragma once

// Inferred Steam interface. Mode is tested across the entire dword.
namespace steam_queries
{
extern "C" __declspec(dllexport) int classifyCard(int cardID, int mode) noexcept;
}
