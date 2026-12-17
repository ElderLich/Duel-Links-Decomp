#pragma once

#include "steam_callbacks.hpp"

namespace steam_dispatch
{
using steam_callbacks::Admission;
using steam_callbacks::Effect;
using steam_callbacks::EffectInput;
using steam_callbacks::FieldTest;
using steam_callbacks::RegistryRow;
using steam_callbacks::findEffectRow;
using steam_callbacks::scanField;
using steam_callbacks::searchMode;

using CardTest = int (*)(int cardID);
struct FieldRule;
struct FieldStats;

// A pair has its own stride. The longer three-check table uses a different row.
struct AdmissionPair
{
    unsigned short cardID;
    unsigned char unknown[6];
    Admission first;
    Admission second;
};

static_assert(sizeof(AdmissionPair) == 24);
static_assert(__builtin_offsetof(AdmissionPair, first) == 8);
static_assert(__builtin_offsetof(AdmissionPair, second) == 16);

extern "C"
{
// Inferred external interfaces for the Steam helpers.
int monsterZoneCapacity(unsigned, unsigned) noexcept;
int queryEffectSource(Effect*, unsigned) noexcept;
int resolveFieldCardID(unsigned, int, int) noexcept;
int evaluatePackedActivation(unsigned, unsigned short, unsigned, int) noexcept;
int countGraveyardMatches(unsigned, CardTest, int) noexcept;
int checkZoneAccess(unsigned, int, int) noexcept;
int readCardEffectID(unsigned, int, int, int*) noexcept;
int resolveMonsterLevel(const FieldStats*, unsigned, int, int) noexcept;
int countFieldMatches(unsigned, CardTest, int, int) noexcept;
int resolveMonsterType(const FieldStats*, unsigned, int, int) noexcept;
int resolveAction(Effect*, EffectInput*, unsigned) noexcept;
int countSelectionNames(Effect*, unsigned, unsigned short, unsigned, int) noexcept;
int countMatchingAttachments(unsigned, unsigned, int) noexcept;
unsigned collectSelectionLevels(Effect*, unsigned, unsigned short, unsigned, int*) noexcept;
void computeFieldStats(unsigned, int, FieldStats*, int, int) noexcept;
int checkActionPermission(unsigned, int, int, int, int) noexcept;
int classifyFieldMonster(unsigned, int, int) noexcept;
int resolveSelection(Effect*, EffectInput*) noexcept;
int applyFieldAction(unsigned, int, int, int, int, unsigned) noexcept;
const FieldRule* findFieldRule(int, int) noexcept;
int evaluateFieldRule(const Effect*, int, int, const FieldRule*) noexcept;
const AdmissionPair* findAdmissionPair(int, int) noexcept;

// The two DLL names are observed exports. The internal names are inferred.
int availableMonsterZones(unsigned player) noexcept;
int effectSourceCardID(Effect* effect) noexcept;
int fieldCardID(unsigned player, int position) noexcept;
int checkPackedActivation(unsigned descriptor, unsigned short cardID, unsigned data) noexcept;
int countMatchingGraveyardCards(unsigned player, CardTest matches) noexcept;
int checkDeckAccess(unsigned player) noexcept;
int DLL_DuelGetThisCardEffectID(unsigned player, int position) noexcept;
int fieldMonsterLevel(unsigned player, int position) noexcept;
int countMatchingFieldMonsters(unsigned player, CardTest matches) noexcept;
int DLL_DuelGetFldMonstOrgLevel(unsigned player, int position) noexcept;
int fieldMonsterType(unsigned player, int position) noexcept;
int applyRelatedEffect(Effect* effect, EffectInput* related) noexcept;
int countDistinctSelectedNames(Effect* effect, unsigned player, unsigned short cardID, unsigned variant) noexcept;
int hasMatchingAttachment(unsigned player, unsigned position, int key) noexcept;
int availableZonesForPlayer(unsigned actingPlayer, unsigned fieldPlayer) noexcept;
unsigned selectedLevelMask(Effect* effect, unsigned player, unsigned short cardID, unsigned variant) noexcept;
void readFieldStats(unsigned player, int position, FieldStats* output) noexcept;
int checkCardPermission(unsigned player, int action, int cardID) noexcept;
int isFieldEffectMonster(unsigned player, int position) noexcept;
int scanEffectField(Effect* effect, FieldTest matches, unsigned excluded) noexcept;
FieldTest effectFieldTest(Effect* effect) noexcept;
int resolveGuardedSelection(Effect* effect, EffectInput* input) noexcept;
int applyStoredFieldAction(Effect* effect) noexcept;
int testSecondFieldRule(const Effect* effect, int player, int position) noexcept;
int checkFirstAdmissionPair(Effect* effect, EffectInput* input);
}
}
