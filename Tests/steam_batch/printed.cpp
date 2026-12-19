#include "printed.hpp"

namespace steam_printed
{
static PrintedCard records[3];
static unsigned short indices[] = {2, 1};
const PrintedCard* printedCards = records;
const unsigned short* internalIDs = indices;
int firstID = 1999, endID = 2001;
static PlayerLists players[2];
const PlayerLists* cardLists = players;
unsigned short kindClass[384], kindFlag[384];
static int calls, receivedID, receivedReference, answer;

extern "C" int sameCard(int cardID, int referenceID) noexcept
{
    ++calls;
    receivedID = cardID;
    receivedReference = referenceID;
    return answer;
}

static bool checkIdentity(int (*fn)(int), int reference)
{
    for (answer = 0; answer <= 2; ++answer)
    {
        calls = 0;
        if (fn(3520) != answer || calls != 1 || receivedID != 3520 || receivedReference != reference)
            return false;
    }
    return true;
}

static bool checkListedIdentity(int (*fn)(int, int), int base, int reference)
{
    for (int side = 0; side < 4; ++side)
    {
        const int id = 47600 + side;
        players[side & 1].slots[base + 3].cardID = static_cast<unsigned short>(id);
        calls = 0;
        answer = side;
        if (fn(side, 3) != answer || calls != 1 || receivedID != id || receivedReference != reference)
            return false;
    }
    return true;
}

template<class T>
static bool testID(T (*fn)(int), int id, int, int)
{
    return fn(id) != 0;
}

static bool testID(int (*fn)(int, int), int id, int side, int base)
{
    players[side & 1].slots[base + 2].cardID = static_cast<unsigned short>(id);
    return fn(side, 2) != 0;
}

template<class Function>
static bool checkFields(Function fn, int base, unsigned maskA, unsigned valueA,
                        unsigned maskB, unsigned valueB, int column, int value)
{
    for (int id = 1998; id <= 2001; ++id)
    {
        const int index = id == 1999 ? 2 : (id == 2000 ? 1 : 0);
        const int side = id % 4;
        for (auto& row : records)
            row = {};
        PrintedCard& row = records[index];
        row = {valueA | ~maskA, valueB | ~maskB};
        unsigned short* kinds = column == 1 ? kindClass : kindFlag;
        kinds[6 * 63] = static_cast<unsigned short>(value);
        if (!testID(fn, id, side, base))
            return false;
        for (int i = 0; i < 32; ++i)
        {
            const unsigned bit = 1u << i;
            row.first ^= bit;
            const bool matchA = !(maskA & bit) && !(column && (bit & 0x3f0000u));
            if (testID(fn, id, side, base) != matchA)
                return false;
            row.first ^= bit;
            row.second ^= bit;
            if (testID(fn, id, side, base) != !(maskB & bit))
                return false;
            row.second ^= bit;
        }
        if (column)
        {
            kinds[6 * 63] = 0;
            if (testID(fn, id, side, base))
                return false;
        }
    }
    return true;
}

extern "C" __declspec(dllexport) int runPrintedTests()
{
    if (!checkIdentity(checkIdentity4088, 4088)) return 1;
    if (!checkIdentity(checkIdentity4758, 4758)) return 2;
    if (!checkIdentity(checkIdentity5069, 5069)) return 3;
    if (!checkIdentity(checkIdentity4007, 4007)) return 4;
    if (!checkIdentity(checkIdentity5222, 5222)) return 5;
    if (!checkIdentity(checkIdentity14950, 14950)) return 6;
    if (!checkIdentity(checkIdentity4041, 4041)) return 7;
    if (!checkIdentity(checkIdentity4766, 4766)) return 8;
    if (!checkIdentity(checkIdentity11133, 11133)) return 9;
    if (!checkIdentity(checkIdentity11087, 11087)) return 10;
    if (!checkIdentity(checkIdentity14137, 14137)) return 11;
    if (!checkIdentity(checkIdentity11022, 11022)) return 12;
    if (!checkIdentity(checkIdentity10933, 10933)) return 13;
    if (!checkIdentity(checkIdentity20287, 20287)) return 14;
    if (!checkIdentity(checkIdentity18825, 18825)) return 15;
    if (!checkIdentity(checkIdentity4998, 4998)) return 16;
    if (!checkIdentity(checkIdentity4999, 4999)) return 17;
    if (!checkListedIdentity(checkDeckIdentity4842, 301, 4842)) return 18;
    if (!checkListedIdentity(checkDeckIdentity9198, 301, 9198)) return 19;
    if (!checkListedIdentity(checkDeckIdentity15857, 301, 15857)) return 20;
    if (!checkListedIdentity(checkDeckIdentity16147, 301, 16147)) return 21;
    if (!checkListedIdentity(checkDeckIdentity17259, 301, 17259)) return 22;
    if (!checkListedIdentity(checkDeckIdentity17873, 301, 17873)) return 23;
    if (!checkListedIdentity(checkDeckIdentity15193, 301, 15193)) return 24;
    if (!checkListedIdentity(checkDeckIdentity15599, 301, 15599)) return 25;
    if (!checkListedIdentity(checkDeckIdentity4909, 301, 4909)) return 26;
    if (!checkListedIdentity(checkDeckIdentity15441, 301, 15441)) return 27;
    if (!checkListedIdentity(checkDeckIdentity15209, 301, 15209)) return 28;
    if (!checkListedIdentity(checkDeckIdentity15908, 301, 15908)) return 29;
    if (!checkListedIdentity(checkHandIdentity16808, 121, 16808)) return 30;
    if (!checkFields(hasRace10, 0, 0, 0, 0x7e00000u, 0x1400000u, 0, 0)) return 31;
    if (!checkFields(hasIcon2, 0, 0, 0, 0x1c0000u, 0x80000u, 0, 0)) return 32;
    if (!checkFields(hasRace15, 0, 0, 0, 0x7e00000u, 0x1e00000u, 0, 0)) return 33;
    if (!checkFields(hasRace18, 0, 0, 0, 0x7e00000u, 0x2400000u, 0, 0)) return 34;
    if (!checkFields(hasRace6, 0, 0, 0, 0x7e00000u, 0xc00000u, 0, 0)) return 35;
    if (!checkFields(hasRace2, 0, 0, 0, 0x7e00000u, 0x400000u, 0, 0)) return 36;
    if (!checkFields(hasRace4, 0, 0, 0, 0x7e00000u, 0x800000u, 0, 0)) return 37;
    if (!checkFields(hasRace1, 0, 0, 0, 0x7e00000u, 0x200000u, 0, 0)) return 38;
    if (!checkFields(hasRace23, 0, 0, 0, 0x7e00000u, 0x2e00000u, 0, 0)) return 39;
    if (!checkFields(hasRace32, 0, 0, 0, 0x7e00000u, 0x4000000u, 0, 0)) return 40;
    if (!checkFields(hasRace29, 0, 0, 0, 0x7e00000u, 0x3a00000u, 0, 0)) return 41;
    if (!checkFields(hasRace7, 0, 0, 0, 0x7e00000u, 0xe00000u, 0, 0)) return 42;
    if (!checkFields(hasRace21, 0, 0, 0, 0x7e00000u, 0x2a00000u, 0, 0)) return 43;
    if (!checkFields(hasRace3, 0, 0, 0, 0x7e00000u, 0x600000u, 0, 0)) return 44;
    if (!checkFields(hasIcon6, 0, 0, 0, 0x1c0000u, 0x180000u, 0, 0)) return 45;
    if (!checkFields(hasRace8, 0, 0, 0, 0x7e00000u, 0x1000000u, 0, 0)) return 46;
    if (!checkFields(hasRace22, 0, 0, 0, 0x7e00000u, 0x2c00000u, 0, 0)) return 47;
    if (!checkFields(hasDeckRace18, 301, 0, 0, 0x7e00000u, 0x2400000u, 0, 0)) return 48;
    if (!checkFields(hasDeckRace15, 301, 0, 0, 0x7e00000u, 0x1e00000u, 0, 0)) return 49;
    if (!checkFields(hasDeckRace10, 301, 0, 0, 0x7e00000u, 0x1400000u, 0, 0)) return 50;
    if (!checkFields(hasDeckRace9, 301, 0, 0, 0x7e00000u, 0x1200000u, 0, 0)) return 51;
    if (!checkFields(hasDeckRace7, 301, 0, 0, 0x7e00000u, 0xe00000u, 0, 0)) return 52;
    if (!checkFields(hasDeckRace23, 301, 0, 0, 0x7e00000u, 0x2e00000u, 0, 0)) return 53;
    if (!checkFields(hasDeckRace16, 301, 0, 0, 0x7e00000u, 0x2000000u, 0, 0)) return 54;
    if (!checkFields(hasDeckRace12, 301, 0, 0, 0x7e00000u, 0x1800000u, 0, 0)) return 55;
    if (!checkFields(hasDeckIcon2, 301, 0, 0, 0x1c0000u, 0x80000u, 0, 0)) return 56;
    if (!checkFields(hasDeckRace2, 301, 0, 0, 0x7e00000u, 0x400000u, 0, 0)) return 57;
    if (!checkFields(hasHandIcon3, 121, 0, 0, 0x1c0000u, 0xc0000u, 0, 0)) return 58;
    if (!checkFields(hasHandIcon2, 121, 0, 0, 0x1c0000u, 0x80000u, 0, 0)) return 59;
    if (!checkFields(hasGraveyardIcon3, 706, 0, 0, 0x1c0000u, 0xc0000u, 0, 0)) return 60;
    if (!checkFields(hasGraveyardIcon2, 706, 0, 0, 0x1c0000u, 0x80000u, 0, 0)) return 61;
    if (!checkFields(hasDeckAttribute2, 301, 0x3c00000u, 0x800000u, 0, 0, 0, 0)) return 62;
    if (!checkFields(hasDeckAttribute1, 301, 0x3c00000u, 0x400000u, 0, 0, 0, 0)) return 63;
    if (!checkFields(hasDeckAttribute5, 301, 0x3c00000u, 0x1400000u, 0, 0, 0, 0)) return 64;
    if (!checkFields(hasDeckAttribute3, 301, 0x3c00000u, 0xc00000u, 0, 0, 0, 0)) return 65;
    if (!checkFields(hasDeckAttribute4, 301, 0x3c00000u, 0x1000000u, 0, 0, 0, 0)) return 66;
    if (!checkFields(hasDeckAttribute6, 301, 0x3c00000u, 0x1800000u, 0, 0, 0, 0)) return 67;
    if (!checkFields(hasDeckAttribute7, 301, 0x3c00000u, 0x1c00000u, 0, 0, 0, 0)) return 68;
    if (!checkFields(hasHandAttribute2, 121, 0x3c00000u, 0x800000u, 0, 0, 0, 0)) return 69;
    if (!checkFields(hasHandAttribute1, 121, 0x3c00000u, 0x400000u, 0, 0, 0, 0)) return 70;
    if (!checkFields(hasGraveyardKind14, 706, 0x3f0000u, 0xe0000u, 0, 0, 0, 0)) return 71;
    if (!checkFields(hasGraveyardKind13, 706, 0x3f0000u, 0xd0000u, 0, 0, 0, 0)) return 72;
    if (!checkFields(hasAttribute1Race17, 0, 0x3c00000u, 0x400000u, 0x7e00000u, 0x2200000u, 0, 0)) return 73;
    if (!checkFields(hasAttribute2Race7, 0, 0x3c00000u, 0x800000u, 0x7e00000u, 0xe00000u, 0, 0)) return 74;
    if (!checkFields(hasAttribute5Race3, 0, 0x3c00000u, 0x1400000u, 0x7e00000u, 0x600000u, 0, 0)) return 75;
    if (!checkFields(hasAttribute1Race15, 0, 0x3c00000u, 0x400000u, 0x7e00000u, 0x1e00000u, 0, 0)) return 76;
    if (!checkFields(hasAttribute5Race7, 0, 0x3c00000u, 0x1400000u, 0x7e00000u, 0xe00000u, 0, 0)) return 77;
    if (!checkFields(hasAttribute4Race4, 0, 0x3c00000u, 0x1000000u, 0x7e00000u, 0x800000u, 0, 0)) return 78;
    if (!checkFields(hasAttribute2Race18, 0, 0x3c00000u, 0x800000u, 0x7e00000u, 0x2400000u, 0, 0)) return 79;
    if (!checkFields(hasAttribute1Race7, 0, 0x3c00000u, 0x400000u, 0x7e00000u, 0xe00000u, 0, 0)) return 80;
    if (!checkFields(hasAttribute1Race3, 0, 0x3c00000u, 0x400000u, 0x7e00000u, 0x600000u, 0, 0)) return 81;
    if (!checkFields(hasAttribute2Race32, 0, 0x3c00000u, 0x800000u, 0x7e00000u, 0x4000000u, 0, 0)) return 82;
    if (!checkFields(hasKind13Icon3, 0, 0x3f0000u, 0xd0000u, 0x1c0000u, 0xc0000u, 0, 0)) return 83;
    if (!checkFields(hasRace8Attribute3, 0, 0x3c00000u, 0xc00000u, 0x7e00000u, 0x1000000u, 0, 0)) return 84;
    if (!checkFields(hasRace23Attribute3, 0, 0x3c00000u, 0xc00000u, 0x7e00000u, 0x2e00000u, 0, 0)) return 85;
    if (!checkFields(hasRace15Attribute4, 0, 0x3c00000u, 0x1000000u, 0x7e00000u, 0x1e00000u, 0, 0)) return 86;
    if (!checkFields(hasRace14Attribute1, 0, 0x3c00000u, 0x400000u, 0x7e00000u, 0x1c00000u, 0, 0)) return 87;
    if (!checkFields(hasRace15Attribute2, 0, 0x3c00000u, 0x800000u, 0x7e00000u, 0x1e00000u, 0, 0)) return 88;
    if (!checkFields(hasRace32Attribute2, 0, 0x3c00000u, 0x800000u, 0x7e00000u, 0x4000000u, 0, 0)) return 89;
    if (!checkFields(hasRace22Attribute5, 0, 0x3c00000u, 0x1400000u, 0x7e00000u, 0x2c00000u, 0, 0)) return 90;
    if (!checkFields(hasRace23Attribute4, 0, 0x3c00000u, 0x1000000u, 0x7e00000u, 0x2e00000u, 0, 0)) return 91;
    if (!checkFields(hasKindClass10Attribute6, 0, 0x3c00000u, 0x1800000u, 0, 0, 1, 10)) return 92;
    if (!checkFields(hasKindClass18Attribute5, 0, 0x3c00000u, 0x1400000u, 0, 0, 1, 18)) return 93;
    if (!checkFields(hasKindClass18Attribute2, 0, 0x3c00000u, 0x800000u, 0, 0, 1, 18)) return 94;
    if (!checkFields(hasKindClass3Attribute2, 0, 0x3c00000u, 0x800000u, 0, 0, 1, 3)) return 95;
    if (!checkFields(hasKindClass18Attribute4, 0, 0x3c00000u, 0x1000000u, 0, 0, 1, 18)) return 96;
    if (!checkFields(hasKindClass12Attribute2, 0, 0x3c00000u, 0x800000u, 0, 0, 1, 12)) return 97;
    if (!checkFields(hasKindClass3Attribute3, 0, 0x3c00000u, 0xc00000u, 0, 0, 1, 3)) return 98;
    if (!checkFields(hasKindClass3Attribute1, 0, 0x3c00000u, 0x400000u, 0, 0, 1, 3)) return 99;
    if (!checkFields(hasKindClass12Attribute3, 0, 0x3c00000u, 0xc00000u, 0, 0, 1, 12)) return 100;
    if (!checkFields(hasKindFlag2Attribute6, 0, 0x3c00000u, 0x1800000u, 0, 0, 2, 2)) return 101;
    return 0;
}
}
