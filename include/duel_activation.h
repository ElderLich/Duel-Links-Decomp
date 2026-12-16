#pragma once

// Inferred prefix of the Steam 27397970 activation descriptor.
// The pair dispatcher supplies two pointers. The second can be null.
// Field names describe the observed accesses. The complete object size,
// alignment beyond this prefix, and the original source types are unknown.
struct ActivationContext
{
    unsigned short cardID;
    unsigned short player;
    unsigned short position;
    unsigned short event;
    unsigned short unknown[15];  // Unmodeled words from +8 through +36.
    unsigned short choice;       // +38
    unsigned short extra[4];
    unsigned int eventData;      // +48, interpreted per event
};

static_assert(sizeof(ActivationContext) == 52, "Unexpected activation prefix layout");
