#pragma once

namespace steam_names
{
// The directory uses signed counts and offsets in units of 16-bit words.
extern const unsigned short* nameDirectory;
extern "C" int hasKindFlag(int cardID) noexcept;
extern "C" int containsCardId(int cardID, const unsigned short* ids, int count) noexcept;

inline bool belongsTo(int cardID, int group) noexcept
{
    const int groups = static_cast<short>(nameDirectory[0]);
    if (group >= groups)
        return false;

    const int count = static_cast<short>(nameDirectory[2 * group + 3]);
    if (count == 0)
        return false;

    const int offset = static_cast<short>(nameDirectory[2 * group + 2]);
    return containsCardId(cardID, nameDirectory + (2 + 2 * groups + offset), count) != 0;
}

extern "C"
{
    int checkFlaggedGroup325(int cardID) noexcept;
    int checkFlaggedGroup37(int cardID) noexcept;
    int checkFlaggedGroup486(int cardID) noexcept;
    int checkFlaggedGroup478(int cardID) noexcept;
    int checkFlaggedGroup499(int cardID) noexcept;
    int checkFlaggedGroup500(int cardID) noexcept;
    int checkFlaggedGroup206(int cardID) noexcept;
    int checkFlaggedGroup489(int cardID) noexcept;
    int checkFlaggedGroup71(int cardID) noexcept;
    int checkFlaggedGroup520(int cardID) noexcept;
    int checkFlaggedGroup382(int cardID) noexcept;
    int checkFlaggedGroup144(int cardID) noexcept;
    int checkFlaggedGroup568(int cardID) noexcept;
    int checkUnflaggedGroup363(int cardID) noexcept;
    int checkUnflaggedGroup356(int cardID) noexcept;
    int checkUnflaggedGroup63(int cardID) noexcept;
    int checkUnflaggedGroup500(int cardID) noexcept;
    int checkUnflaggedGroup382(int cardID) noexcept;
    int checkUnflaggedGroup492(int cardID) noexcept;
    int checkUnflaggedGroup508(int cardID) noexcept;
    int checkGroup73Flagged(int cardID) noexcept;
    int checkGroup33Flagged(int cardID) noexcept;
    int checkGroup63Flagged(int cardID) noexcept;
    int checkGroup106Flagged(int cardID) noexcept;
    int checkGroup329Flagged(int cardID) noexcept;
    int checkGroup119Flagged(int cardID) noexcept;
    int checkGroup167Flagged(int cardID) noexcept;
    int checkGroup299Flagged(int cardID) noexcept;
    int checkGroup487Flagged(int cardID) noexcept;
    int checkGroup363Flagged(int cardID) noexcept;
    int checkGroup52Flagged(int cardID) noexcept;
    int checkGroup63Unflagged(int cardID) noexcept;
    int checkGroup111Unflagged(int cardID) noexcept;
    int checkGroup172Unflagged(int cardID) noexcept;
    int checkGroup129Unflagged(int cardID) noexcept;
    int checkGroup444Unflagged(int cardID) noexcept;
    int checkGroup136Unflagged(int cardID) noexcept;
    int checkGroup492Unflagged(int cardID) noexcept;
    int checkGroup636Unflagged(int cardID) noexcept;
}
}
