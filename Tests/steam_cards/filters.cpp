#include "filters.hpp"

// The isolated fixture supplies its own helpers. Call order, argument widths,
// null pointers and non-Boolean return values are checked at the boundary.
namespace
{
using steam_callbacks::CandidateTest;
using steam_callbacks::DuelState;
using steam_callbacks::Effect;
using steam_callbacks::SelectionRow;

DuelState state;
Effect source;
SelectionRow rule;
int activeSide;
int slot;
int response;
int calls;
unsigned checks;
unsigned expectedSide;
unsigned expectedMask;
int expectedDestination;
int expectedFlags;
int expectedValue;
CandidateTest expectedTest;
enum Search { unkeyedGraveyard, keyedGraveyard, keyedDeck };
Search search;
bool valid;

void beginCheck(unsigned mask = 0)
{
    valid = true;
    calls = 0;
    expectedMask = mask;
    ++checks;
}

bool accepted(int received, int wanted, int expectedCalls = 1)
{
    return valid && calls == expectedCalls && received == wanted;
}

bool selection(unsigned side, int cardID, int variant, CandidateTest test, unsigned mask)
{
    return side == expectedSide && cardID == 62001 && variant == -32768 &&
           test == expectedTest && mask == 0x81008003u;
}

int rowCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 17;
}
}

namespace steam_callbacks
{
DuelState* duelState = &state;

extern "C" int testField(const Effect* effect, int side, int position,
                         unsigned mask, int parameter, unsigned flags) noexcept
{
    ++calls;
    valid = valid && effect == &source && side == activeSide && position == slot &&
            mask == expectedMask && !parameter && !flags;
    return response;
}

extern "C" int scanGraveyard(int player, int cardID, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    ++calls;
    valid = valid && selection(player, cardID, variant, test, mask);
    if (search == Search::keyedGraveyard)
    {
        valid = valid && key && *key == expectedValue && !mode;
        if (key)
            *key = 31;
    }
    else
    {
        valid = valid && search == Search::unkeyedGraveyard &&
                key == nullptr && mode == expectedFlags;
    }
    return response;
}

extern "C" int checkHandSlot(unsigned side, int cardID, int index, int variant,
                             CandidateTest test, int* key, unsigned mask, unsigned mode) noexcept
{
    ++calls;
    valid = valid && selection(side, cardID, variant, test, mask) && index == slot &&
            key == nullptr && mode == expectedMask;
    return response;
}

extern "C" int scanDeck(int player, int cardID, int variant, CandidateTest test,
                        int* key, unsigned mask, int mode) noexcept
{
    ++calls;
    valid = valid && search == Search::keyedDeck && selection(player, cardID, variant, test, mask) &&
            mode == 0 && key && *key == expectedValue;
    if (key)
        *key = 13;
    return response;
}
}

namespace steam_filters
{
extern "C" int requestFieldDeparture(int side, int first, int cardID, int destination,
                                     int flags, int extra, int mode) noexcept
{
    ++calls;
    valid = valid && side == activeSide && first == 0 && cardID == 78901 &&
            destination == expectedDestination && flags == expectedFlags && !extra && mode == -37;
    return response;
}

extern "C" int visitPhasePile(unsigned side, unsigned id, int zone, int mode, int flags) noexcept
{
    ++calls;
    valid = valid && side == expectedSide && id == 78901u && expectedDestination == 16 &&
            zone == 16 && mode == -37 && flags == 97;
    return response;
}

extern "C" int visitPhaseRecord(unsigned side, unsigned id, int zone, int mode, int flags) noexcept
{
    ++calls;
    valid = valid && side == expectedSide && id == 78901u && expectedDestination == 18 &&
            zone == 18 && mode == -37 && flags == 97;
    return response;
}

extern "C" int visitPhaseBackRow(unsigned side, unsigned id, int option, int mode, int flags) noexcept
{
    ++calls;
    valid = valid && side == expectedSide && id == 78901u && expectedDestination == 0 &&
            option == 0 && mode == -37 && flags == 97;
    return response;
}

// The wrappers only pass these pointers. Any invocation here fails the test.
extern "C" int sharedPileCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 1;
}

extern "C" int handInstanceCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 2;
}

extern "C" int handCardRuleCandidate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 3;
}

extern "C" __declspec(dllexport) int runFiltersTests()
{
    checks = 0;
    const int results[] = {0, 1, -7, 42};
    const unsigned toggles[] = {0, 1, 2, 0x80000001u};
    const short parameters[] = {-32768, -2, -1, 0, 32767};
    rule.cardID = 62001;
    rule.variant = -32768;
    rule.mask = 0x81008003u;

    for (int result : results)
    {
        response = result;
        for (int side = 0; side < 2; ++side)
        {
            activeSide = side;
            source.player = static_cast<unsigned short>(1 - side);
            slot = side ? 12 : 3;
            beginCheck(6160u);
            if (!accepted(relaxedMonsterZone(&source, activeSide, slot), result))
                return 1;
            beginCheck(6162u);
            if (!accepted(relaxedOpposingMonsterZone(&source, activeSide, slot), result))
                return 2;
            beginCheck(4162u);
            if (!accepted(opposingBackRow(&source, activeSide, slot), result))
                return 3;
            beginCheck(22u);
            if (!accepted(opposingFaceUpMonster(&source, activeSide, slot), result))
                return 4;
            beginCheck(132114u);
            if (!accepted(restrictedOpposingMonster(&source, activeSide, slot), result))
                return 5;
            beginCheck(268400u);
            if (!accepted(otherFieldCard(&source, activeSide, slot), result))
                return 6;
            beginCheck(5232u);
            if (!accepted(checkedFieldCard(&source, activeSide, slot), result))
                return 7;
            beginCheck(5234u);
            if (!accepted(checkedOpposingFieldCard(&source, activeSide, slot), result))
                return 8;
            beginCheck(266256u);
            if (!accepted(otherMonsterChoice(&source, activeSide, slot), result))
                return 9;
            beginCheck(5184u);
            if (!accepted(checkedBackRow(&source, activeSide, slot), result))
                return 10;
            beginCheck(6258u);
            if (!accepted(relaxedOpposingField(&source, activeSide, slot), result))
                return 11;
            beginCheck(6257u);
            if (!accepted(relaxedOwnField(&source, activeSide, slot), result))
                return 12;

            expectedFlags = 0;
            expectedDestination = 16;
            beginCheck();
            if (!accepted(requestFieldToGraveyard(side, 78901, -37), result))
                return 13;
            expectedDestination = 17;
            beginCheck();
            if (!accepted(requestFieldBanish(side, 78901, -37), result))
                return 14;
            expectedDestination = 13;
            beginCheck();
            if (!accepted(requestFieldToHand(side, 78901, -37), result))
                return 15;
            expectedDestination = 16;
            expectedFlags = 2;
            beginCheck();
            if (!accepted(requestFlaggedFieldToGraveyard(side, 78901, -37), result))
                return 18;

            for (unsigned flag : toggles)
            {
                state.sideFlag = flag;
                const unsigned player = side ? 0x40000001u : 0u;
                expectedSide = player ^ flag;
                expectedDestination = 16;
                beginCheck();
                if (!accepted(checkGraveyardForSide(player, 78901, -37, 97), result))
                    return 16;
                expectedDestination = 18;
                beginCheck();
                if (!accepted(checkExtraDeckRecord(player, 78901, -37, 97), result))
                    return 17;
                expectedDestination = 0;
                beginCheck();
                if (!accepted(checkBackRowWithoutReversal(player, 78901, -37, 97),
                              flag ? 1 : result, flag ? 0 : 1))
                    return 19;
            }

            slot = side ? -13 : 7;
            expectedSide = side;
            rule.parameter = -2;
            rule.predicate = rowCandidate;
            search = Search::unkeyedGraveyard;
            expectedTest = nullptr;
            expectedFlags = 2048;
            beginCheck();
            if (!accepted(scanGraveyardWithoutPredicate(&rule, side), result))
                return 20;
            expectedTest = sharedPileCandidate;
            expectedFlags = 0;
            beginCheck();
            if (!accepted(scanGraveyardWithPileRule(&rule, side), result))
                return 21;
            beginCheck(0);
            if (!accepted(checkHandWithPileRule(&rule, side, slot), result))
                return 22;
            expectedTest = handInstanceCandidate;
            beginCheck(2);
            if (!accepted(checkHandByInstance(&rule, side, slot), result))
                return 23;
            expectedTest = handCardRuleCandidate;
            beginCheck(1);
            if (!accepted(checkHandByCardRule(&rule, side, slot), result))
                return 24;

            for (short fixed : parameters)
            {
                rule.parameter = fixed;
                rule.predicate = side ? rowCandidate : nullptr;
                expectedTest = rule.predicate;
                const unsigned short key = side ? 65535 : 417;
                expectedValue = fixed == -1 ? key : fixed;
                search = Search::keyedDeck;
                beginCheck();
                if (!accepted(scanDeckWithRowKey(&rule, side, key), result) || rule.parameter != fixed)
                    return 25;
                search = Search::keyedGraveyard;
                beginCheck();
                if (!accepted(scanGraveyardWithRowKey(&rule, side, key), result) || rule.parameter != fixed)
                    return 26;
            }
        }
    }
    return checks == 344u ? 0 : 27;
}
}
