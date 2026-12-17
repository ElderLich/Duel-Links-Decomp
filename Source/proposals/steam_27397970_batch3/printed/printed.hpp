#pragma once

namespace steam_printed
{
struct PrintedCard
{
    unsigned first;
    unsigned second;
};
struct CardSlot
{
    unsigned short cardID;
    unsigned short other;
};
struct PlayerLists
{
    CardSlot slots[1269];
};
static_assert(sizeof(PrintedCard) == 8);
static_assert(sizeof(PlayerLists) == 5076);

extern const PrintedCard* printedCards;
extern const unsigned short* internalIDs;
extern int firstID, endID;
extern const PlayerLists* cardLists;

// Each view starts at its own column in the six-word kind table.
extern unsigned short kindClass[];
extern unsigned short kindFlag[];
extern "C" int sameCard(int cardID, int referenceID) noexcept;

inline const PrintedCard& printed(int id) noexcept
{
    if (id < firstID || id >= endID)
        return printedCards[0];
    return printedCards[internalIDs[id - firstID]];
}

// Callers supply a valid slot relative to the selected list.
constexpr int handCards = 121, deckCards = 301, graveyardCards = 706;
inline int listedID(int side, int slot, int base) noexcept
{
    return cardLists[side & 1].slots[base + slot].cardID;
}

extern "C"
{
    int checkIdentity4088(int cardID) noexcept;
    int checkIdentity4758(int cardID) noexcept;
    int checkIdentity5069(int cardID) noexcept;
    int checkIdentity4007(int cardID) noexcept;
    int checkIdentity5222(int cardID) noexcept;
    int checkIdentity14950(int cardID) noexcept;
    int checkIdentity4041(int cardID) noexcept;
    int checkIdentity4766(int cardID) noexcept;
    int checkIdentity11133(int cardID) noexcept;
    int checkIdentity11087(int cardID) noexcept;
    int checkIdentity14137(int cardID) noexcept;
    int checkIdentity11022(int cardID) noexcept;
    int checkIdentity10933(int cardID) noexcept;
    int checkIdentity20287(int cardID) noexcept;
    int checkIdentity18825(int cardID) noexcept;
    int checkIdentity4998(int cardID) noexcept;
    int checkIdentity4999(int cardID) noexcept;
    int checkDeckIdentity4842(int side, int slot) noexcept;
    int checkDeckIdentity9198(int side, int slot) noexcept;
    int checkDeckIdentity15857(int side, int slot) noexcept;
    int checkDeckIdentity16147(int side, int slot) noexcept;
    int checkDeckIdentity17259(int side, int slot) noexcept;
    int checkDeckIdentity17873(int side, int slot) noexcept;
    int checkDeckIdentity15193(int side, int slot) noexcept;
    int checkDeckIdentity15599(int side, int slot) noexcept;
    int checkDeckIdentity4909(int side, int slot) noexcept;
    int checkDeckIdentity15441(int side, int slot) noexcept;
    int checkDeckIdentity15209(int side, int slot) noexcept;
    int checkDeckIdentity15908(int side, int slot) noexcept;
    int checkHandIdentity16808(int side, int slot) noexcept;
    bool hasRace10(int cardID) noexcept;
    bool hasIcon2(int cardID) noexcept;
    bool hasRace15(int cardID) noexcept;
    bool hasRace18(int cardID) noexcept;
    bool hasRace6(int cardID) noexcept;
    bool hasRace2(int cardID) noexcept;
    bool hasRace4(int cardID) noexcept;
    bool hasRace1(int cardID) noexcept;
    bool hasRace23(int cardID) noexcept;
    bool hasRace32(int cardID) noexcept;
    bool hasRace29(int cardID) noexcept;
    bool hasRace7(int cardID) noexcept;
    bool hasRace21(int cardID) noexcept;
    bool hasRace3(int cardID) noexcept;
    bool hasIcon6(int cardID) noexcept;
    bool hasRace8(int cardID) noexcept;
    bool hasRace22(int cardID) noexcept;
    bool hasDeckRace18(int side, int slot) noexcept;
    bool hasDeckRace15(int side, int slot) noexcept;
    bool hasDeckRace10(int side, int slot) noexcept;
    bool hasDeckRace9(int side, int slot) noexcept;
    bool hasDeckRace7(int side, int slot) noexcept;
    bool hasDeckRace23(int side, int slot) noexcept;
    bool hasDeckRace16(int side, int slot) noexcept;
    bool hasDeckRace12(int side, int slot) noexcept;
    bool hasDeckIcon2(int side, int slot) noexcept;
    bool hasDeckRace2(int side, int slot) noexcept;
    bool hasHandIcon3(int side, int slot) noexcept;
    bool hasHandIcon2(int side, int slot) noexcept;
    bool hasGraveyardIcon3(int side, int slot) noexcept;
    bool hasGraveyardIcon2(int side, int slot) noexcept;
    bool hasDeckAttribute2(int side, int slot) noexcept;
    bool hasDeckAttribute1(int side, int slot) noexcept;
    bool hasDeckAttribute5(int side, int slot) noexcept;
    bool hasDeckAttribute3(int side, int slot) noexcept;
    bool hasDeckAttribute4(int side, int slot) noexcept;
    bool hasDeckAttribute6(int side, int slot) noexcept;
    bool hasDeckAttribute7(int side, int slot) noexcept;
    bool hasHandAttribute2(int side, int slot) noexcept;
    bool hasHandAttribute1(int side, int slot) noexcept;
    bool hasGraveyardKind14(int side, int slot) noexcept;
    bool hasGraveyardKind13(int side, int slot) noexcept;
    int hasAttribute1Race17(int cardID) noexcept;
    int hasAttribute2Race7(int cardID) noexcept;
    int hasAttribute5Race3(int cardID) noexcept;
    int hasAttribute1Race15(int cardID) noexcept;
    int hasAttribute5Race7(int cardID) noexcept;
    int hasAttribute4Race4(int cardID) noexcept;
    int hasAttribute2Race18(int cardID) noexcept;
    int hasAttribute1Race7(int cardID) noexcept;
    int hasAttribute1Race3(int cardID) noexcept;
    int hasAttribute2Race32(int cardID) noexcept;
    int hasKind13Icon3(int cardID) noexcept;
    int hasRace8Attribute3(int cardID) noexcept;
    int hasRace23Attribute3(int cardID) noexcept;
    int hasRace15Attribute4(int cardID) noexcept;
    int hasRace14Attribute1(int cardID) noexcept;
    int hasRace15Attribute2(int cardID) noexcept;
    int hasRace32Attribute2(int cardID) noexcept;
    int hasRace22Attribute5(int cardID) noexcept;
    int hasRace23Attribute4(int cardID) noexcept;
    int hasKindClass10Attribute6(int cardID) noexcept;
    int hasKindClass18Attribute5(int cardID) noexcept;
    int hasKindClass18Attribute2(int cardID) noexcept;
    int hasKindClass3Attribute2(int cardID) noexcept;
    int hasKindClass18Attribute4(int cardID) noexcept;
    int hasKindClass12Attribute2(int cardID) noexcept;
    int hasKindClass3Attribute3(int cardID) noexcept;
    int hasKindClass3Attribute1(int cardID) noexcept;
    int hasKindClass12Attribute3(int cardID) noexcept;
    int hasKindFlag2Attribute6(int cardID) noexcept;
}
}
