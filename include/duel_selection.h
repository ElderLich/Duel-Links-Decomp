#pragma once
// Steam 27397970. Inferred field names.
// Only the two leading words accessed by selection have been modeled.
struct SelectionCard
{
    unsigned short cardID;
    unsigned short flags;
};

static_assert(sizeof(SelectionCard) == 4, "Unexpected selection layout");
