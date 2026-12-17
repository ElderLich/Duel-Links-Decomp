#include "names.hpp"

namespace steam_names
{
static unsigned short storage[1600];
const unsigned short* nameDirectory = storage;
static int flagReply, memberReply, trace, expectedCount;
static const unsigned short* expectedIDs;

extern "C" int hasKindFlag(int cardID) noexcept
{
    trace = 10 * trace + (cardID == 5987 ? 1 : 9);
    return flagReply;
}

extern "C" int containsCardId(int id, const unsigned short* ids, int count) noexcept
{
    const bool valid = id == 5987 && ids == expectedIDs && count == expectedCount;
    trace = 10 * trace + (valid ? 2 : 9);
    return memberReply;
}

static bool check(int (*fn)(int) noexcept, int group, bool flagFirst, bool positive)
{
    for (int mode = 0; mode < 6; ++mode)
    {
        const int entries = mode == 1 ? group : group + 3;
        storage[0] = static_cast<unsigned short>(mode == 5 ? -1 : entries);
        const int offset = mode == 3 ? -1 : 7;
        expectedCount = mode == 2 ? 0 : (mode == 4 ? -3 : 5);
        storage[2 * group + 2] = static_cast<unsigned short>(offset);
        storage[2 * group + 3] = static_cast<unsigned short>(expectedCount);
        expectedIDs = storage + (2 + entries * 2 + offset);
        for (int scenario = 0; scenario < 4; ++scenario)
        {
            trace = 0;
            flagReply = (scenario & 1) ? 3 : 0;
            memberReply = (scenario & 2) ? -1 : 0;
            const bool pass = (flagReply != 0) == positive;
            const bool lookup = mode == 0 || mode == 3 || mode == 4;
            const int expected = flagFirst ? (pass && lookup ? 12 : 1)
                : (!lookup ? 0 : (memberReply ? 21 : 2));
            if (fn(5987) != (lookup && memberReply && pass) || trace != expected)
                return false;
        }
    }
    return true;
}

extern "C" __declspec(dllexport) int runNamesTests()
{
    if (!check(checkFlaggedGroup325, 325, true, true)) return 1;
    if (!check(checkFlaggedGroup37, 37, true, true)) return 2;
    if (!check(checkFlaggedGroup486, 486, true, true)) return 3;
    if (!check(checkFlaggedGroup478, 478, true, true)) return 4;
    if (!check(checkFlaggedGroup499, 499, true, true)) return 5;
    if (!check(checkFlaggedGroup500, 500, true, true)) return 6;
    if (!check(checkFlaggedGroup206, 206, true, true)) return 7;
    if (!check(checkFlaggedGroup489, 489, true, true)) return 8;
    if (!check(checkFlaggedGroup71, 71, true, true)) return 9;
    if (!check(checkFlaggedGroup520, 520, true, true)) return 10;
    if (!check(checkFlaggedGroup382, 382, true, true)) return 11;
    if (!check(checkFlaggedGroup144, 144, true, true)) return 12;
    if (!check(checkFlaggedGroup568, 568, true, true)) return 13;
    if (!check(checkUnflaggedGroup363, 363, true, false)) return 14;
    if (!check(checkUnflaggedGroup356, 356, true, false)) return 15;
    if (!check(checkUnflaggedGroup63, 63, true, false)) return 16;
    if (!check(checkUnflaggedGroup500, 500, true, false)) return 17;
    if (!check(checkUnflaggedGroup382, 382, true, false)) return 18;
    if (!check(checkUnflaggedGroup492, 492, true, false)) return 19;
    if (!check(checkUnflaggedGroup508, 508, true, false)) return 20;
    if (!check(checkGroup73Flagged, 73, false, true)) return 21;
    if (!check(checkGroup33Flagged, 33, false, true)) return 22;
    if (!check(checkGroup63Flagged, 63, false, true)) return 23;
    if (!check(checkGroup106Flagged, 106, false, true)) return 24;
    if (!check(checkGroup329Flagged, 329, false, true)) return 25;
    if (!check(checkGroup119Flagged, 119, false, true)) return 26;
    if (!check(checkGroup167Flagged, 167, false, true)) return 27;
    if (!check(checkGroup299Flagged, 299, false, true)) return 28;
    if (!check(checkGroup487Flagged, 487, false, true)) return 29;
    if (!check(checkGroup363Flagged, 363, false, true)) return 30;
    if (!check(checkGroup52Flagged, 52, false, true)) return 31;
    if (!check(checkGroup63Unflagged, 63, false, false)) return 32;
    if (!check(checkGroup111Unflagged, 111, false, false)) return 33;
    if (!check(checkGroup172Unflagged, 172, false, false)) return 34;
    if (!check(checkGroup129Unflagged, 129, false, false)) return 35;
    if (!check(checkGroup444Unflagged, 444, false, false)) return 36;
    if (!check(checkGroup136Unflagged, 136, false, false)) return 37;
    if (!check(checkGroup492Unflagged, 492, false, false)) return 38;
    if (!check(checkGroup636Unflagged, 636, false, false)) return 39;
    return 0;
}
}
