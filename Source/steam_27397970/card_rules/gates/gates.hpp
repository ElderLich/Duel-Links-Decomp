#pragma once

#include "steam_callbacks.hpp"

namespace steam_gates
{
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::hasAdmissionException;
using steam_callbacks::sideFlag;

// Steam prefixes for the admission checks. Only the accessed fields are named.
struct GatePosition
{
    unsigned short cardID;
    unsigned char beforeFace[5];
    unsigned char faceUp;
    unsigned char beforeStatus[12];
    unsigned status;
    unsigned char tail[4];
};

struct GatePlayer
{
    unsigned encodedLife;
    unsigned char beforeHand[8];
    unsigned handCount;
    unsigned deckCount;
    unsigned graveyardCount;
    unsigned extraDeckCount;
    int banishedCount;
    unsigned char beforeField[60];
    GatePosition positions[13];
    unsigned char beforeLinks[8];
    unsigned short firstLink;
    unsigned char beforeFlags[10];
    unsigned flags;
    unsigned char remaining[4596];
};

struct PlayerLink
{
    unsigned short cardID;
    unsigned short type;
    int value;
    unsigned char beforeNext[4];
    unsigned short next;
    unsigned char remaining[2];
};

struct GateDuel
{
    GatePlayer players[2];
    unsigned flags;
    unsigned char beforeLinks[4144];
    PlayerLink links[256];
    unsigned char beforeTurn[28];
    unsigned turnPlayer;
    unsigned char beforeNumber[8];
    unsigned turnNumber;
    unsigned char beforePhase[4];
    unsigned phase;
    unsigned char beforeRules[24];
    unsigned rules;
};

struct GateContext
{
    unsigned char beforeLocation[3040];
    int location;
    unsigned amount;
};

struct GateBattle
{
    signed char player;
    unsigned char beforeDirect;
    unsigned char direct;
    unsigned char beforePosition[5];
    short position;
};

static_assert(sizeof(GatePosition) == 28 && sizeof(GatePlayer) == 5076);
static_assert(__builtin_offsetof(GatePosition, cardID) == 0);
static_assert(__builtin_offsetof(GatePosition, faceUp) == 7 && __builtin_offsetof(GatePosition, status) == 20);
static_assert(__builtin_offsetof(GatePlayer, encodedLife) == 0);
static_assert(__builtin_offsetof(GatePlayer, handCount) == 12 && __builtin_offsetof(GatePlayer, deckCount) == 16);
static_assert(__builtin_offsetof(GatePlayer, graveyardCount) == 20 && __builtin_offsetof(GatePlayer, extraDeckCount) == 24);
static_assert(__builtin_offsetof(GatePlayer, banishedCount) == 28 && __builtin_offsetof(GatePlayer, positions) == 92);
static_assert(__builtin_offsetof(GatePlayer, firstLink) == 464 && __builtin_offsetof(GatePlayer, flags) == 476);
static_assert(sizeof(PlayerLink) == 16 && __builtin_offsetof(PlayerLink, type) == 2);
static_assert(__builtin_offsetof(PlayerLink, value) == 4 && __builtin_offsetof(PlayerLink, next) == 12);
static_assert(__builtin_offsetof(GateDuel, flags) == 10152 && __builtin_offsetof(GateDuel, links) == 14300);
static_assert(__builtin_offsetof(GateDuel, turnPlayer) == 18424 && __builtin_offsetof(GateDuel, turnNumber) == 18436);
static_assert(__builtin_offsetof(GateDuel, phase) == 18444 && __builtin_offsetof(GateDuel, rules) == 18472);
static_assert(__builtin_offsetof(GateContext, location) == 3040 && __builtin_offsetof(GateContext, amount) == 3044);
static_assert(__builtin_offsetof(GateBattle, player) == 0 && __builtin_offsetof(GateBattle, direct) == 2);
static_assert(__builtin_offsetof(GateBattle, position) == 8);

extern GateDuel* gateDuel;
extern GateContext* gateContext;
extern GateBattle* gateBattle;
extern const unsigned* lifeMask;

inline const GatePlayer& sourcePlayer(const Effect& effect) noexcept
{
    return gateDuel->players[effect.player & 1];
}

inline const GatePlayer& otherPlayer(const Effect& effect) noexcept
{
    return gateDuel->players[(1 - effect.player) & 1];
}

inline bool activeSlot(const GatePosition& slot) noexcept
{
    return slot.cardID && !(slot.status & 0x20);
}

inline bool activeFieldZone(const GatePlayer& player) noexcept
{
    const auto& zone = player.positions[12];
    return activeSlot(zone) && zone.faceUp;
}

inline unsigned adjustedHand(const Effect& effect) noexcept
{
    return sourcePlayer(effect).handCount + (gateContext->location == 13);
}

inline bool opposingDirectAttack(const Effect& effect) noexcept
{
    return effect.event == 18 && !(effect.eventData & 0x2000)
        && gateBattle->player == 1 - effect.player && gateBattle->direct;
}

// The original checks validate the head, then trust the remaining links.
inline const PlayerLink* findPlayerLink(const GatePlayer& player, int cardID) noexcept
{
    const int first = player.firstLink;
    if (first >= 256)
        return nullptr;
    unsigned index = first;
    while (index)
    {
        const auto* link = &gateDuel->links[index];
        index = link->next;
        if ((link->type & 15) < 6 && link->cardID == cardID)
            return link;
    }
    return nullptr;
}

extern "C"
{
int checkSkill393And520(int slot) noexcept;
int mainPhaseSkill393And520(int slot) noexcept;
int checkSkill444(int slot) noexcept;
int mainPhaseSkill444(int slot) noexcept;
int checkSkill481(int slot) noexcept;
int mainPhaseSkill481(int slot) noexcept;
int checkSkill491(int slot) noexcept;
int mainPhaseSkill491(int slot) noexcept;
int checkSkill492(int slot) noexcept;
int mainPhaseSkill492(int slot) noexcept;
int checkSkill535(int slot) noexcept;
int mainPhaseSkill535(int slot) noexcept;
int checkSkill536(int slot) noexcept;
int mainPhaseSkill536(int slot) noexcept;
int checkSkill537(int slot) noexcept;
int mainPhaseSkill537(int slot) noexcept;
int checkSkill538(int slot) noexcept;
int mainPhaseSkill538(int slot) noexcept;
int checkSkill557(int slot) noexcept;
int mainPhaseSkill557(int slot) noexcept;
int checkSkill573(int slot) noexcept;
int mainPhaseSkill573(int slot) noexcept;
int checkSkill624(int slot) noexcept;
int mainPhaseSkill624(int slot) noexcept;
int checkSkill677And678(int slot) noexcept;
int mainPhaseSkill677And678(int slot) noexcept;
int checkSkill742(int slot) noexcept;
int mainPhaseSkill742(int slot) noexcept;
int checkSkill796(int slot) noexcept;
int mainPhaseSkill796(int slot) noexcept;
int checkSkill917(int slot) noexcept;
int mainPhaseSkill917(int slot) noexcept;
int checkSkill947(int slot) noexcept;
int mainPhaseSkill947(int slot) noexcept;
int checkSkill977(int slot) noexcept;
int mainPhaseSkill977(int slot) noexcept;
int checkSkill1020(int slot) noexcept;
int mainPhaseSkill1020(int slot) noexcept;
int checkSkill1145(int slot) noexcept;
int mainPhaseSkill1145(int slot) noexcept;
int checkSkill1184(int slot) noexcept;
int mainPhaseSkill1184(int slot) noexcept;
int checkSkill1195And1219And2036And2039(int slot) noexcept;
int mainPhaseSkill1195And1219And2036And2039(int slot) noexcept;
int checkSkill554(int slot) noexcept;
int mainPhaseSkill554(int slot) noexcept;
int checkSkill738(int slot) noexcept;
int mainPhaseSkill738(int slot) noexcept;
int admitOpposingDirectAttack(Effect* effect, EffectInput*) noexcept;
int admitFlaggedDirectAttack(Effect* effect, EffectInput*) noexcept;
int admitByBanishedCount(Effect* effect, EffectInput*) noexcept;
int admitByGraveyardMinimum(Effect* effect, EffectInput*) noexcept;
int admitEmptyExtraMonsterZones(Effect* effect, EffectInput*) noexcept;
int admitSmallOpposingHand(Effect* effect, EffectInput*) noexcept;
int admitLargeOpposingHand(Effect* effect, EffectInput*) noexcept;
int admitByOpposingHandLimit(Effect* effect, EffectInput*) noexcept;
int admitEmptyHandOutsideHand(Effect* effect, EffectInput*) noexcept;
int admitFirstMainPhase(Effect* effect, EffectInput*) noexcept;
int admitBattlePhase(Effect* effect, EffectInput*) noexcept;
int admitStandbyOutsideHand(Effect* effect, EffectInput*) noexcept;
int admitEitherActiveFieldZone(Effect* effect, EffectInput*) noexcept;
int admitLowerAdjustedLife(Effect* effect, EffectInput*) noexcept;
int admitEmptyFieldZone(Effect* effect, EffectInput*) noexcept;
int admitOccupiedFieldZone(Effect* effect, EffectInput*) noexcept;
int admitOwnFlag15Clear(Effect* effect, EffectInput*) noexcept;
int admitEmptyExtraDeck(Effect* effect, EffectInput*) noexcept;
int admitOwnFlag14Clear(Effect* effect, EffectInput*) noexcept;
int admitLargerAdjustedHand(Effect* effect, EffectInput*) noexcept;
int admitSmallerAdjustedHand(Effect* effect, EffectInput*) noexcept;
int admitMainOrOpposingBattlePhase(Effect* effect, EffectInput*) noexcept;
int admitOwnFlag21Clear(Effect* effect, EffectInput*) noexcept;
int admitLargerOpposingGraveyard(Effect* effect, EffectInput*) noexcept;
int admitFirstPlayerLink16882(Effect* effect, EffectInput*) noexcept;
int admitEitherOpposingHighFlag(Effect* effect, EffectInput*) noexcept;
int admitOpponentFlag21Set(Effect* effect, EffectInput*) noexcept;
int admitOwnFlag4Set(Effect* effect, EffectInput*) noexcept;
int admitOwnFlag19Clear(Effect* effect, EffectInput*) noexcept;
int admitEmptyGraveyard(Effect* effect, EffectInput*) noexcept;
int admitOwnActiveFieldZone(Effect* effect, EffectInput*) noexcept;
int admitOpposingActiveFieldZone(Effect* effect, EffectInput*) noexcept;
int admitByOpposingGraveyardMinimum(Effect* effect, EffectInput*) noexcept;
int admitOnlyOpposingFieldZone(Effect* effect, EffectInput*) noexcept;
int admitMainOrBattlePhase(Effect* effect, EffectInput*) noexcept;
int admitOpponentFlag14Set(Effect* effect, EffectInput*) noexcept;
int admitAnyOccupiedFieldZone(Effect* effect, EffectInput*) noexcept;
int admitBothFieldZonesEmpty(Effect* effect, EffectInput*) noexcept;
int admitHandAtMostTwo(Effect* effect, EffectInput*) noexcept;
int admitSecondMainByRules(Effect* effect, EffectInput*) noexcept;
int admitAdjustedHandOfThree(Effect* effect, EffectInput*) noexcept;
int admitAfterTurnZero(Effect* effect, EffectInput*) noexcept;
int admitBothOwnHighFlagsClear(Effect* effect, EffectInput*) noexcept;
int admitEmptyDeck(Effect* effect, EffectInput*) noexcept;
int admitSourceLink19904(Effect* effect, EffectInput*) noexcept;
int admitOwnFlag30Clear(Effect* effect, EffectInput*) noexcept;
int admitWithoutLink20334(Effect* effect, EffectInput*) noexcept;
int admitEitherPlayerFlag19(Effect* effect, EffectInput*) noexcept;
int admitSourceStatus25Set(Effect* effect, EffectInput*) noexcept;
int admitSourceStatus25Clear(Effect* effect, EffectInput*) noexcept;
int admitDuelFlag18(Effect* effect, EffectInput*) noexcept;
int admitValuedLink20593(Effect* effect, EffectInput*) noexcept;
int offerWithEmptyExtraDeck(Effect* effect, EffectInput*) noexcept;
int offerWithFlag14Clear(Effect* effect, EffectInput*) noexcept;
int offerWithoutLink20334(Effect* effect, EffectInput*) noexcept;
}
}
