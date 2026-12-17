#include "zones.hpp"

namespace
{
steam_callbacks::Effect descriptor;
int wantedSide;
int wantedPosition;
int reply;
unsigned calls;
unsigned observedMask;
bool valid;

bool passed(int result, unsigned expectedMask)
{
    const bool success = valid && calls == 1 && observedMask == expectedMask && result == reply;
    calls = 0;
    valid = true;
    return success;
}
}

namespace steam_callbacks
{
extern "C" int testField(const Effect* effect, int side, int position, unsigned mask,
                         int parameter, unsigned flags) noexcept
{
    ++calls;
    observedMask = mask;
    valid = valid && effect == &descriptor && side == wantedSide &&
            position == wantedPosition && !parameter && !flags;
    return reply;
}
}

extern "C" __declspec(dllexport) int runZonesTests()
{
    using namespace steam_zones;
    const int results[] = {0, 1, -7, 42};
    const int positions[] = {3, 7, 12};
    unsigned cases = 0;
    calls = 0;
    valid = true;
    for (int result : results)
    {
        reply = result;
        for (int side = 0; side < 2; ++side)
        {
            wantedSide = side;
            descriptor.player = static_cast<unsigned short>(1 - side);
            for (int position : positions)
            {
                wantedPosition = position;
                if (!passed(checkedOpposingMonster(&descriptor, side, position), 5138u))
                    return 1;
                if (!passed(monsterOnEitherSide(&descriptor, side, position), 4112u))
                    return 2;
                if (!passed(checkedMonsterZone(&descriptor, side, position), 5136u))
                    return 3;
                if (!passed(monsterWithCardTypeChecks(&descriptor, side, position), 1049616u))
                    return 4;
                if (!passed(restrictedFaceUpOpponent(&descriptor, side, position), 132118u))
                    return 5;
                if (!passed(flaggedFaceUpOpponent(&descriptor, side, position), 8389654u))
                    return 6;
                if (!passed(checkedFaceUpMonster(&descriptor, side, position), 1044u))
                    return 7;
                if (!passed(opposingMonsterWithPositionCheck(&descriptor, side, position), 4242u))
                    return 8;
                if (!passed(otherBackRowCard(&descriptor, side, position), 266304u))
                    return 9;
                if (!passed(otherCardOnEitherSide(&descriptor, side, position), 266352u))
                    return 10;
                if (!passed(checkedOtherBackRowCard(&descriptor, side, position), 267328u))
                    return 11;
                if (!passed(checkedOpposingBackRow(&descriptor, side, position), 5186u))
                    return 12;
                if (!passed(standardFaceUpOpponent(&descriptor, side, position), 4118u))
                    return 13;
                if (!passed(otherOwnBackRowWithTypeCheck(&descriptor, side, position), 278593u))
                    return 14;
                if (!passed(checkedOtherFieldCard(&descriptor, side, position), 267376u))
                    return 15;
                if (!passed(checkedFaceUpOpponent(&descriptor, side, position), 1046u))
                    return 16;
                if (!passed(standardFlaggedFaceUpOpponent(&descriptor, side, position), 8393750u))
                    return 17;
                if (!passed(standardOwnMonster(&descriptor, side, position), 4113u))
                    return 18;
                if (!passed(otherOwnBackRowCard(&descriptor, side, position), 266305u))
                    return 19;
                if (!passed(faceDownOpposingField(&descriptor, side, position), 122u))
                    return 20;
                if (!passed(relaxedOtherBackRowCard(&descriptor, side, position), 264256u))
                    return 21;
                if (!passed(fieldCardWithInstanceCheck(&descriptor, side, position), 262256u))
                    return 22;
                if (!passed(relaxedFaceUpOpponent(&descriptor, side, position), 2070u))
                    return 23;
                if (!passed(standardCheckedFaceUpOpponent(&descriptor, side, position), 5142u))
                    return 24;
                if (!passed(standardFieldOnEitherSide(&descriptor, side, position), 4208u))
                    return 25;
                if (!passed(fieldWithCombinedChecks(&descriptor, side, position), 2098288u))
                    return 26;
                if (!passed(fieldWithPairedChecks(&descriptor, side, position), 2097264u))
                    return 27;
                if (!passed(faceUpOwnMonster(&descriptor, side, position), 21u))
                    return 28;
                if (!passed(relaxedFaceUpMonster(&descriptor, side, position), 2068u))
                    return 29;
                if (!passed(opposingFieldWithExtraCheck(&descriptor, side, position), 1138u))
                    return 30;
                if (!passed(opposingFieldWithSearchCheck(&descriptor, side, position), 10354u))
                    return 31;
                if (!passed(ownMonsterWithOverlayCheck(&descriptor, side, position), 16779281u))
                    return 32;
                if (!passed(monsterWithOverlayCheck(&descriptor, side, position), 16779280u))
                    return 33;
                if (!passed(otherFieldWithSearchCheck(&descriptor, side, position), 270448u))
                    return 34;
                ++cases;
            }
        }
    }
    return cases == 24 ? 0 : 35;
}
