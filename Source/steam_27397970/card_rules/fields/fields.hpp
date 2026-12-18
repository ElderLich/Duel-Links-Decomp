#pragma once

#include "steam_callbacks.hpp"

namespace steam_dispatch
{
struct FieldStats;
}

namespace steam_fields
{
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::chooseMode;
using steam_callbacks::instance;
using steam_callbacks::searchMode;
using steam_callbacks::testField;

// These interpretations are local to the callbacks that use them.
inline unsigned short selectionCount(const Effect& effect) noexcept { return effect.unknown[12]; }
inline unsigned short recordedMode(const Effect& effect) noexcept { return effect.unknown[13]; }
inline unsigned short recordedKey(const Effect& effect) noexcept { return effect.unknown[14]; }

struct Slot
{
    SelectionCard card;
    unsigned char beforeAttachment[4];
    unsigned short attachment;
    unsigned char beforeFlags[6];
    unsigned flags;
    unsigned status;
    unsigned char remaining[4];
};

struct PlayerField
{
    unsigned char beforePositions[92];
    Slot positions[13];
    unsigned char remaining[4620];
};

struct FieldState
{
    PlayerField players[2];
    unsigned char beforeTurn[8272];
    unsigned turnPlayer;
    unsigned char beforePhase[16];
    unsigned phase;
};

struct BattlePair
{
    signed char firstPlayer;
    signed char secondPlayer;
    unsigned char skipSecond;
    unsigned char beforePositions[5];
    short firstPosition;
    short secondPosition;
};

struct PromptState
{
    unsigned char beforeStage[3028];
    unsigned stage;
    unsigned step;
    unsigned char beforeCount[16];
    int count;
};

static_assert(sizeof(Slot) == 28 && sizeof(PlayerField) == 5076);
static_assert(__builtin_offsetof(PlayerField, positions) == 92);
static_assert(__builtin_offsetof(Slot, card) == 0 && __builtin_offsetof(SelectionCard, flags) == 2);
static_assert(__builtin_offsetof(Slot, attachment) == 8);
static_assert(__builtin_offsetof(Slot, flags) == 16 && __builtin_offsetof(Slot, status) == 20);
static_assert(__builtin_offsetof(FieldState, turnPlayer) == 18424);
static_assert(__builtin_offsetof(FieldState, phase) == 18444);
static_assert(__builtin_offsetof(BattlePair, firstPlayer) == 0);
static_assert(__builtin_offsetof(BattlePair, secondPlayer) == 1);
static_assert(__builtin_offsetof(BattlePair, skipSecond) == 2);
static_assert(__builtin_offsetof(BattlePair, firstPosition) == 8);
static_assert(__builtin_offsetof(BattlePair, secondPosition) == 10);
static_assert(__builtin_offsetof(PromptState, stage) == 3028);
static_assert(__builtin_offsetof(PromptState, step) == 3032);
static_assert(__builtin_offsetof(PromptState, count) == 3052);

extern FieldState* fieldState;
extern BattlePair* battlePair;
extern PromptState* promptState;
struct Attachment;

extern "C"
{
// External contracts inferred from the Steam callers.
int testSourceSideMonster(const Effect*, int, int) noexcept;
int hasCardAttached(int, int, int) noexcept;
int testDefaultFieldRule(const Effect*, int, int) noexcept;
int checkBackRowType(int, int) noexcept;
int classifyFieldMonster(unsigned, int, int) noexcept;
int resolveMonsterLevel(const steam_dispatch::FieldStats*, unsigned, int, int) noexcept;
int attachmentToSource(int, int, int, int) noexcept;
int linkedFromSource(int, int, int, int) noexcept;
int fieldCardID(int, int) noexcept;
int sameCardIdentity(int, int) noexcept;
int canChangeFieldPosition(int, int, int, int, int) noexcept;
int isListedPosition(const Effect*, int, int) noexcept;
int excludedFieldCard(int, int, int) noexcept;
unsigned short findLinkedPosition(int, int) noexcept;
int positionValue(const Effect*, int, int, unsigned*) noexcept;
int checkTurnPlayerTarget(unsigned, int, int, int, int, int) noexcept;
int continueChoice(Effect*, EffectInput*) noexcept;
const Attachment* findAttachment(unsigned, int, int) noexcept;

// Field names describe the ordinary test path. The shared helper can also
// collect masks or reverse the acting side. Slot indices come from the caller.
int requestMode342(Effect* effect, EffectInput* input) noexcept;
int requestMode101InMonsterZone(Effect* effect, EffectInput* input) noexcept;
int ownMonsterWithSearchCheck(const Effect* effect, int player, int position) noexcept;
int opposingMonsterWithTypeChecks(const Effect* effect, int player, int position) noexcept;
int faceDownOpposingMonster(const Effect* effect, int player, int position) noexcept;
int relaxedCheckedOpposingMonster(const Effect* effect, int player, int position) noexcept;
int checkedFaceDownOpposingCard(const Effect* effect, int player, int position) noexcept;
int checkedOtherFaceDownBackRow(const Effect* effect, int player, int position) noexcept;
int relaxedCheckedMonster(const Effect* effect, int player, int position) noexcept;
int opposingFaceUpMonsterWithStanceCheck(const Effect* effect, int player, int position) noexcept;
int standardCheckedFaceUpMonster(const Effect* effect, int player, int position) noexcept;
int opposingFaceUpMonsterWithExtraRestrictions(const Effect* effect, int player, int position) noexcept;
int faceDownOpposingBackRow(const Effect* effect, int player, int position) noexcept;
int standardCheckedFaceUpBackRow(const Effect* effect, int player, int position) noexcept;
int opposingMonsterWithCombinedChecks(const Effect* effect, int player, int position) noexcept;
int faceUpMonsterWithSearchCheck(const Effect* effect, int player, int position) noexcept;
int checkedOwnFaceUpMonster(const Effect* effect, int player, int position) noexcept;
int fieldOnEitherSide(const Effect* effect, int player, int position) noexcept;
int opposingFieldWithCombinedChecks(const Effect* effect, int player, int position) noexcept;
int opposingMonsterWithExtraRestrictions(const Effect* effect, int player, int position) noexcept;
int checkedOpposingFieldForSearch(const Effect* effect, int player, int position) noexcept;
int otherFaceUpBackRow(const Effect* effect, int player, int position) noexcept;
int checkedOwnMonster(const Effect* effect, int player, int position) noexcept;
int opposingFaceUpMonsterWithStatus(const Effect* effect, int player, int position) noexcept;
int checkedFaceUpOpposingField(const Effect* effect, int player, int position) noexcept;
int checkedOtherFaceUpBackRow(const Effect* effect, int player, int position) noexcept;
int opposingMonsterWithEligibilityCheck(const Effect* effect, int player, int position) noexcept;
int checkedFaceDownField(const Effect* effect, int player, int position) noexcept;
int standardFaceDownOpposingBackRow(const Effect* effect, int player, int position) noexcept;
int flaggedOpposingMonsterWithStanceCheck(const Effect* effect, int player, int position) noexcept;
int standardFaceUpOpposingBackRow(const Effect* effect, int player, int position) noexcept;
int checkedFaceUpField(const Effect* effect, int player, int position) noexcept;
int monsterWithExtraRestrictions(const Effect* effect, int player, int position) noexcept;
int faceUpMonsterOnEitherSide(const Effect* effect, int player, int position) noexcept;
int opposingMonsterWithOverlayCheck(const Effect* effect, int player, int position) noexcept;
int ownSpecialZoneWithStandardCheck(const Effect* effect, int player, int position) noexcept;
int relaxedFaceUpOpponentWithTypeCheck(const Effect* effect, int player, int position) noexcept;
int matchesOpposingFieldType(const Effect* effect, int player, int position) noexcept;
int matchesRestrictedOpposingMonster(const Effect* effect, int player, int position) noexcept;
int matchesFaceDownOpponentStance(const Effect* effect, int player, int position) noexcept;
int testMonsterBySourceSide(const Effect* effect, int player, int position) noexcept;
int matchesStandardFieldZone(const Effect* effect, int player, int position) noexcept;
int matchesFieldZoneWithTypeCheck(const Effect* effect, int player, int position) noexcept;
int testMonsterForSideChoice(const Effect* effect, int player, int position) noexcept;
int testMonsterWithAttachment8338(const Effect* effect, int player, int position) noexcept;
int testBackRowBySelectionCount(const Effect* effect, int player, int position) noexcept;
int testZoneForRecordedCard(const Effect* effect, int player, int position) noexcept;
int matchesOwnFaceUpSpellType(const Effect* effect, int player, int position) noexcept;
int matchesOwnBackRowType(const Effect* effect, int player, int position) noexcept;
int hasPositiveMonsterClass(const Effect* effect, int player, int position) noexcept;
int matchesMonsterWithFlagFour(const Effect* effect, int player, int position) noexcept;
int matchesOpposingMonsterWithFlagFour(const Effect* effect, int player, int position) noexcept;
int matchesFaceUpOpponentAtLevelFour(const Effect* effect, int player, int position) noexcept;
int matchesFaceDownCardLinkedToSource(const Effect* effect, int player, int position) noexcept;
int matchesOwnSpellLinkedFromSource(const Effect* effect, int player, int position) noexcept;
int matchesUnlinkedOpposingSetCard(const Effect* effect, int player, int position) noexcept;
int matchesFaceUpCard24407(const Effect* effect, int player, int position) noexcept;
int matchesRecordedMonsterLevel(const Effect* effect, int player, int position) noexcept;
int canChangeCheckedOpponentPosition(const Effect* effect, int player, int position) noexcept;
int canChangeFaceUpOpponentPosition(const Effect* effect, int player, int position) noexcept;
int canChangeRelaxedOpponentPosition(const Effect* effect, int player, int position) noexcept;
int matchesListedFaceUpMonster(const Effect* effect, int player, int position) noexcept;
int matchesEventMonsterPosition(const Effect* effect, int player, int position) noexcept;
int matchesOtherFaceUpCardWithoutExclusion(const Effect* effect, int player, int position) noexcept;
int matchesFaceUpOpponentWithoutExclusion(const Effect* effect, int player, int position) noexcept;
int promptForCurrentFieldInstance(Effect* effect, EffectInput* input) noexcept;
int matchesFirstLinkedMonster(const Effect* effect, int player, int position) noexcept;
int matchesFaceUpBackRowOutsideSearch(const Effect* effect, int player, int position) noexcept;
int matchesSpecialZoneOutsideSearch(const Effect* effect, int player, int position) noexcept;
int matchesFaceDownMonsterOutsideSearch(const Effect* effect, int player, int position) noexcept;
int matchesFaceDownMonsterForCard7933(const Effect* effect, int player, int position) noexcept;
int matchesOwnMonsterOutsideSecondBattleSlot(const Effect* effect, int player, int position) noexcept;
int matchesTurnPlayerTarget(const Effect* effect, int player, int position) noexcept;
int advanceTwoStageChoice(Effect* effect, EffectInput* input) noexcept;
int matchesBattlePairInPhaseThree(const Effect* effect, int player, int position) noexcept;
int matchesSourceAttachmentOfTypeFour(const Effect* effect, int player, int position) noexcept;
int testRestrictedFaceDownBackRow(const Effect* effect, int player, int position) noexcept;
}
}
