#include "dispatch.hpp"

// Synthetic helper implementations for this fixture only.
namespace
{
using namespace steam_dispatch;
Effect source{};
RegistryRow registration{};
AdmissionPair pair{};
alignas(16) unsigned char placeholder[16]{};
FieldStats* output;
const FieldRule* rule;
EffectInput* input;
unsigned side;
unsigned zoneRules;
int mode;
int result;
int firstResult;
bool available;
unsigned calls;
bool valid;
unsigned tested;
constexpr unsigned mask = 0x81000011u;
constexpr int slot = -3;
constexpr unsigned short id = 65534;

void reset() noexcept
{
    valid = true;
    calls = 0;
    ++tested;
}

int record(unsigned step, bool right) noexcept
{
    valid = valid && right;
    calls = calls * 100 + step;
    return result;
}

bool observed(unsigned expected) noexcept
{
    return valid && calls == expected;
}

int cardTest(int) noexcept
{
    valid = false;
    return 0;
}

int fieldTest(const Effect*, int, int) noexcept
{
    valid = false;
    return 0;
}

int first(Effect* effect, EffectInput* other) noexcept
{
    record(26, effect == &source && other == input);
    return firstResult;
}

int second(Effect* effect, EffectInput* other) noexcept
{
    return record(27, effect == &source && other == input);
}
}

namespace steam_callbacks
{
extern "C" int scanField(Effect* effect, FieldTest predicate, unsigned excluded, int search, int all) noexcept
{
    return record(19, effect == &source && predicate == fieldTest && excluded == mask &&
                      search == 0x8002 && all == 0);
}

extern "C" const RegistryRow* findEffectRow(Effect* effect, int* optional) noexcept
{
    record(20, effect == &source && !optional);
    return available ? &registration : nullptr;
}
}

namespace steam_dispatch
{
extern "C" int monsterZoneCapacity(unsigned player, unsigned rules) noexcept
{
    return record(1, player == side && rules == zoneRules);
}

extern "C" int queryEffectSource(Effect* effect, unsigned group) noexcept
{
    return record(2, effect == &source && group == 0);
}

extern "C" int resolveFieldCardID(unsigned player, int position, int option) noexcept
{
    return record(3, player == side && position == slot && option == 0);
}

extern "C" int evaluatePackedActivation(unsigned key, unsigned short number, unsigned data, int option) noexcept
{
    return record(4, key == mask && number == id && data == side && !option);
}

extern "C" int countGraveyardMatches(unsigned player, CardTest predicate, int excluded) noexcept
{
    return record(5, player == side && predicate == cardTest && excluded == -1);
}

extern "C" int checkZoneAccess(unsigned player, int zone, int key) noexcept
{
    return record(6, player == side && zone == 15 && key == 0);
}

extern "C" int readCardEffectID(unsigned player, int position, int option, int* extra) noexcept
{
    return record(7, player == side && position == slot && option == 1 && !extra);
}

extern "C" int resolveMonsterLevel(const FieldStats* existing, unsigned player, int position, int option) noexcept
{
    return record(8, !existing && player == side && position == slot && option == mode);
}

extern "C" int countFieldMatches(unsigned player, CardTest predicate, int excluded, int option) noexcept
{
    return record(9, player == side && predicate == cardTest && excluded == -1 && option == 1);
}

extern "C" int resolveMonsterType(const FieldStats* existing, unsigned player, int position, int option) noexcept
{
    return record(10, !existing && player == side && position == slot && option == -1);
}

extern "C" int resolveAction(Effect* effect, EffectInput* related, unsigned option) noexcept
{
    return record(11, effect == &source && related == input && option == 1);
}

extern "C" int countSelectionNames(Effect* effect, unsigned player, unsigned short key,
                                   unsigned variant, int option) noexcept
{
    return record(12, effect == &source && player == side && key == id && variant == mask && option == 0);
}

extern "C" int countMatchingAttachments(unsigned player, unsigned position, int key) noexcept
{
    return record(13, player == side && position == 5 && key == -147);
}

extern "C" unsigned collectSelectionLevels(Effect* effect, unsigned player, unsigned short key,
                                           unsigned variant, int* counts) noexcept
{
    return static_cast<unsigned>(record(15, effect == &source && player == side &&
                                            key == id && variant == mask && !counts));
}

extern "C" void computeFieldStats(unsigned player, int position, FieldStats* stats, int a, int b) noexcept
{
    record(16, player == side && position == slot && stats == output && a == 0 && b == 0);
}

extern "C" int checkActionPermission(unsigned player, int action, int key, int position, int other) noexcept
{
    return record(17, player == side && action == 17 && key == id && position == -1 && other == id);
}

extern "C" int classifyFieldMonster(unsigned player, int position, int option) noexcept
{
    return record(18, player == side && position == slot && option == 0);
}

extern "C" int resolveSelection(Effect* effect, EffectInput* other) noexcept
{
    return record(21, effect == &source && other == input);
}

extern "C" int applyFieldAction(unsigned player, int position, int a, int b, int c, unsigned flags) noexcept
{
    return record(22, player == 65533 && position == 65534 && !a && !b && c == 1 && flags == 0);
}

extern "C" const FieldRule* findFieldRule(int key, int ordinal) noexcept
{
    record(23, key == id && ordinal == 1);
    return rule;
}

extern "C" int evaluateFieldRule(const Effect* effect, int player, int position,
                                 const FieldRule* selected) noexcept
{
    return record(24, effect == &source && player == 1 && position == slot && selected == rule);
}

extern "C" const AdmissionPair* findAdmissionPair(int key, int ordinal) noexcept
{
    record(25, key == id && ordinal == 0);
    return available ? &pair : nullptr;
}

extern "C" __declspec(dllexport) int runDispatchTests()
{
    tested = 0;
    source.player = 65533;
    source.position = 65534;
    source.cardID = id;
    source.unknown[3] = 0x8002;
    pair.first = first;
    pair.second = second;
    const unsigned players[] = {0, 1, 0x80000001u};
    const int replies[] = {0, 1, -1, 7, -2147483647 - 1};

    for (unsigned player : players)
    {
        side = player;
        for (int reply : replies)
        {
            result = reply;
            zoneRules = 0;
            reset();
            if (availableMonsterZones(player) != reply || !observed(1))
                return 1;
            reset();
            if (effectSourceCardID(&source) != reply || !observed(2))
                return 2;
            reset();
            if (fieldCardID(player, slot) != reply || !observed(3))
                return 3;
            reset();
            if (checkPackedActivation(mask, id, player) != reply || !observed(4))
                return 4;
            reset();
            if (countMatchingGraveyardCards(player, cardTest) != reply || !observed(5))
                return 5;
            reset();
            if (checkDeckAccess(player) != reply || !observed(6))
                return 6;
            reset();
            if (DLL_DuelGetThisCardEffectID(player, slot) != reply || !observed(7))
                return 7;
            mode = 0;
            reset();
            if (fieldMonsterLevel(player, slot) != reply || !observed(8))
                return 8;
            reset();
            if (countMatchingFieldMonsters(player, cardTest) != reply || !observed(9))
                return 9;
            mode = 1;
            reset();
            if (DLL_DuelGetFldMonstOrgLevel(player, slot) != reply || !observed(8))
                return 10;
            reset();
            if (fieldMonsterType(player, slot) != reply || !observed(10))
                return 11;
            reset();
            if (countDistinctSelectedNames(&source, player, id, mask) != reply || !observed(12))
                return 13;
            reset();
            if (hasMatchingAttachment(player, 5, -147) != (reply > 0) || !observed(13))
                return 14;
            for (unsigned actor : players)
            {
                zoneRules = actor == player ? 0u : 2097152u;
                reset();
                if (availableZonesForPlayer(actor, player) != reply || !observed(1))
                    return 15;
            }
            reset();
            if (selectedLevelMask(&source, player, id, mask) != static_cast<unsigned>(reply) || !observed(15))
                return 16;
            reset();
            if (checkCardPermission(player, 17, id) != reply || !observed(17))
                return 18;
            reset();
            if (isFieldEffectMonster(player, slot) != (reply > 0) || !observed(18))
                return 19;
            reset();
            if (scanEffectField(&source, fieldTest, mask) != reply || !observed(19))
                return 20;
            reset();
            if (applyStoredFieldAction(&source) != 1 || !observed(22))
                return 23;

            for (int present = 0; present < 2; ++present)
            {
                // These opaque pointers serve only as identity tokens.
                void* token = present ? placeholder : nullptr;
                output = static_cast<FieldStats*>(token);
                input = static_cast<EffectInput*>(token);
                rule = static_cast<const FieldRule*>(token);
                reset();
                if (applyRelatedEffect(&source, input) != 0 || !observed(11))
                    return 12;
                reset();
                readFieldStats(player, slot, output);
                if (!observed(16))
                    return 17;
                reset();
                if (resolveGuardedSelection(&source, input) != reply || !observed(21))
                    return 22;
                reset();
                if (testSecondFieldRule(&source, 1, slot) != reply || !observed(2324))
                    return 24;
                for (int found = 0; found < 2; ++found)
                {
                    available = found != 0;
                    registration.fieldTest = present ? fieldTest : nullptr;
                    reset();
                    if (effectFieldTest(&source) != (available ? registration.fieldTest : nullptr) || !observed(20))
                        return 21;
                    for (int gate : replies)
                    {
                        firstResult = gate;
                        reset();
                        const int got = checkFirstAdmissionPair(&source, input);
                        const unsigned trace = !available ? 25 : !gate ? 2526 : 252627;
                        if (!observed(trace) || got != (available && gate ? reply : 0))
                            return 25;
                    }
                }
            }
        }
    }
    return tested == 795 ? 0 : 26;
}
}
