#include "rules.hpp"

// Expected operands come from separate bounded walks of each Steam body.
// Doubles compare predicate identities and never evaluate card behavior.
namespace
{
using namespace steam_rules;
steam_callbacks::EffectState context{};
steam_callbacks::Effect effect{};
SelectionRow row{};
unsigned side;
int input;
int reply;
unsigned calls;
unsigned actualZone;
int actualVariant;
int actualKey;
unsigned actualMask;
unsigned actualMode;
CandidateTest actualPredicate;
bool valid;
bool hasKey;
bool twoWords;

int unexpected(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return -1;
}

int record(unsigned zone, unsigned player, int id, int slot, int variant,
           CandidateTest test, int* key, unsigned mask, unsigned mode)
{
    ++calls;
    actualZone = zone;
    actualVariant = variant;
    actualPredicate = test;
    actualMask = mask;
    actualMode = mode;
    hasKey = key != nullptr;
    valid = valid && player == side && id == row.cardID && (zone != 13 || slot == input);
    if (key)
    {
        actualKey = *key;
        if (twoWords)
            valid = valid && key[1] == 0;
        *key = 1021;
    }
    return reply;
}
}

namespace steam_callbacks
{
EffectState* effectState = &context;

extern "C" int checkHandSlot(unsigned player, int id, int slot, int variant,
                             CandidateTest test, int* key, unsigned mask, unsigned mode) noexcept
{
    return record(13, player, id, slot, variant, test, key, mask, mode);
}

extern "C" int scanDeck(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(15, player, id, 0, variant, test, key, mask, mode);
}

extern "C" int scanGraveyard(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(16, player, id, 0, variant, test, key, mask, mode);
}
}

namespace steam_rules
{

extern "C" int scanExtraDeck(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(14, player, id, 0, variant, test, key, mask, mode);
}

extern "C" int scanBanished(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(17, player, id, 0, variant, test, key, mask, mode);
}

extern "C" int deckPermissionRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 1;
}

extern "C" int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 2;
}

extern "C" int filterBanishedRule12163(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 3;
}

extern "C" int filterBanishedRule12590(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 4;
}

extern "C" int filterBanishedRule16514(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 5;
}

extern "C" int filterBanishedRule18221(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 6;
}

extern "C" int filterBanishedRule19921(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 7;
}

extern "C" int filterBanishedRule20290(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 8;
}

extern "C" int filterDeckRow10953(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 9;
}

extern "C" int filterDeckRow7618(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 10;
}

extern "C" int filterDeckRule10699(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 11;
}

extern "C" int filterDeckRule10699Alternate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 12;
}

extern "C" int filterDeckRule10798(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 13;
}

extern "C" int filterDeckRule11549(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 14;
}

extern "C" int filterDeckRule12563(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 15;
}

extern "C" int filterDeckRule12622(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 16;
}

extern "C" int filterDeckRule13534(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 17;
}

extern "C" int filterDeckRule13782(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 18;
}

extern "C" int filterDeckRule14206(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 19;
}

extern "C" int filterDeckRule15023(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 20;
}

extern "C" int filterDeckRule16301(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 21;
}

extern "C" int filterDeckRule17757(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 22;
}

extern "C" int filterDeckRule18431(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 23;
}

extern "C" int filterDeckRule19362(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 24;
}

extern "C" int filterDeckRule20289(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 25;
}

extern "C" int filterDeckRule20597(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 26;
}

extern "C" int filterDeckRule23146(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 27;
}

extern "C" int filterDeckRule7107(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 28;
}

extern "C" int filterDeckRule7282(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 29;
}

extern "C" int filterDeckRule7506(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 30;
}

extern "C" int filterExtraDeckRule10292(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 31;
}

extern "C" int filterExtraDeckRule10405(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 32;
}

extern "C" int filterExtraDeckRule11107(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 33;
}

extern "C" int filterExtraDeckRule11188(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 34;
}

extern "C" int filterExtraDeckRule11410(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 35;
}

extern "C" int filterExtraDeckRule11549(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 36;
}

extern "C" int filterExtraDeckRule11683(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 37;
}

extern "C" int filterExtraDeckRule11841(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 38;
}

extern "C" int filterExtraDeckRule11843(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 39;
}

extern "C" int filterExtraDeckRule11885(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 40;
}

extern "C" int filterExtraDeckRule11892(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 41;
}

extern "C" int filterExtraDeckRule12088(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 42;
}

extern "C" int filterExtraDeckRule12715(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 43;
}

extern "C" int filterExtraDeckRule12939(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 44;
}

extern "C" int filterExtraDeckRule13432(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 45;
}

extern "C" int filterExtraDeckRule13625(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 46;
}

extern "C" int filterExtraDeckRule13851(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 47;
}

extern "C" int filterExtraDeckRule13991(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 48;
}

extern "C" int filterExtraDeckRule14124(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 49;
}

extern "C" int filterExtraDeckRule14679(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 50;
}

extern "C" int filterExtraDeckRule15286(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 51;
}

extern "C" int filterExtraDeckRule16095(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 52;
}

extern "C" int filterExtraDeckRule16237(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 53;
}

extern "C" int filterExtraDeckRule16256(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 54;
}

extern "C" int filterExtraDeckRule17105(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 55;
}

extern "C" int filterExtraDeckRule17428(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 56;
}

extern "C" int filterExtraDeckRule17469(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 57;
}

extern "C" int filterExtraDeckRule18668(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 58;
}

extern "C" int filterExtraDeckRule18675(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 59;
}

extern "C" int filterExtraDeckRule22566(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 60;
}

extern "C" int filterExtraDeckRule22929(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 61;
}

extern "C" int filterExtraDeckRule23526(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 62;
}

extern "C" int filterExtraDeckRule6901(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 63;
}

extern "C" int filterExtraDeckRule9066(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 64;
}

extern "C" int filterExtraDeckRule9118(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 65;
}

extern "C" int filterGraveyardRow11203(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 66;
}

extern "C" int filterGraveyardRow11287(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 67;
}

extern "C" int filterGraveyardRow15312Mode0(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 68;
}

extern "C" int filterGraveyardRow3797(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 69;
}

extern "C" int filterGraveyardRule10234(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 70;
}

extern "C" int filterGraveyardRule10440(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 71;
}

extern "C" int filterGraveyardRule10455(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 72;
}

extern "C" int filterGraveyardRule10455Alternate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 73;
}

extern "C" int filterGraveyardRule11610(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 74;
}

extern "C" int filterGraveyardRule11743(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 75;
}

extern "C" int filterGraveyardRule11915(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 76;
}

extern "C" int filterGraveyardRule12223(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 77;
}

extern "C" int filterGraveyardRule12804(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 78;
}

extern "C" int filterGraveyardRule12894(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 79;
}

extern "C" int filterGraveyardRule13170(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 80;
}

extern "C" int filterGraveyardRule13490(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 81;
}

extern "C" int filterGraveyardRule13571(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 82;
}

extern "C" int filterGraveyardRule14023(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 83;
}

extern "C" int filterGraveyardRule14286(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 84;
}

extern "C" int filterGraveyardRule14316(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 85;
}

extern "C" int filterGraveyardRule14775(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 86;
}

extern "C" int filterGraveyardRule14992(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 87;
}

extern "C" int filterGraveyardRule15612(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 88;
}

extern "C" int filterGraveyardRule15860(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 89;
}

extern "C" int filterGraveyardRule15973(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 90;
}

extern "C" int filterGraveyardRule16037(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 91;
}

extern "C" int filterGraveyardRule16221(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 92;
}

extern "C" int filterGraveyardRule16226(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 93;
}

extern "C" int filterGraveyardRule16264(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 94;
}

extern "C" int filterGraveyardRule16329(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 95;
}

extern "C" int filterGraveyardRule16329Alternate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 96;
}

extern "C" int filterGraveyardRule16427(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 97;
}

extern "C" int filterGraveyardRule17955(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 98;
}

extern "C" int filterGraveyardRule18201(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 99;
}

extern "C" int filterGraveyardRule18375(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 100;
}

extern "C" int filterGraveyardRule18375Alternate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 101;
}

extern "C" int filterGraveyardRule18511(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 102;
}

extern "C" int filterGraveyardRule18532(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 103;
}

extern "C" int filterGraveyardRule18619(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 104;
}

extern "C" int filterGraveyardRule18954(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 105;
}

extern "C" int filterGraveyardRule20535(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 106;
}

extern "C" int filterGraveyardRule20784(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 107;
}

extern "C" int filterGraveyardRule22075(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 108;
}

extern "C" int filterGraveyardRule3689(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 109;
}

extern "C" int filterGraveyardRule7555(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 110;
}

extern "C" int filterGraveyardRule8527(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 111;
}

extern "C" int filterGraveyardRule9448(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 112;
}

extern "C" int filterGraveyardRule9583(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 113;
}

extern "C" int filterHandRule10576(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 114;
}

extern "C" int filterHandRule11091(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 115;
}

extern "C" int filterHandRule11885(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 116;
}

extern "C" int filterHandRule12622(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 117;
}

extern "C" int filterHandRule12757(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 118;
}

extern "C" int filterHandRule13478(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 119;
}

extern "C" int filterHandRule13782(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 120;
}

extern "C" int filterHandRule14641(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 121;
}

extern "C" int filterHandRule14678(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 122;
}

extern "C" int filterHandRule15023(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 123;
}

extern "C" int filterHandRule15309(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 124;
}

extern "C" int filterHandRule15497(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 125;
}

extern "C" int filterHandRule15768(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 126;
}

extern "C" int filterHandRule15853(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 127;
}

extern "C" int filterHandRule15973(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 128;
}

extern "C" int filterHandRule16397(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 129;
}

extern "C" int filterHandRule16477(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 130;
}

extern "C" int filterHandRule16477Alternate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 131;
}

extern "C" int filterHandRule16999(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 132;
}

extern "C" int filterHandRule17434(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 133;
}

extern "C" int filterHandRule18207(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 134;
}

extern "C" int filterHandRule18813(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 135;
}

extern "C" int filterHandRule19157(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 136;
}

extern "C" int filterHandRule19192(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 137;
}

extern "C" int filterHandRule20321(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 138;
}

extern "C" int filterHandRule21798(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 139;
}

extern "C" int filterHandRule22072(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 140;
}

extern "C" int filterHandRule6347(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 141;
}

extern "C" int filterRouteRow10568(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 142;
}

extern "C" int filterRouteRow7449(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 143;
}

extern "C" int matchesLevelMask(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 144;
}

extern "C" int matchesPropertyMask(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 145;
}
}

namespace
{
void prepare(unsigned index, unsigned short id, bool live)
{
    static constexpr int values[] = {0, 1, -1, 65535, 305419896, 6, 7, 12, 13, 805306610, 458769, 65536, 1537, 1800, (-2147483647 - 1), 31, 32, 790527, 917503, 512, 2311424, 301858816, 128, 255, -40959, 2, 8388609, 131138, 1, 0};
    static constexpr short variants[] = {-32768, -1, 0, 32767, 321};
    static constexpr short parameters[] = {-1, -32768, -2, 0, 7, 32767};
    static constexpr unsigned masks[] = {0, 0x11006000u, ~0u, 0x80808080u, 15, 0x51230060u};
    static constexpr int answers[] = {-7, 0, 1, 9};
    static constexpr unsigned short choices[] = {0, 1, 6, 12, 13, 65535};
    side = index % 2;
    input = values[index];
    reply = answers[index % 4];
    row.cardID = id;
    row.variant = variants[index % 5];
    row.parameter = parameters[index % 6];
    row.mask = masks[index % 6];
    row.predicate = index % 3 ? unexpected : nullptr;
    context.activeEffect = live ? &effect : nullptr;
    effect.unknown[7] = static_cast<unsigned short>(index * 741);
    effect.unknown[14] = static_cast<unsigned short>(index * 741 + 27);
    effect.choice = choices[index % 6];
    effect.extra[0] = index % 3 ? 65534 : 0;
    effect.extra[1] = static_cast<unsigned short>(index * 741 + 108);
    effect.eventData = 0x12345678u + index;
    valid = true;
    calls = 0;
}

bool observed(unsigned zone, int variant, CandidateTest test, unsigned mask, unsigned mode)
{
    return valid && calls == 1 && actualZone == zone && actualVariant == variant &&
           actualMask == mask && actualMode == mode && actualPredicate == test;
}

bool unkeyed(unsigned zone, int variant, CandidateTest test, unsigned mask, unsigned mode)
{
    return !hasKey && observed(zone, variant, test, mask, mode);
}

bool keyed(unsigned zone, int variant, CandidateTest test, unsigned mask, unsigned mode, int key)
{
    return hasKey && actualKey == key && observed(zone, variant, test, mask, mode);
}

bool testApplyGraveyardRule8527()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule8527, 0x0u, 0x1000u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule8527, 0x11006000u, 0x1000u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule8527, 0xffffffffu, 0x1000u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule8527, 0x80808080u, 0x1000u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule8527, 0xfu, 0x1000u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule8527, 0x51230060u, 0x1000u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule8527, 0x11006000u, 0x1000u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule8527, 0xffffffffu, 0x1000u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule8527, 0x51230060u, 0x1000u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule8527, 0x80808080u, 0x1000u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule8527, 0xfu, 0x1000u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule8527(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule8527, 0x0u, 0x1000u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule9583()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule9583, 0x0u, 0x1000u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule9583, 0x11006000u, 0x1000u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule9583, 0xffffffffu, 0x1000u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule9583, 0x80808080u, 0x1000u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule9583, 0xfu, 0x1000u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule9583, 0x51230060u, 0x1000u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule9583, 0x11006000u, 0x1000u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule9583, 0xffffffffu, 0x1000u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule9583, 0x51230060u, 0x1000u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule9583, 0x80808080u, 0x1000u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule9583, 0xfu, 0x1000u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule9583(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule9583, 0x0u, 0x1000u, -1))
        return false;
    return true;
}

bool testApplyDeckRule9907()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, -32768, filterGraveyardRow11287, 0x0u, 0x0u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, -1, filterGraveyardRow11287, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, 0, filterGraveyardRow11287, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, 32767, filterGraveyardRow11287, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, 321, filterGraveyardRow11287, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, -32768, filterGraveyardRow11287, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, 0, filterGraveyardRow11287, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, 32767, filterGraveyardRow11287, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, -1, filterGraveyardRow11287, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, -32768, filterGraveyardRow11287, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, -1, filterGraveyardRow11287, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule9907(&row, side, input) != reply ||
        !keyed(15, 321, filterGraveyardRow11287, 0x0u, 0x0u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule10440()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10440, 0x0u, 0x1000u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10440, 0x11006000u, 0x1000u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10440, 0xffffffffu, 0x1000u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10440, 0x80808080u, 0x1000u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10440, 0xfu, 0x1000u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10440, 0x51230060u, 0x1000u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10440, 0x11006000u, 0x1000u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10440, 0xffffffffu, 0x1000u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10440, 0x51230060u, 0x1000u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10440, 0x80808080u, 0x1000u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10440, 0xfu, 0x1000u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule10440(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10440, 0x0u, 0x1000u, -1))
        return false;
    return true;
}

bool testApplyExtraDeckRule11549()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11549, 0x0u, 0x0u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11549, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11549, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11549, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11549, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11549, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11549, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11549, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11549, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11549, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11549, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11549(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11549, 0x0u, 0x0u, -1))
        return false;
    return true;
}

bool testApplyDeckRule11549()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule11549, 0x0u, 0x0u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule11549, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule11549, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule11549, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule11549, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule11549, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule11549, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule11549, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule11549, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule11549, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule11549, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule11549(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule11549, 0x0u, 0x0u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule11915()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule11915, 0x0u, 0x60u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule11915, 0x11006000u, 0x60u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule11915, 0xffffffffu, 0x60u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule11915, 0x80808080u, 0x60u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule11915, 0xfu, 0x60u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule11915, 0x51230060u, 0x60u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule11915, 0x11006000u, 0x60u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule11915, 0xffffffffu, 0x60u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule11915, 0x51230060u, 0x60u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule11915, 0x80808080u, 0x60u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule11915, 0xfu, 0x60u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule11915(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule11915, 0x0u, 0x60u, -1))
        return false;
    return true;
}

bool testApplyDeckRule12563()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule12563, 0x0u, 0x204u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule12563, 0x11006000u, 0x204u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule12563, 0xffffffffu, 0x204u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule12563, 0x80808080u, 0x204u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule12563, 0xfu, 0x204u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule12563, 0x51230060u, 0x204u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule12563, 0x11006000u, 0x204u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule12563, 0xffffffffu, 0x204u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule12563, 0x51230060u, 0x204u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule12563, 0x80808080u, 0x204u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule12563, 0xfu, 0x204u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule12563(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule12563, 0x0u, 0x204u, -1))
        return false;
    return true;
}

bool testApplyBanishedRule12590()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, -32768, filterBanishedRule12590, 0x0u, 0x44u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, -1, filterBanishedRule12590, 0x11006000u, 0x44u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, 0, filterBanishedRule12590, 0xffffffffu, 0x44u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, 32767, filterBanishedRule12590, 0x80808080u, 0x44u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, 321, filterBanishedRule12590, 0xfu, 0x44u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, -32768, filterBanishedRule12590, 0x51230060u, 0x44u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, 0, filterBanishedRule12590, 0x11006000u, 0x44u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, 32767, filterBanishedRule12590, 0xffffffffu, 0x44u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, -1, filterBanishedRule12590, 0x51230060u, 0x44u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, -32768, filterBanishedRule12590, 0x80808080u, 0x44u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, -1, filterBanishedRule12590, 0xfu, 0x44u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule12590(&row, side, input) != reply ||
        !keyed(17, 321, filterBanishedRule12590, 0x0u, 0x44u, -1))
        return false;
    return true;
}

bool testApplyExtraDeckRule13851()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13851, 0x0u, 0x2u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13851, 0x11006000u, 0x2u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13851, 0xffffffffu, 0x2u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13851, 0x80808080u, 0x2u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13851, 0xfu, 0x2u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13851, 0x51230060u, 0x2u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13851, 0x11006000u, 0x2u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13851, 0xffffffffu, 0x2u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13851, 0x51230060u, 0x2u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13851, 0x80808080u, 0x2u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13851, 0xfu, 0x2u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule13851(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13851, 0x0u, 0x2u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule14023()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14023, 0x0u, 0x8u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14023, 0x11006000u, 0x8u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14023, 0xffffffffu, 0x8u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14023, 0x80808080u, 0x8u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14023, 0xfu, 0x8u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14023, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14023, 0x11006000u, 0x8u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14023, 0xffffffffu, 0x8u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14023, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14023, 0x80808080u, 0x8u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14023, 0xfu, 0x8u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule14023(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14023, 0x0u, 0x8u, -1))
        return false;
    return true;
}

bool testApplyDeckRule15473()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, -32768, filterGraveyardRule11915, 0x0u, 0x200u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, -1, filterGraveyardRule11915, 0x11006000u, 0x200u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, 0, filterGraveyardRule11915, 0xffffffffu, 0x200u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, 32767, filterGraveyardRule11915, 0x80808080u, 0x200u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, 321, filterGraveyardRule11915, 0xfu, 0x200u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, -32768, filterGraveyardRule11915, 0x51230060u, 0x200u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, 0, filterGraveyardRule11915, 0x11006000u, 0x200u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, 32767, filterGraveyardRule11915, 0xffffffffu, 0x200u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, -1, filterGraveyardRule11915, 0x51230060u, 0x200u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, -32768, filterGraveyardRule11915, 0x80808080u, 0x200u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, -1, filterGraveyardRule11915, 0xfu, 0x200u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule15473(&row, side, input) != reply ||
        !keyed(15, 321, filterGraveyardRule11915, 0x0u, 0x200u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule15860()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15860, 0x0u, 0x8u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15860, 0x11006000u, 0x8u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15860, 0xffffffffu, 0x8u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15860, 0x80808080u, 0x8u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15860, 0xfu, 0x8u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15860, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15860, 0x11006000u, 0x8u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15860, 0xffffffffu, 0x8u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15860, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15860, 0x80808080u, 0x8u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15860, 0xfu, 0x8u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule15860(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15860, 0x0u, 0x8u, -1))
        return false;
    return true;
}

bool testApplyExtraDeckRule16095()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16095, 0x0u, 0x42u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule16095, 0x11006000u, 0x42u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule16095, 0xffffffffu, 0x42u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule16095, 0x80808080u, 0x42u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule16095, 0xfu, 0x42u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16095, 0x51230060u, 0x42u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule16095, 0x11006000u, 0x42u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule16095, 0xffffffffu, 0x42u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule16095, 0x51230060u, 0x42u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16095, 0x80808080u, 0x42u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule16095, 0xfu, 0x42u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule16095(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule16095, 0x0u, 0x42u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule18201()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule18201, 0x0u, 0x1u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule18201, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule18201, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule18201, 0x80808080u, 0x1u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule18201, 0xfu, 0x1u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule18201, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule18201, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule18201, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule18201, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule18201, 0x80808080u, 0x1u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule18201, 0xfu, 0x1u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule18201(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule18201, 0x0u, 0x1u, -1))
        return false;
    return true;
}

bool testApplyExtraDeckRule9066()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule9066, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule9066, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule9066, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule9066, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule9066, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule9066, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule9066, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule9066, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule9066, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule9066, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule9066, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule9066(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule9066, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule10292()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10292, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10292, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule10292, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule10292, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule10292, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10292, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule10292, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule10292, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10292, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10292, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10292, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule10292(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule10292, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule11188()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11188, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11188, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11188, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11188, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11188, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11188, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11188, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11188, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11188, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11188, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11188, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11188(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11188, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule12088()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12088, 0x0u, 0x2u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12088, 0x11006000u, 0x2u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule12088, 0xffffffffu, 0x2u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule12088, 0x80808080u, 0x2u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule12088, 0xfu, 0x2u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12088, 0x51230060u, 0x2u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule12088, 0x11006000u, 0x2u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule12088, 0xffffffffu, 0x2u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12088, 0x51230060u, 0x2u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12088, 0x80808080u, 0x2u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12088, 0xfu, 0x2u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule12088(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule12088, 0x0u, 0x2u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule12715()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12715, 0x0u, 0x80u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12715, 0x11006000u, 0x80u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule12715, 0xffffffffu, 0x80u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule12715, 0x80808080u, 0x80u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule12715, 0xfu, 0x80u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12715, 0x51230060u, 0x80u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule12715, 0x11006000u, 0x80u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule12715, 0xffffffffu, 0x80u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12715, 0x51230060u, 0x80u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12715, 0x80808080u, 0x80u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12715, 0xfu, 0x80u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule12715(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule12715, 0x0u, 0x80u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule13432()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13432, 0x0u, 0x80u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13432, 0x11006000u, 0x80u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13432, 0xffffffffu, 0x80u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13432, 0x80808080u, 0x80u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13432, 0xfu, 0x80u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13432, 0x51230060u, 0x80u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13432, 0x11006000u, 0x80u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13432, 0xffffffffu, 0x80u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13432, 0x51230060u, 0x80u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13432, 0x80808080u, 0x80u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13432, 0xfu, 0x80u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule13432(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13432, 0x0u, 0x80u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule13625()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13625, 0x0u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13625, 0x11006000u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13625, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13625, 0x80808080u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13625, 0xfu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13625, 0x51230060u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13625, 0x11006000u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13625, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13625, 0x51230060u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13625, 0x80808080u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13625, 0xfu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule13625(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13625, 0x0u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule13864()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, -32768, filterGraveyardRow15312Mode0, 0x0u, 0x42u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, -1, filterGraveyardRow15312Mode0, 0x11006000u, 0x42u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, 0, filterGraveyardRow15312Mode0, 0xffffffffu, 0x42u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, 32767, filterGraveyardRow15312Mode0, 0x80808080u, 0x42u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, 321, filterGraveyardRow15312Mode0, 0xfu, 0x42u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, -32768, filterGraveyardRow15312Mode0, 0x51230060u, 0x42u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, 0, filterGraveyardRow15312Mode0, 0x11006000u, 0x42u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, 32767, filterGraveyardRow15312Mode0, 0xffffffffu, 0x42u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, -1, filterGraveyardRow15312Mode0, 0x51230060u, 0x42u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, -32768, filterGraveyardRow15312Mode0, 0x80808080u, 0x42u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, -1, filterGraveyardRow15312Mode0, 0xfu, 0x42u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule13864(&row, side, input) != reply ||
        !keyed(14, 321, filterGraveyardRow15312Mode0, 0x0u, 0x42u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule14679()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule14679, 0x0u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule14679, 0x11006000u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule14679, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule14679, 0x80808080u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule14679, 0xfu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule14679, 0x51230060u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule14679, 0x11006000u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule14679, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule14679, 0x51230060u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule14679, 0x80808080u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule14679, 0xfu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule14679(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule14679, 0x0u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule15286()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule15286, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule15286, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule15286, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule15286, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule15286, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule15286, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule15286, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule15286, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule15286, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule15286, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule15286, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule15286(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule15286, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyBanishedRule18221()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, -32768, filterBanishedRule18221, 0x0u, 0x40u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, -1, filterBanishedRule18221, 0x11006000u, 0x40u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, 0, filterBanishedRule18221, 0xffffffffu, 0x40u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, 32767, filterBanishedRule18221, 0x80808080u, 0x40u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, 321, filterBanishedRule18221, 0xfu, 0x40u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, -32768, filterBanishedRule18221, 0x51230060u, 0x40u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, 0, filterBanishedRule18221, 0x11006000u, 0x40u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, 32767, filterBanishedRule18221, 0xffffffffu, 0x40u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, -1, filterBanishedRule18221, 0x51230060u, 0x40u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, -32768, filterBanishedRule18221, 0x80808080u, 0x40u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, -1, filterBanishedRule18221, 0xfu, 0x40u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule18221(&row, side, input) != reply ||
        !keyed(17, 321, filterBanishedRule18221, 0x0u, 0x40u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule22929()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule22929, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule22929, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule22929, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule22929, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule22929, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule22929, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule22929, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule22929, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule22929, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule22929, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule22929, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule22929(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule22929, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule23526()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule23526, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule23526, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule23526, 0xffffffffu, 0x8u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule23526, 0x80808080u, 0x8u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule23526, 0xfu, 0x8u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule23526, 0x51230060u, 0x8u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule23526, 0x11006000u, 0x8u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule23526, 0xffffffffu, 0x8u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule23526, 0x51230060u, 0x8u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule23526, 0x80808080u, 0x8u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule23526, 0xfu, 0x8u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule23526(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule23526, 0x0u, 0x8u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule3753()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x0u, 0x1u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, nullptr, 0x80808080u, 0x1u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, unexpected, 0xfu, 0x1u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, unexpected, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, unexpected, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x80808080u, 0x1u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0xfu, 0x1u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule3753(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, nullptr, 0x0u, 0x1u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule4923()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x0u, 0x20u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x11006000u, 0x20u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0xffffffffu, 0x20u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, nullptr, 0x80808080u, 0x20u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, unexpected, 0xfu, 0x20u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, unexpected, 0x51230060u, 0x20u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0x11006000u, 0x20u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, unexpected, 0xffffffffu, 0x20u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x51230060u, 0x20u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x80808080u, 0x20u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0xfu, 0x20u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule4923(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, nullptr, 0x0u, 0x20u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule4965()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x0u, 0x10u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x11006000u, 0x10u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0xffffffffu, 0x10u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, nullptr, 0x80808080u, 0x10u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, unexpected, 0xfu, 0x10u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, unexpected, 0x51230060u, 0x10u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0x11006000u, 0x10u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, unexpected, 0xffffffffu, 0x10u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x51230060u, 0x10u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x80808080u, 0x10u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0xfu, 0x10u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule4965(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, nullptr, 0x0u, 0x10u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule5606()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x0u, 0x9u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x11006000u, 0x9u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0xffffffffu, 0x9u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, nullptr, 0x80808080u, 0x9u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, unexpected, 0xfu, 0x9u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, unexpected, 0x51230060u, 0x9u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0x11006000u, 0x9u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, unexpected, 0xffffffffu, 0x9u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x51230060u, 0x9u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x80808080u, 0x9u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0xfu, 0x9u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule5606(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, nullptr, 0x0u, 0x9u, 24577))
        return false;
    return true;
}

bool testApplyBanishedRule5846()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, nullptr, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, unexpected, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, unexpected, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, nullptr, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, unexpected, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, unexpected, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, unexpected, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, unexpected, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, unexpected, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, nullptr, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, unexpected, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule5846(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, nullptr, 0x0u, 0x0u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule6644()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x0u, 0x41u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x11006000u, 0x41u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0xffffffffu, 0x41u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, nullptr, 0x80808080u, 0x41u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, unexpected, 0xfu, 0x41u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, unexpected, 0x51230060u, 0x41u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0x11006000u, 0x41u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, unexpected, 0xffffffffu, 0x41u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x51230060u, 0x41u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x80808080u, 0x41u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0xfu, 0x41u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule6644(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, nullptr, 0x0u, 0x41u, 24577))
        return false;
    return true;
}

bool testApplyExtraDeckRule8576()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, nullptr, 0x0u, 0x1u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, unexpected, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, unexpected, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, nullptr, 0x80808080u, 0x1u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, unexpected, 0xfu, 0x1u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, unexpected, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, unexpected, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, unexpected, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, unexpected, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, nullptr, 0x80808080u, 0x1u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, unexpected, 0xfu, 0x1u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule8576(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, nullptr, 0x0u, 0x1u, 24577))
        return false;
    return true;
}

bool testApplyExtraDeckRule9093()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, nullptr, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, unexpected, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, unexpected, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, nullptr, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, unexpected, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, unexpected, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, unexpected, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, unexpected, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, unexpected, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, nullptr, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, unexpected, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule9093(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, nullptr, 0x0u, 0x0u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule21667()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x0u, 0x4000u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x11006000u, 0x4000u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0xffffffffu, 0x4000u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, nullptr, 0x80808080u, 0x4000u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, unexpected, 0xfu, 0x4000u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, unexpected, 0x51230060u, 0x4000u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, unexpected, 0x11006000u, 0x4000u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, unexpected, 0xffffffffu, 0x4000u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0x51230060u, 0x4000u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, nullptr, 0x80808080u, 0x4000u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, unexpected, 0xfu, 0x4000u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule21667(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, nullptr, 0x0u, 0x4000u, 24577))
        return false;
    return true;
}

bool testApplyHandRule6347()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule6347, 0x0u, 0x1u))
        return false;
    prepare(1, 3522, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule6347, 0x11006000u, 0x1u))
        return false;
    prepare(2, 7029, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule6347, 0xffffffffu, 0x1u))
        return false;
    prepare(3, 65535, false);
    applyHandRule6347(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule6347, 0xfu, 0x1u))
        return false;
    prepare(5, 7029, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule6347, 0x51230060u, 0x1u))
        return false;
    prepare(7, 3522, false);
    applyHandRule6347(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule6347, 0xffffffffu, 0x1u))
        return false;
    prepare(11, 7029, false);
    applyHandRule6347(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule6347(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule6347, 0xfu, 0x1u))
        return false;
    prepare(17, 7029, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule6347, 0x51230060u, 0x1u))
        return false;
    prepare(24, 65535, true);
    applyHandRule6347(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule6347, 0x0u, 0x1u))
        return false;
    return true;
}

bool testApplyHandRule13782()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule13782, 0x0u, 0x40u))
        return false;
    prepare(1, 3522, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule13782, 0x11006000u, 0x40u))
        return false;
    prepare(2, 7029, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule13782, 0xffffffffu, 0x40u))
        return false;
    prepare(3, 65535, false);
    applyHandRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule13782, 0xfu, 0x40u))
        return false;
    prepare(5, 7029, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule13782, 0x51230060u, 0x40u))
        return false;
    prepare(7, 3522, false);
    applyHandRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule13782, 0xffffffffu, 0x40u))
        return false;
    prepare(11, 7029, false);
    applyHandRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule13782, 0xfu, 0x40u))
        return false;
    prepare(17, 7029, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule13782, 0x51230060u, 0x40u))
        return false;
    prepare(24, 65535, true);
    applyHandRule13782(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule13782, 0x0u, 0x40u))
        return false;
    return true;
}

bool testApplyHandRule15309()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule15309, 0x0u, 0x1u))
        return false;
    prepare(1, 3522, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule15309, 0x11006000u, 0x1u))
        return false;
    prepare(2, 7029, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule15309, 0xffffffffu, 0x1u))
        return false;
    prepare(3, 65535, false);
    applyHandRule15309(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule15309, 0xfu, 0x1u))
        return false;
    prepare(5, 7029, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule15309, 0x51230060u, 0x1u))
        return false;
    prepare(7, 3522, false);
    applyHandRule15309(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule15309, 0xffffffffu, 0x1u))
        return false;
    prepare(11, 7029, false);
    applyHandRule15309(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule15309(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule15309, 0xfu, 0x1u))
        return false;
    prepare(17, 7029, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule15309, 0x51230060u, 0x1u))
        return false;
    prepare(24, 65535, true);
    applyHandRule15309(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule15309, 0x0u, 0x1u))
        return false;
    return true;
}

bool testApplyHandRule16397()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16397, 0x0u, 0x200u))
        return false;
    prepare(1, 3522, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16397, 0x11006000u, 0x200u))
        return false;
    prepare(2, 7029, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16397, 0xffffffffu, 0x200u))
        return false;
    prepare(3, 65535, false);
    applyHandRule16397(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16397, 0xfu, 0x200u))
        return false;
    prepare(5, 7029, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16397, 0x51230060u, 0x200u))
        return false;
    prepare(7, 3522, false);
    applyHandRule16397(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule16397, 0xffffffffu, 0x200u))
        return false;
    prepare(11, 7029, false);
    applyHandRule16397(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule16397(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16397, 0xfu, 0x200u))
        return false;
    prepare(17, 7029, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16397, 0x51230060u, 0x200u))
        return false;
    prepare(24, 65535, true);
    applyHandRule16397(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16397, 0x0u, 0x200u))
        return false;
    return true;
}

bool testApplyHandRule16477()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16477, 0x0u, 0x1u))
        return false;
    prepare(1, 3522, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16477, 0x11006000u, 0x1u))
        return false;
    prepare(2, 7029, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16477, 0xffffffffu, 0x1u))
        return false;
    prepare(3, 65535, false);
    applyHandRule16477(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16477, 0xfu, 0x1u))
        return false;
    prepare(5, 7029, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16477, 0x51230060u, 0x1u))
        return false;
    prepare(7, 3522, false);
    applyHandRule16477(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule16477, 0xffffffffu, 0x1u))
        return false;
    prepare(11, 7029, false);
    applyHandRule16477(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule16477(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16477, 0xfu, 0x1u))
        return false;
    prepare(17, 7029, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16477, 0x51230060u, 0x1u))
        return false;
    prepare(24, 65535, true);
    applyHandRule16477(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16477, 0x0u, 0x1u))
        return false;
    return true;
}

bool testApplyHandRule16999()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16999, 0x0u, 0x1u))
        return false;
    prepare(1, 3522, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16999, 0x11006000u, 0x1u))
        return false;
    prepare(2, 7029, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16999, 0xffffffffu, 0x1u))
        return false;
    prepare(3, 65535, false);
    applyHandRule16999(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16999, 0xfu, 0x1u))
        return false;
    prepare(5, 7029, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16999, 0x51230060u, 0x1u))
        return false;
    prepare(7, 3522, false);
    applyHandRule16999(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule16999, 0xffffffffu, 0x1u))
        return false;
    prepare(11, 7029, false);
    applyHandRule16999(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule16999(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16999, 0xfu, 0x1u))
        return false;
    prepare(17, 7029, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16999, 0x51230060u, 0x1u))
        return false;
    prepare(24, 65535, true);
    applyHandRule16999(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16999, 0x0u, 0x1u))
        return false;
    return true;
}

bool testApplyHandRule18207()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule18207, 0x0u, 0x20u))
        return false;
    prepare(1, 3522, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule18207, 0x11006000u, 0x20u))
        return false;
    prepare(2, 7029, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule18207, 0xffffffffu, 0x20u))
        return false;
    prepare(3, 65535, false);
    applyHandRule18207(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule18207, 0xfu, 0x20u))
        return false;
    prepare(5, 7029, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule18207, 0x51230060u, 0x20u))
        return false;
    prepare(7, 3522, false);
    applyHandRule18207(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule18207, 0xffffffffu, 0x20u))
        return false;
    prepare(11, 7029, false);
    applyHandRule18207(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule18207(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule18207, 0xfu, 0x20u))
        return false;
    prepare(17, 7029, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule18207, 0x51230060u, 0x20u))
        return false;
    prepare(24, 65535, true);
    applyHandRule18207(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule18207, 0x0u, 0x20u))
        return false;
    return true;
}

bool testApplyHandRule19157()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule19157, 0x0u, 0x400u))
        return false;
    prepare(1, 3522, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule19157, 0x11006000u, 0x400u))
        return false;
    prepare(2, 7029, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule19157, 0xffffffffu, 0x400u))
        return false;
    prepare(3, 65535, false);
    applyHandRule19157(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule19157, 0xfu, 0x400u))
        return false;
    prepare(5, 7029, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule19157, 0x51230060u, 0x400u))
        return false;
    prepare(7, 3522, false);
    applyHandRule19157(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule19157, 0xffffffffu, 0x400u))
        return false;
    prepare(11, 7029, false);
    applyHandRule19157(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule19157(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule19157, 0xfu, 0x400u))
        return false;
    prepare(17, 7029, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule19157, 0x51230060u, 0x400u))
        return false;
    prepare(24, 65535, true);
    applyHandRule19157(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule19157, 0x0u, 0x400u))
        return false;
    return true;
}

bool testApplyExtraDeckRule6901()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule6901, 0x700u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule6901, 0x11006700u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule6901, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule6901, 0x80808780u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule6901, 0x70fu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule6901, 0x51230760u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule6901, 0x11006700u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule6901, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule6901, 0x51230760u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule6901, 0x80808780u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule6901, 0x70fu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule6901(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule6901, 0x700u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule10405()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10405, 0x900u, 0x2100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10405, 0x11006900u, 0x2100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule10405, 0xffffffffu, 0x2100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule10405, 0x80808980u, 0x2100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule10405, 0x90fu, 0x2100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10405, 0x51230960u, 0x2100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule10405, 0x11006900u, 0x2100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule10405, 0xffffffffu, 0x2100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10405, 0x51230960u, 0x2100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10405, 0x80808980u, 0x2100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10405, 0x90fu, 0x2100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule10405(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule10405, 0x900u, 0x2100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule13985()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10405, 0x900u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10405, 0x11006900u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule10405, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule10405, 0x80808980u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule10405, 0x90fu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10405, 0x51230960u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule10405, 0x11006900u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule10405, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10405, 0x51230960u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule10405, 0x80808980u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule10405, 0x90fu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule13985(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule10405, 0x900u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule11410()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11410, 0x700u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11410, 0x11006700u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11410, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11410, 0x80808780u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11410, 0x70fu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11410, 0x51230760u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11410, 0x11006700u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11410, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11410, 0x51230760u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11410, 0x80808780u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11410, 0x70fu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11410(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11410, 0x700u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule11841()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11841, 0x900u, 0x2100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11841, 0x11006900u, 0x2100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11841, 0xffffffffu, 0x2100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11841, 0x80808980u, 0x2100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11841, 0x90fu, 0x2100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11841, 0x51230960u, 0x2100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11841, 0x11006900u, 0x2100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11841, 0xffffffffu, 0x2100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11841, 0x51230960u, 0x2100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11841, 0x80808980u, 0x2100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11841, 0x90fu, 0x2100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11841(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11841, 0x900u, 0x2100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule13991()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13991, 0x700u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13991, 0x11006700u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13991, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13991, 0x80808780u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13991, 0x70fu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13991, 0x51230760u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule13991, 0x11006700u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13991, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13991, 0x51230760u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13991, 0x80808780u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule13991, 0x70fu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule13991(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule13991, 0x700u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule17105()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule17105, 0x900u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule17105, 0x11006900u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule17105, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule17105, 0x80808980u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule17105, 0x90fu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule17105, 0x51230960u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule17105, 0x11006900u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule17105, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule17105, 0x51230960u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule17105, 0x80808980u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule17105, 0x90fu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule17105(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule17105, 0x900u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule7555()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule7555, 0x0u, 0x1000u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule7555, 0x11006000u, 0x1000u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule7555, 0xffffffffu, 0x1000u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule7555(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule7555, 0xfu, 0x1000u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule7555, 0x51230060u, 0x1000u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule7555(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule7555, 0xffffffffu, 0x1000u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule7555(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule7555(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule7555, 0xfu, 0x1000u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule7555, 0x51230060u, 0x1000u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule7555(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule7555, 0x0u, 0x1000u))
        return false;
    return true;
}

bool testApplyGraveyardRule12894()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule12894, 0x0u, 0x8u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule12894, 0x11006000u, 0x8u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule12894, 0xffffffffu, 0x8u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule12894(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule12894, 0xfu, 0x8u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule12894, 0x51230060u, 0x8u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule12894(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule12894, 0xffffffffu, 0x8u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule12894(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule12894(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule12894, 0xfu, 0x8u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule12894, 0x51230060u, 0x8u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule12894(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule12894, 0x0u, 0x8u))
        return false;
    return true;
}

bool testApplyExtraDeckRule17469()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, -32768, filterExtraDeckRule17469, 0x0u, 0x400u))
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, -1, filterExtraDeckRule17469, 0x11006000u, 0x400u))
        return false;
    prepare(2, 7029, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, 0, filterExtraDeckRule17469, 0xffffffffu, 0x400u))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule17469(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, 321, filterExtraDeckRule17469, 0xfu, 0x400u))
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, -32768, filterExtraDeckRule17469, 0x51230060u, 0x400u))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule17469(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, 32767, filterExtraDeckRule17469, 0xffffffffu, 0x400u))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule17469(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule17469(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, -1, filterExtraDeckRule17469, 0xfu, 0x400u))
        return false;
    prepare(17, 7029, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, 0, filterExtraDeckRule17469, 0x51230060u, 0x400u))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule17469(&row, side, input);
    if (!unkeyed(14, 321, filterExtraDeckRule17469, 0x0u, 0x400u))
        return false;
    return true;
}

bool testApplyDeckRule18431()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule18431, 0x0u, 0x80u))
        return false;
    prepare(1, 3522, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule18431, 0x11006000u, 0x80u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule18431, 0xffffffffu, 0x80u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule18431(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule18431, 0xfu, 0x80u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule18431, 0x51230060u, 0x80u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule18431(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, 32767, filterDeckRule18431, 0xffffffffu, 0x80u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule18431(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule18431(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule18431, 0xfu, 0x80u))
        return false;
    prepare(17, 7029, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule18431, 0x51230060u, 0x80u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule18431(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule18431, 0x0u, 0x80u))
        return false;
    return true;
}

bool testApplyGraveyardRule18619()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule18619, 0x0u, 0x2000u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule18619, 0x11006000u, 0x2000u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule18619, 0xffffffffu, 0x2000u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule18619(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule18619, 0xfu, 0x2000u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule18619, 0x51230060u, 0x2000u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule18619(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule18619, 0xffffffffu, 0x2000u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule18619(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule18619(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule18619, 0xfu, 0x2000u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule18619, 0x51230060u, 0x2000u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule18619(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule18619, 0x0u, 0x2000u))
        return false;
    return true;
}

bool testApplyExtraDeckRule18668()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, -32768, filterExtraDeckRule18668, 0x0u, 0x40u))
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, -1, filterExtraDeckRule18668, 0x11006000u, 0x40u))
        return false;
    prepare(2, 7029, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, 0, filterExtraDeckRule18668, 0xffffffffu, 0x40u))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule18668(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, 321, filterExtraDeckRule18668, 0xfu, 0x40u))
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, -32768, filterExtraDeckRule18668, 0x51230060u, 0x40u))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule18668(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, 32767, filterExtraDeckRule18668, 0xffffffffu, 0x40u))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule18668(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule18668(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, -1, filterExtraDeckRule18668, 0xfu, 0x40u))
        return false;
    prepare(17, 7029, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, 0, filterExtraDeckRule18668, 0x51230060u, 0x40u))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule18668(&row, side, input);
    if (!unkeyed(14, 321, filterExtraDeckRule18668, 0x0u, 0x40u))
        return false;
    return true;
}

bool testApplyGraveyardRule18954()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule18954, 0x0u, 0x2000u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule18954, 0x11006000u, 0x2000u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule18954, 0xffffffffu, 0x2000u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule18954(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule18954, 0xfu, 0x2000u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule18954, 0x51230060u, 0x2000u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule18954(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule18954, 0xffffffffu, 0x2000u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule18954(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule18954(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule18954, 0xfu, 0x2000u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule18954, 0x51230060u, 0x2000u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule18954(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule18954, 0x0u, 0x2000u))
        return false;
    return true;
}

bool testApplyBanishedRule12435()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterGraveyardRow3797, 0x0u, 0x44u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterGraveyardRow3797, 0x11006000u, 0x44u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterGraveyardRow3797, 0xffffffffu, 0x44u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterGraveyardRow3797, 0x80808080u, 0x44u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterGraveyardRow3797, 0xfu, 0x44u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterGraveyardRow3797, 0x51230060u, 0x44u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterGraveyardRow3797, 0x11006000u, 0x44u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterGraveyardRow3797, 0xffffffffu, 0x44u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterGraveyardRow3797, 0x51230060u, 0x44u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterGraveyardRow3797, 0x80808080u, 0x44u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterGraveyardRow3797, 0xfu, 0x44u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule12435(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterGraveyardRow3797, 0x0u, 0x44u, 24577))
        return false;
    return true;
}

bool testApplyBanishedRule12435Alternate()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterGraveyardRow3797, 0x0u, 0x61u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterGraveyardRow3797, 0x11006000u, 0x61u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterGraveyardRow3797, 0xffffffffu, 0x61u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterGraveyardRow3797, 0x80808080u, 0x61u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterGraveyardRow3797, 0xfu, 0x61u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterGraveyardRow3797, 0x51230060u, 0x61u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterGraveyardRow3797, 0x11006000u, 0x61u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterGraveyardRow3797, 0xffffffffu, 0x61u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterGraveyardRow3797, 0x51230060u, 0x61u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterGraveyardRow3797, 0x80808080u, 0x61u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterGraveyardRow3797, 0xfu, 0x61u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule12435Alternate(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterGraveyardRow3797, 0x0u, 0x61u, 24577))
        return false;
    return true;
}

bool testApplyExtraDeckRule16237()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16237, 0x0u, 0x80u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule16237, 0x11006000u, 0x80u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule16237, 0xffffffffu, 0x80u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule16237, 0x80808080u, 0x80u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule16237, 0xfu, 0x80u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16237, 0x51230060u, 0x80u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule16237, 0x11006000u, 0x80u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule16237, 0xffffffffu, 0x80u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule16237, 0x51230060u, 0x80u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16237, 0x80808080u, 0x80u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule16237, 0xfu, 0x80u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule16237(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule16237, 0x0u, 0x80u, 24577))
        return false;
    return true;
}

bool testApplyExtraDeckRule16256()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16256, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule16256, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule16256, 0xffffffffu, 0x0u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule16256, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule16256, 0xfu, 0x0u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16256, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule16256, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule16256, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule16256, 0x51230060u, 0x0u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule16256, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule16256, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule16256(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule16256, 0x0u, 0x0u, 24577))
        return false;
    return true;
}

bool testApplyExtraDeckRule18675()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule18675, 0x0u, 0x1002u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule18675, 0x11006000u, 0x1002u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule18675, 0xffffffffu, 0x1002u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule18675, 0x80808080u, 0x1002u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule18675, 0xfu, 0x1002u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule18675, 0x51230060u, 0x1002u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule18675, 0x11006000u, 0x1002u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule18675, 0xffffffffu, 0x1002u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule18675, 0x51230060u, 0x1002u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule18675, 0x80808080u, 0x1002u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule18675, 0xfu, 0x1002u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule18675(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule18675, 0x0u, 0x1002u, 24577))
        return false;
    return true;
}

bool testApplyBanishedRule19921()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterBanishedRule19921, 0x0u, 0x40u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterBanishedRule19921, 0x11006000u, 0x40u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterBanishedRule19921, 0xffffffffu, 0x40u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterBanishedRule19921, 0x80808080u, 0x40u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterBanishedRule19921, 0xfu, 0x40u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterBanishedRule19921, 0x51230060u, 0x40u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterBanishedRule19921, 0x11006000u, 0x40u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterBanishedRule19921, 0xffffffffu, 0x40u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterBanishedRule19921, 0x51230060u, 0x40u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterBanishedRule19921, 0x80808080u, 0x40u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterBanishedRule19921, 0xfu, 0x40u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule19921(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterBanishedRule19921, 0x0u, 0x40u, 24577))
        return false;
    return true;
}

bool testApplyBanishedRule20290()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterBanishedRule20290, 0x0u, 0x40u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterBanishedRule20290, 0x11006000u, 0x40u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterBanishedRule20290, 0xffffffffu, 0x40u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterBanishedRule20290, 0x80808080u, 0x40u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterBanishedRule20290, 0xfu, 0x40u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterBanishedRule20290, 0x51230060u, 0x40u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 0, filterBanishedRule20290, 0x11006000u, 0x40u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 32767, filterBanishedRule20290, 0xffffffffu, 0x40u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterBanishedRule20290, 0x51230060u, 0x40u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -32768, filterBanishedRule20290, 0x80808080u, 0x40u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, -1, filterBanishedRule20290, 0xfu, 0x40u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule20290(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(17, 321, filterBanishedRule20290, 0x0u, 0x40u, 24577))
        return false;
    return true;
}

bool testApplyDeckRule13782()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule13782, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule13782, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule13782, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule13782, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule13782, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, 32767, filterDeckRule13782, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule13782(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule13782, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule13782, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule13782(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule13782, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyGraveyardRule16226()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule16226, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule16226, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule16226, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule16226(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule16226, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule16226, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule16226(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule16226, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule16226(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule16226(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule16226, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule16226, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule16226(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule16226, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyGraveyardRule16427()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule16427, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule16427, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule16427, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule16427(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule16427, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule16427, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule16427(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule16427, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule16427(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule16427(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule16427, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule16427, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule16427(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule16427, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyDeckRule20289()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule20289, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule20289, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule20289, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule20289(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule20289, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule20289, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule20289(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, 32767, filterDeckRule20289, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule20289(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule20289(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule20289, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule20289, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule20289(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule20289, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyGraveyardRule20535()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule20535, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule20535, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule20535, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule20535(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule20535, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule20535, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule20535(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, 32767, filterGraveyardRule20535, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule20535(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule20535(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule20535, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, 0, filterGraveyardRule20535, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule20535(&row, side, input);
    if (!unkeyed(16, 321, filterGraveyardRule20535, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyDeckRule20597()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule20597, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule20597, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule20597, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule20597(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule20597, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule20597, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule20597(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, 32767, filterDeckRule20597, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule20597(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule20597(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule20597, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule20597, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule20597(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule20597, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyDeckRule23146()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule23146, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule23146, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule23146, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule23146(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule23146, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, -32768, filterDeckRule23146, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule23146(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, 32767, filterDeckRule23146, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule23146(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule23146(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, -1, filterDeckRule23146, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, 0, filterDeckRule23146, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule23146(&row, side, input);
    if (!unkeyed(15, 321, filterDeckRule23146, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyHandRule13853()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, -32768, differentSelectionKey, 0x0u, 0x40u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, -1, differentSelectionKey, 0x11006000u, 0x40u, 741))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, 0, differentSelectionKey, 0xffffffffu, 0x40u, 1482))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, 32767, differentSelectionKey, 0x80808080u, 0x40u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, 321, differentSelectionKey, 0xfu, 0x40u, 2964))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, -32768, differentSelectionKey, 0x51230060u, 0x40u, 3705))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, 0, differentSelectionKey, 0x11006000u, 0x40u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, 32767, differentSelectionKey, 0xffffffffu, 0x40u, 5928))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, -1, differentSelectionKey, 0x51230060u, 0x40u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, -32768, differentSelectionKey, 0x80808080u, 0x40u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, -1, differentSelectionKey, 0xfu, 0x40u, 11856))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule13853(&row, side, input) != reply ||
        !keyed(13, 321, differentSelectionKey, 0x0u, 0x40u, 17784))
        return false;
    return true;
}

bool testApplyHandRule13865()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, -32768, filterDeckRow7618, 0x0u, 0x20u, 27))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, -1, filterDeckRow7618, 0x11006000u, 0x20u, 768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, 0, filterDeckRow7618, 0xffffffffu, 0x20u, 1509))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, 32767, filterDeckRow7618, 0x80808080u, 0x20u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, 321, filterDeckRow7618, 0xfu, 0x20u, 2991))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, -32768, filterDeckRow7618, 0x51230060u, 0x20u, 3732))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, 0, filterDeckRow7618, 0x11006000u, 0x20u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, 32767, filterDeckRow7618, 0xffffffffu, 0x20u, 5955))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, -1, filterDeckRow7618, 0x51230060u, 0x20u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, -32768, filterDeckRow7618, 0x80808080u, 0x20u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, -1, filterDeckRow7618, 0xfu, 0x20u, 11883))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule13865(&row, side, input) != reply ||
        !keyed(13, 321, filterDeckRow7618, 0x0u, 0x20u, 17811))
        return false;
    return true;
}

bool testApplyHandRule14221()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, -32768, filterDeckRow10953, 0x0u, 0x2u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, -1, filterDeckRow10953, 0x11006000u, 0x2u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, 0, filterDeckRow10953, 0xffffffffu, 0x2u, 6))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, 32767, filterDeckRow10953, 0x80808080u, 0x2u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, 321, filterDeckRow10953, 0xfu, 0x2u, 13))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, -32768, filterDeckRow10953, 0x51230060u, 0x2u, 65535))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, 0, filterDeckRow10953, 0x11006000u, 0x2u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, 32767, filterDeckRow10953, 0xffffffffu, 0x2u, 6))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, -1, filterDeckRow10953, 0x51230060u, 0x2u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, -32768, filterDeckRow10953, 0x80808080u, 0x2u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, -1, filterDeckRow10953, 0xfu, 0x2u, 13))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule14221(&row, side, input) != reply ||
        !keyed(13, 321, filterDeckRow10953, 0x0u, 0x2u, 0))
        return false;
    return true;
}

bool testApplyHandRule14641()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule14641, 0x0u, 0x1u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule14641, 0x11006000u, 0x1u, 65534))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule14641, 0xffffffffu, 0x1u, 65534))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule14641, 0x80808080u, 0x1u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule14641, 0xfu, 0x1u, 65534))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule14641, 0x51230060u, 0x1u, 65534))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule14641, 0x11006000u, 0x1u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule14641, 0xffffffffu, 0x1u, 65534))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule14641, 0x51230060u, 0x1u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule14641, 0x80808080u, 0x1u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule14641, 0xfu, 0x1u, 65534))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule14641(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule14641, 0x0u, 0x1u, 0))
        return false;
    return true;
}

bool testApplyHandRule14642()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, -32768, differentSelectionKey, 0x0u, 0x22u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, -1, differentSelectionKey, 0x11006000u, 0x22u, 741))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, 0, differentSelectionKey, 0xffffffffu, 0x22u, 1482))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, 32767, differentSelectionKey, 0x80808080u, 0x22u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, 321, differentSelectionKey, 0xfu, 0x22u, 2964))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, -32768, differentSelectionKey, 0x51230060u, 0x22u, 3705))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, 0, differentSelectionKey, 0x11006000u, 0x22u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, 32767, differentSelectionKey, 0xffffffffu, 0x22u, 5928))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, -1, differentSelectionKey, 0x51230060u, 0x22u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, -32768, differentSelectionKey, 0x80808080u, 0x22u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, -1, differentSelectionKey, 0xfu, 0x22u, 11856))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule14642(&row, side, input) != reply ||
        !keyed(13, 321, differentSelectionKey, 0x0u, 0x22u, 17784))
        return false;
    return true;
}

bool testApplyHandRule21798()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule21798, 0x0u, 0x24u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule21798, 0x11006000u, 0x24u, 741))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule21798, 0xffffffffu, 0x24u, 1482))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule21798, 0x80808080u, 0x24u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule21798, 0xfu, 0x24u, 2964))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule21798, 0x51230060u, 0x24u, 3705))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule21798, 0x11006000u, 0x24u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule21798, 0xffffffffu, 0x24u, 5928))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule21798, 0x51230060u, 0x24u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule21798, 0x80808080u, 0x24u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule21798, 0xfu, 0x24u, 11856))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule21798(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule21798, 0x0u, 0x24u, 17784))
        return false;
    return true;
}

bool testApplyHandRule3731()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, -32768, filterGraveyardRow11287, 0x0u, 0x1u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, -1, filterGraveyardRow11287, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, 0, filterGraveyardRow11287, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, 32767, filterGraveyardRow11287, 0x80808080u, 0x1u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, 321, filterGraveyardRow11287, 0xfu, 0x1u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, -32768, filterGraveyardRow11287, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, 0, filterGraveyardRow11287, 0x11006000u, 0x1u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, 32767, filterGraveyardRow11287, 0xffffffffu, 0x1u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, -1, filterGraveyardRow11287, 0x51230060u, 0x1u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, -32768, filterGraveyardRow11287, 0x80808080u, 0x1u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, -1, filterGraveyardRow11287, 0xfu, 0x1u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule3731(&row, side, input) != reply ||
        !keyed(13, 321, filterGraveyardRow11287, 0x0u, 0x1u, -1))
        return false;
    return true;
}

bool testApplyHandRule11091()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule11091, 0x0u, 0x0u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule11091, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule11091, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule11091, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule11091, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule11091, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule11091, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule11091, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule11091, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule11091, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule11091, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule11091(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule11091, 0x0u, 0x0u, -1))
        return false;
    return true;
}

bool testApplyHandRule12757()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule12757, 0x0u, 0x0u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule12757, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule12757, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule12757, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule12757, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule12757, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule12757, 0x11006000u, 0x0u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule12757, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule12757, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule12757, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule12757, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule12757(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule12757, 0x0u, 0x0u, -1))
        return false;
    return true;
}

bool testApplyHandRule15853()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15853, 0x0u, 0x20u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15853, 0x11006000u, 0x20u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule15853, 0xffffffffu, 0x20u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule15853, 0x80808080u, 0x20u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule15853, 0xfu, 0x20u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15853, 0x51230060u, 0x20u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule15853, 0x11006000u, 0x20u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule15853, 0xffffffffu, 0x20u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15853, 0x51230060u, 0x20u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15853, 0x80808080u, 0x20u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15853, 0xfu, 0x20u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule15853(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule15853, 0x0u, 0x20u, -1))
        return false;
    return true;
}

bool testApplyHandRule20321()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule20321, 0x0u, 0x28u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule20321, 0x11006000u, 0x28u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule20321, 0xffffffffu, 0x28u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule20321, 0x80808080u, 0x28u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule20321, 0xfu, 0x28u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule20321, 0x51230060u, 0x28u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule20321, 0x11006000u, 0x28u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule20321, 0xffffffffu, 0x28u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule20321, 0x51230060u, 0x28u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule20321, 0x80808080u, 0x28u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule20321, 0xfu, 0x28u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule20321(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule20321, 0x0u, 0x28u, -1))
        return false;
    return true;
}

bool testApplyGraveyardRule8449()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, -32768, filterDeckRule12563, 0x0u, 0x1000u, 65535))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, -1, filterDeckRule12563, 0x11006000u, 0x1000u, 65535))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, 0, filterDeckRule12563, 0xffffffffu, 0x1000u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, 32767, filterDeckRule12563, 0x80808080u, 0x1000u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, 321, filterDeckRule12563, 0xfu, 0x1000u, 65535))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, -32768, filterDeckRule12563, 0x51230060u, 0x1000u, 65535))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, 0, filterDeckRule12563, 0x11006000u, 0x1000u, 65535))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, 32767, filterDeckRule12563, 0xffffffffu, 0x1000u, 65535))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, -1, filterDeckRule12563, 0x51230060u, 0x1000u, 65535))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, -32768, filterDeckRule12563, 0x80808080u, 0x1000u, 65535))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, -1, filterDeckRule12563, 0xfu, 0x1000u, 65535))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule8449(&row, side, input) != reply ||
        !keyed(16, 321, filterDeckRule12563, 0x0u, 0x1000u, 65535))
        return false;
    return true;
}

bool testApplyDeckRule11298()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRow10953, 0x0u, 0x4u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRow10953, 0x11006000u, 0x4u, 0))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRow10953, 0xffffffffu, 0x4u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRow10953, 0x80808080u, 0x4u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRow10953, 0xfu, 0x4u, 0))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRow10953, 0x51230060u, 0x4u, 0))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRow10953, 0x11006000u, 0x4u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRow10953, 0xffffffffu, 0x4u, 0))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRow10953, 0x51230060u, 0x4u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRow10953, 0x80808080u, 0x4u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRow10953, 0xfu, 0x4u, 0))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule11298(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRow10953, 0x0u, 0x4u, 0))
        return false;
    return true;
}

bool testApplyExtraDeckRule12939()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12939, 0x0u, 0x1002u, 120))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12939, 0x11006000u, 0x1002u, 120))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule12939, 0xffffffffu, 0x1002u, 120))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule12939, 0x80808080u, 0x1002u, 120))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule12939, 0xfu, 0x1002u, 120))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12939, 0x51230060u, 0x1002u, 120))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule12939, 0x11006000u, 0x1002u, 120))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule12939, 0xffffffffu, 0x1002u, 120))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12939, 0x51230060u, 0x1002u, 120))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule12939, 0x80808080u, 0x1002u, 120))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule12939, 0xfu, 0x1002u, 120))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule12939(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule12939, 0x0u, 0x1002u, 120))
        return false;
    return true;
}

bool testApplyGraveyardRule15612()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15612, 0x0u, 0x8000u, 4))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15612, 0x11006000u, 0x8000u, 4))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15612, 0xffffffffu, 0x8000u, 4))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15612, 0x80808080u, 0x8000u, 4))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15612, 0xfu, 0x8000u, 4))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15612, 0x51230060u, 0x8000u, 4))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15612, 0x11006000u, 0x8000u, 4))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15612, 0xffffffffu, 0x8000u, 4))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15612, 0x51230060u, 0x8000u, 4))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15612, 0x80808080u, 0x8000u, 4))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15612, 0xfu, 0x8000u, 4))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule15612(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15612, 0x0u, 0x8000u, 4))
        return false;
    return true;
}

bool testApplyGraveyardRule17134()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15612, 0x0u, 0x8u, 5))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15612, 0x11006000u, 0x8u, 5))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15612, 0xffffffffu, 0x8u, 5))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15612, 0x80808080u, 0x8u, 5))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15612, 0xfu, 0x8u, 5))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15612, 0x51230060u, 0x8u, 5))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15612, 0x11006000u, 0x8u, 5))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15612, 0xffffffffu, 0x8u, 5))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15612, 0x51230060u, 0x8u, 5))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15612, 0x80808080u, 0x8u, 5))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15612, 0xfu, 0x8u, 5))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule17134(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15612, 0x0u, 0x8u, 5))
        return false;
    return true;
}

bool testApplyHandRule10576()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, -32768, filterHandRule10576, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, -1, filterHandRule10576, 0x11006000u, 0x0u, 741))
        return false;
    prepare(2, 7029, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, 0, filterHandRule10576, 0xffffffffu, 0x0u, 1482))
        return false;
    prepare(3, 65535, false);
    applyHandRule10576(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, 321, filterHandRule10576, 0xfu, 0x0u, 2964))
        return false;
    prepare(5, 7029, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, -32768, filterHandRule10576, 0x51230060u, 0x0u, 3705))
        return false;
    prepare(7, 3522, false);
    applyHandRule10576(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, 32767, filterHandRule10576, 0xffffffffu, 0x0u, 5928))
        return false;
    prepare(11, 7029, false);
    applyHandRule10576(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule10576(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, -1, filterHandRule10576, 0xfu, 0x0u, 11856))
        return false;
    prepare(17, 7029, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, 0, filterHandRule10576, 0x51230060u, 0x0u, 12597))
        return false;
    prepare(24, 65535, true);
    applyHandRule10576(&row, side, input);
    if (!keyed(13, 321, filterHandRule10576, 0x0u, 0x0u, 17784))
        return false;
    return true;
}

bool testApplyHandRule15768()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, -32768, filterHandRule15768, 0x0u, 0x2u, 0))
        return false;
    prepare(1, 3522, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, -1, filterHandRule15768, 0x11006000u, 0x2u, 1))
        return false;
    prepare(2, 7029, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, 0, filterHandRule15768, 0xffffffffu, 0x2u, 6))
        return false;
    prepare(3, 65535, false);
    applyHandRule15768(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, 321, filterHandRule15768, 0xfu, 0x2u, 13))
        return false;
    prepare(5, 7029, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, -32768, filterHandRule15768, 0x51230060u, 0x2u, 65535))
        return false;
    prepare(7, 3522, false);
    applyHandRule15768(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, 32767, filterHandRule15768, 0xffffffffu, 0x2u, 6))
        return false;
    prepare(11, 7029, false);
    applyHandRule15768(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule15768(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, -1, filterHandRule15768, 0xfu, 0x2u, 13))
        return false;
    prepare(17, 7029, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, 0, filterHandRule15768, 0x51230060u, 0x2u, 65535))
        return false;
    prepare(24, 65535, true);
    applyHandRule15768(&row, side, input);
    if (!keyed(13, 321, filterHandRule15768, 0x0u, 0x2u, 0))
        return false;
    return true;
}

bool testApplyHandRule16477Alternate()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, -32768, filterHandRule16477Alternate, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, -1, filterHandRule16477Alternate, 0x11006000u, 0x0u, 65534))
        return false;
    prepare(2, 7029, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, 0, filterHandRule16477Alternate, 0xffffffffu, 0x0u, 65534))
        return false;
    prepare(3, 65535, false);
    applyHandRule16477Alternate(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, 321, filterHandRule16477Alternate, 0xfu, 0x0u, 65534))
        return false;
    prepare(5, 7029, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, -32768, filterHandRule16477Alternate, 0x51230060u, 0x0u, 65534))
        return false;
    prepare(7, 3522, false);
    applyHandRule16477Alternate(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, 32767, filterHandRule16477Alternate, 0xffffffffu, 0x0u, 65534))
        return false;
    prepare(11, 7029, false);
    applyHandRule16477Alternate(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule16477Alternate(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, -1, filterHandRule16477Alternate, 0xfu, 0x0u, 65534))
        return false;
    prepare(17, 7029, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, 0, filterHandRule16477Alternate, 0x51230060u, 0x0u, 65534))
        return false;
    prepare(24, 65535, true);
    applyHandRule16477Alternate(&row, side, input);
    if (!keyed(13, 321, filterHandRule16477Alternate, 0x0u, 0x0u, 0))
        return false;
    return true;
}

bool testApplyHandRule17434()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, -32768, filterHandRule17434, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, -1, filterHandRule17434, 0x11006000u, 0x0u, 741))
        return false;
    prepare(2, 7029, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, 0, filterHandRule17434, 0xffffffffu, 0x0u, 1482))
        return false;
    prepare(3, 65535, false);
    applyHandRule17434(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, 321, filterHandRule17434, 0xfu, 0x0u, 2964))
        return false;
    prepare(5, 7029, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, -32768, filterHandRule17434, 0x51230060u, 0x0u, 3705))
        return false;
    prepare(7, 3522, false);
    applyHandRule17434(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, 32767, filterHandRule17434, 0xffffffffu, 0x0u, 5928))
        return false;
    prepare(11, 7029, false);
    applyHandRule17434(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule17434(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, -1, filterHandRule17434, 0xfu, 0x0u, 11856))
        return false;
    prepare(17, 7029, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, 0, filterHandRule17434, 0x51230060u, 0x0u, 12597))
        return false;
    prepare(24, 65535, true);
    applyHandRule17434(&row, side, input);
    if (!keyed(13, 321, filterHandRule17434, 0x0u, 0x0u, 17784))
        return false;
    return true;
}

bool testApplyHandRule18813()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, -32768, filterHandRule18813, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, -1, filterHandRule18813, 0x11006000u, 0x0u, 741))
        return false;
    prepare(2, 7029, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, 0, filterHandRule18813, 0xffffffffu, 0x0u, 1482))
        return false;
    prepare(3, 65535, false);
    applyHandRule18813(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, 321, filterHandRule18813, 0xfu, 0x0u, 2964))
        return false;
    prepare(5, 7029, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, -32768, filterHandRule18813, 0x51230060u, 0x0u, 3705))
        return false;
    prepare(7, 3522, false);
    applyHandRule18813(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, 32767, filterHandRule18813, 0xffffffffu, 0x0u, 5928))
        return false;
    prepare(11, 7029, false);
    applyHandRule18813(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule18813(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, -1, filterHandRule18813, 0xfu, 0x0u, 11856))
        return false;
    prepare(17, 7029, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, 0, filterHandRule18813, 0x51230060u, 0x0u, 12597))
        return false;
    prepare(24, 65535, true);
    applyHandRule18813(&row, side, input);
    if (!keyed(13, 321, filterHandRule18813, 0x0u, 0x0u, 17784))
        return false;
    return true;
}

bool testApplyGraveyardRule10455()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455, 0x0u, 0x1000u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455, 0x11006000u, 0x1000u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10455, 0xffffffffu, 0x1000u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10455, 0x80808080u, 0x1000u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10455, 0xfu, 0x1000u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455, 0x51230060u, 0x1000u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10455, 0x11006000u, 0x1000u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10455, 0xffffffffu, 0x1000u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455, 0x51230060u, 0x1000u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455, 0x80808080u, 0x1000u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455, 0xfu, 0x1000u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule10455(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10455, 0x0u, 0x1000u, 321))
        return false;
    return true;
}

bool testApplyGraveyardRule10455Alternate()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455Alternate, 0x0u, 0x8u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455Alternate, 0x11006000u, 0x8u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10455Alternate, 0xffffffffu, 0x8u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10455Alternate, 0x80808080u, 0x8u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10455Alternate, 0xfu, 0x8u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455Alternate, 0x51230060u, 0x8u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10455Alternate, 0x11006000u, 0x8u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10455Alternate, 0xffffffffu, 0x8u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455Alternate, 0x51230060u, 0x8u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455Alternate, 0x80808080u, 0x8u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455Alternate, 0xfu, 0x8u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule10455Alternate(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10455Alternate, 0x0u, 0x8u, 321))
        return false;
    return true;
}

bool testApplyGraveyardRule14992()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14992, 0x0u, 0x1000u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14992, 0x11006000u, 0x1000u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14992, 0xffffffffu, 0x1000u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14992, 0x80808080u, 0x1000u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14992, 0xfu, 0x1000u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14992, 0x51230060u, 0x1000u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14992, 0x11006000u, 0x1000u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14992, 0xffffffffu, 0x1000u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14992, 0x51230060u, 0x1000u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14992, 0x80808080u, 0x1000u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14992, 0xfu, 0x1000u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule14992(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14992, 0x0u, 0x1000u, 321))
        return false;
    return true;
}

bool testApplyGraveyardRule15973()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15973, 0x0u, 0x1000u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15973, 0x11006000u, 0x1000u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15973, 0xffffffffu, 0x1000u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15973, 0x80808080u, 0x1000u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15973, 0xfu, 0x1000u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15973, 0x51230060u, 0x1000u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule15973, 0x11006000u, 0x1000u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule15973, 0xffffffffu, 0x1000u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15973, 0x51230060u, 0x1000u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule15973, 0x80808080u, 0x1000u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule15973, 0xfu, 0x1000u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule15973(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule15973, 0x0u, 0x1000u, 321))
        return false;
    return true;
}

bool testApplyDeckRule10798()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule10798(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, -1, filterDeckRule10798, 0x11006000u, 0x0u, 1))
        return false;
    prepare(3, 65535, false);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, 32767, filterDeckRule10798, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, 321, filterDeckRule10798, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, -32768, filterDeckRule10798, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, 0, filterDeckRule10798, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, 32767, filterDeckRule10798, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, -1, filterDeckRule10798, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, -32768, filterDeckRule10798, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, -1, filterDeckRule10798, 0xfu, 0x0u, 32))
        return false;
    prepare(18, 65535, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, 32767, filterDeckRule10798, 0x0u, 0x0u, 917503))
        return false;
    prepare(24, 65535, true);
    applyDeckRule10798(&row, side, input);
    if (!keyed(15, 321, filterDeckRule10798, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule11437()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule11437(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, -1, filterGraveyardRule18201, 0x11006000u, 0x2u, 1))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, 32767, filterGraveyardRule18201, 0x80808080u, 0x2u, 65535))
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, 321, filterGraveyardRule18201, 0xfu, 0x2u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, -32768, filterGraveyardRule18201, 0x51230060u, 0x2u, 6))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, 0, filterGraveyardRule18201, 0x11006000u, 0x2u, 12))
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, 32767, filterGraveyardRule18201, 0xffffffffu, 0x2u, 13))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, -1, filterGraveyardRule18201, 0x51230060u, 0x2u, 65536))
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, -32768, filterGraveyardRule18201, 0x80808080u, 0x2u, 31))
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, -1, filterGraveyardRule18201, 0xfu, 0x2u, 32))
        return false;
    prepare(18, 65535, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, 32767, filterGraveyardRule18201, 0x0u, 0x2u, 917503))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule11437(&row, side, input);
    if (!keyed(14, 321, filterGraveyardRule18201, 0x0u, 0x2u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule13184()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule13184(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, -1, matchesLevelMask, 0x11006000u, 0x800u, 1))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, 32767, matchesLevelMask, 0x80808080u, 0x800u, 65535))
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, 321, matchesLevelMask, 0xfu, 0x800u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, -32768, matchesLevelMask, 0x51230060u, 0x800u, 6))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, 0, matchesLevelMask, 0x11006000u, 0x800u, 12))
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, 32767, matchesLevelMask, 0xffffffffu, 0x800u, 13))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, -1, matchesLevelMask, 0x51230060u, 0x800u, 65536))
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, -32768, matchesLevelMask, 0x80808080u, 0x800u, 31))
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, -1, matchesLevelMask, 0xfu, 0x800u, 32))
        return false;
    prepare(18, 65535, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, 32767, matchesLevelMask, 0x0u, 0x800u, 917503))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule13184(&row, side, input);
    if (!keyed(14, 321, matchesLevelMask, 0x0u, 0x800u, -40959))
        return false;
    return true;
}

bool testApplyExtraDeckRule22566()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule22566(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, -1, filterExtraDeckRule22566, 0x11006000u, 0x0u, 1))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, 32767, filterExtraDeckRule22566, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, 321, filterExtraDeckRule22566, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, -32768, filterExtraDeckRule22566, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, 0, filterExtraDeckRule22566, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, 32767, filterExtraDeckRule22566, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, -1, filterExtraDeckRule22566, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, -32768, filterExtraDeckRule22566, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, -1, filterExtraDeckRule22566, 0xfu, 0x0u, 32))
        return false;
    prepare(18, 65535, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, 32767, filterExtraDeckRule22566, 0x0u, 0x0u, 917503))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule22566(&row, side, input);
    if (!keyed(14, 321, filterExtraDeckRule22566, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule13170()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule13170, 0x0u, 0xcu, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule13170, 0x11006000u, 0xcu, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule13170, 0xffffffffu, 0xcu, -1))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule13170(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, 321, filterGraveyardRule13170, 0xfu, 0xcu, 305419896))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule13170, 0x51230060u, 0xcu, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule13170(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, 32767, filterGraveyardRule13170, 0xffffffffu, 0xcu, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule13170(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule13170(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule13170, 0xfu, 0xcu, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule13170, 0x51230060u, 0xcu, 790527))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule13170(&row, side, input);
    if (!keyed(16, 321, filterGraveyardRule13170, 0x0u, 0xcu, -40959))
        return false;
    return true;
}

bool testApplyDeckRule17757()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, -32768, filterDeckRule17757, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, -1, filterDeckRule17757, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, 0, filterDeckRule17757, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    applyDeckRule17757(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, 321, filterDeckRule17757, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, -32768, filterDeckRule17757, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyDeckRule17757(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, 32767, filterDeckRule17757, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyDeckRule17757(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule17757(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, -1, filterDeckRule17757, 0xfu, 0x0u, 32))
        return false;
    prepare(17, 7029, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, 0, filterDeckRule17757, 0x51230060u, 0x0u, 790527))
        return false;
    prepare(24, 65535, true);
    applyDeckRule17757(&row, side, input);
    if (!keyed(15, 321, filterDeckRule17757, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule18511()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule18511, 0x0u, 0x1000u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule18511, 0x11006000u, 0x1000u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule18511, 0xffffffffu, 0x1000u, -1))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule18511(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, 321, filterGraveyardRule18511, 0xfu, 0x1000u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule18511, 0x51230060u, 0x1000u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule18511(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, 32767, filterGraveyardRule18511, 0xffffffffu, 0x1000u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule18511(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule18511(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule18511, 0xfu, 0x1000u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule18511, 0x51230060u, 0x1000u, 790527))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule18511(&row, side, input);
    if (!keyed(16, 321, filterGraveyardRule18511, 0x0u, 0x1000u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule18532()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule18532, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule18532, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule18532, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule18532(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, 321, filterGraveyardRule18532, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule18532, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule18532(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, 32767, filterGraveyardRule18532, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule18532(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule18532(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule18532, 0xfu, 0x0u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule18532, 0x51230060u, 0x0u, 790527))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule18532(&row, side, input);
    if (!keyed(16, 321, filterGraveyardRule18532, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyHandRule13478()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule13478, 0x0u, 0x1u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule13478, 0x11006000u, 0x1u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule13478, 0xffffffffu, 0x1u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule13478, 0x80808080u, 0x1u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule13478, 0xfu, 0x1u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule13478, 0x51230060u, 0x1u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule13478, 0x11006000u, 0x1u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule13478, 0xffffffffu, 0x1u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule13478, 0x51230060u, 0x1u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule13478, 0x80808080u, 0x1u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule13478, 0xfu, 0x1u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule13478(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule13478, 0x0u, 0x1u, 321))
        return false;
    return true;
}

bool testApplyHandRule14678()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule14678, 0x0u, 0x2u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule14678, 0x11006000u, 0x2u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule14678, 0xffffffffu, 0x2u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule14678, 0x80808080u, 0x2u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule14678, 0xfu, 0x2u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule14678, 0x51230060u, 0x2u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule14678, 0x11006000u, 0x2u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule14678, 0xffffffffu, 0x2u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule14678, 0x51230060u, 0x2u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule14678, 0x80808080u, 0x2u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule14678, 0xfu, 0x2u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule14678(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule14678, 0x0u, 0x2u, 321))
        return false;
    return true;
}

bool testApplyHandRule15497()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15497, 0x0u, 0x0u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15497, 0x11006000u, 0x0u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule15497, 0xffffffffu, 0x0u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule15497, 0x80808080u, 0x0u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule15497, 0xfu, 0x0u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15497, 0x51230060u, 0x0u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule15497, 0x11006000u, 0x0u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule15497, 0xffffffffu, 0x0u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15497, 0x51230060u, 0x0u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15497, 0x80808080u, 0x0u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15497, 0xfu, 0x0u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule15497(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule15497, 0x0u, 0x0u, 321))
        return false;
    return true;
}

bool testApplyHandRule15973()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15973, 0x0u, 0x1u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15973, 0x11006000u, 0x1u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule15973, 0xffffffffu, 0x1u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule15973, 0x80808080u, 0x1u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule15973, 0xfu, 0x1u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15973, 0x51230060u, 0x1u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule15973, 0x11006000u, 0x1u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule15973, 0xffffffffu, 0x1u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15973, 0x51230060u, 0x1u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule15973, 0x80808080u, 0x1u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule15973, 0xfu, 0x1u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule15973(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule15973, 0x0u, 0x1u, 321))
        return false;
    return true;
}

bool testApplyGraveyardRule17955()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule17955, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule17955, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule17955, 0xffffffffu, 0x0u, 65535))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule17955, 0xfu, 0x0u, 22136))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule17955, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 32767, filterGraveyardRule17955, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule17955, 0xfu, 0x0u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule17955, 0x51230060u, 0x0u, 4095))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule17955(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule17955, 0x0u, 0x0u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule18375()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule18375, 0x0u, 0x2000u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule18375, 0x11006000u, 0x2000u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule18375, 0xffffffffu, 0x2000u, 65535))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule18375, 0xfu, 0x2000u, 22136))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule18375, 0x51230060u, 0x2000u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 32767, filterGraveyardRule18375, 0xffffffffu, 0x2000u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule18375, 0xfu, 0x2000u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule18375, 0x51230060u, 0x2000u, 4095))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule18375(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule18375, 0x0u, 0x2000u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule18375Alternate()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule18375Alternate, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule18375Alternate, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule18375Alternate, 0xffffffffu, 0x8u, 65535))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule18375Alternate, 0xfu, 0x8u, 22136))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule18375Alternate, 0x51230060u, 0x8u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 32767, filterGraveyardRule18375Alternate, 0xffffffffu, 0x8u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule18375Alternate, 0xfu, 0x8u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule18375Alternate, 0x51230060u, 0x8u, 4095))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule18375Alternate(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule18375Alternate, 0x0u, 0x8u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule20784()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule20784, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule20784, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule20784, 0xffffffffu, 0x0u, 65535))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule20784, 0xfu, 0x0u, 22136))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -32768, filterGraveyardRule20784, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 32767, filterGraveyardRule20784, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, -1, filterGraveyardRule20784, 0xfu, 0x0u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 0, filterGraveyardRule20784, 0x51230060u, 0x0u, 4095))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule20784(&row, side, static_cast<unsigned short>(input));
    if (!keyed(16, 321, filterGraveyardRule20784, 0x0u, 0x0u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule3689()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule3689, 0x0u, 0x0u, -65536))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule3689, 0x11006000u, 0x0u, -2147483647))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule3689, 0xffffffffu, 0x0u, -65537))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule3689, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule3689, 0xfu, 0x0u, 480888))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule3689, 0x51230060u, 0x0u, 2147418118))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule3689, 0x11006000u, 0x0u, -2147483636))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule3689, 0xffffffffu, 0x0u, -131059))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule3689, 0x51230060u, 0x0u, 2147418112))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule3689, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule3689, 0xfu, 0x0u, 458784))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule3689(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule3689, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule10234()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule10234, 0x0u, 0x1000u, -65536))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule10234, 0x11006000u, 0x1000u, -2147483647))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule10234, 0xffffffffu, 0x1000u, -65537))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule10234, 0x80808080u, 0x1000u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule10234, 0xfu, 0x1000u, 480888))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule10234, 0x51230060u, 0x1000u, 2147418118))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule10234, 0x11006000u, 0x1000u, -2147483636))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule10234, 0xffffffffu, 0x1000u, -131059))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule10234, 0x51230060u, 0x1000u, 2147418112))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule10234, 0x80808080u, 0x1000u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule10234, 0xfu, 0x1000u, 458784))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule10234(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule10234, 0x0u, 0x1000u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule16037()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule16037, 0x0u, 0x8u, -65536))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule16037, 0x11006000u, 0x8u, -2147483647))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule16037, 0xffffffffu, 0x8u, -65537))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule16037, 0x80808080u, 0x8u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule16037, 0xfu, 0x8u, 480888))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule16037, 0x51230060u, 0x8u, 2147418118))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule16037, 0x11006000u, 0x8u, -2147483636))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule16037, 0xffffffffu, 0x8u, -131059))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule16037, 0x51230060u, 0x8u, 2147418112))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule16037, 0x80808080u, 0x8u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule16037, 0xfu, 0x8u, 458784))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule16037(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule16037, 0x0u, 0x8u, -40959))
        return false;
    return true;
}

bool testApplyDeckRule10023()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x11426000u, 0x10u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0x80d88080u, 0x10u))
        return false;
    prepare(4, 5862, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x58000fu, 0x10u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x516f0060u, 0x10u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 0, nullptr, 0x11586000u, 0x10u))
        return false;
    prepare(8, 7029, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0xffffffffu, 0x10u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x517b0060u, 0x10u))
        return false;
    prepare(15, 65535, false);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x80d88080u, 0x10u))
        return false;
    prepare(16, 3522, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x58000fu, 0x10u))
        return false;
    prepare(18, 65535, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0x580000u, 0x10u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule10023(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x580000u, 0x10u))
        return false;
    return true;
}

bool testApplyDeckRule12684()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x11426000u, 0x110u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0x80d88080u, 0x110u))
        return false;
    prepare(4, 5862, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x58000fu, 0x110u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x516f0060u, 0x110u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 0, nullptr, 0x11586000u, 0x110u))
        return false;
    prepare(8, 7029, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0xffffffffu, 0x110u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x517b0060u, 0x110u))
        return false;
    prepare(15, 65535, false);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x80d88080u, 0x110u))
        return false;
    prepare(16, 3522, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x58000fu, 0x110u))
        return false;
    prepare(18, 65535, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0x580000u, 0x110u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule12684(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x580000u, 0x110u))
        return false;
    return true;
}

bool testApplyGraveyardRule19627()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x11426000u, 0x1000u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0x80d88080u, 0x1000u))
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, nullptr, 0x58000fu, 0x1000u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -32768, nullptr, 0x516f0060u, 0x1000u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 0, nullptr, 0x11586000u, 0x1000u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0xffffffffu, 0x1000u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x517b0060u, 0x1000u))
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -32768, nullptr, 0x80d88080u, 0x1000u))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x58000fu, 0x1000u))
        return false;
    prepare(18, 65535, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0x580000u, 0x1000u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule19627(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, nullptr, 0x580000u, 0x1000u))
        return false;
    return true;
}

bool testApplyDeckRule7107()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule7107, 0x0u, 0x0u, 65535))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule7107, 0x11006000u, 0x0u, 3522))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule7107, 0xffffffffu, 0x0u, 7029))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule7107, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule7107, 0xfu, 0x0u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule7107, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule7107, 0x11006000u, 0x0u, 3522))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule7107, 0xffffffffu, 0x0u, 7029))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule7107, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule7107, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule7107, 0xfu, 0x0u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule7107(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule7107, 0x0u, 0x0u, 65535))
        return false;
    return true;
}

bool testApplyGraveyardRule9448()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule9448, 0x0u, 0x8u, 65535))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule9448, 0x11006000u, 0x8u, 3522))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule9448, 0xffffffffu, 0x8u, 7029))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule9448, 0x80808080u, 0x8u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule9448, 0xfu, 0x8u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule9448, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule9448, 0x11006000u, 0x8u, 3522))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule9448, 0xffffffffu, 0x8u, 7029))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule9448, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule9448, 0x80808080u, 0x8u, 65535))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule9448, 0xfu, 0x8u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule9448(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule9448, 0x0u, 0x8u, 65535))
        return false;
    return true;
}

bool testApplyDeckRule7506()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, filterDeckRule7506, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, filterDeckRule7506, 0x11006000u, 0x2000000u))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 0, filterDeckRule7506, 0xffffffffu, 0xfe000000u))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 32767, filterDeckRule7506, 0x80808080u, 0xfe000000u))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 321, filterDeckRule7506, 0xfu, 0xe000000u))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, filterDeckRule7506, 0x51230060u, 0xfe000000u))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 0, filterDeckRule7506, 0x11006000u, 0x18000000u))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 32767, filterDeckRule7506, 0xffffffffu, 0x1a000000u))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, filterDeckRule7506, 0x51230060u, 0xfe000000u))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, filterDeckRule7506, 0x80808080u, 0x3e000000u))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, filterDeckRule7506, 0xfu, 0xe000000u))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule7506(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 321, filterDeckRule7506, 0x0u, 0x2000000u))
        return false;
    return true;
}

bool testApplyDeckRule18494()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, deckPermissionRule, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, deckPermissionRule, 0x11006000u, 0x2000000u))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 0, deckPermissionRule, 0xffffffffu, 0xfe000000u))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 32767, deckPermissionRule, 0x80808080u, 0xfe000000u))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 321, deckPermissionRule, 0xfu, 0xe000000u))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, deckPermissionRule, 0x51230060u, 0xfe000000u))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 0, deckPermissionRule, 0x11006000u, 0x18000000u))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 32767, deckPermissionRule, 0xffffffffu, 0x1a000000u))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, deckPermissionRule, 0x51230060u, 0xfe000000u))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, deckPermissionRule, 0x80808080u, 0x3e000000u))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, deckPermissionRule, 0xfu, 0xe000000u))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule18494(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 321, deckPermissionRule, 0x0u, 0x2000000u))
        return false;
    return true;
}

bool testApplyGraveyardRule8664()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x11426000u, 0x1001u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0x80d88080u, 0x1001u))
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, nullptr, 0x58000fu, 0x1001u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -32768, nullptr, 0x516f0060u, 0x1001u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 0, nullptr, 0x11586000u, 0x1001u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0xffffffffu, 0x1001u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x517b0060u, 0x1001u))
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -32768, nullptr, 0x80d88080u, 0x1001u))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x58000fu, 0x1001u))
        return false;
    prepare(18, 65535, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0x580000u, 0x1001u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule8664(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, nullptr, 0x580000u, 0x1001u))
        return false;
    return true;
}

bool testApplyGraveyardRule8943()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x11426000u, 0x8u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0x80d88080u, 0x8u))
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, nullptr, 0x58000fu, 0x8u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -32768, nullptr, 0x516f0060u, 0x8u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 0, nullptr, 0x11586000u, 0x8u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0xffffffffu, 0x8u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x517b0060u, 0x8u))
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -32768, nullptr, 0x80d88080u, 0x8u))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, -1, nullptr, 0x58000fu, 0x8u))
        return false;
    prepare(18, 65535, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, nullptr, 0x580000u, 0x8u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule8943(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, nullptr, 0x580000u, 0x8u))
        return false;
    return true;
}

bool testApplyDeckRule9450()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, matchesLevelMask, 0x0u, 0x100u, -2))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0x11006000u, 0x100u, -3))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0xffffffffu, 0x100u, 2147483647))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, matchesLevelMask, 0x80808080u, 0x100u, 2147483647))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, matchesLevelMask, 0xfu, 0x100u, -16777217))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, matchesLevelMask, 0x51230060u, 0x100u, -65))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x11006000u, 0x100u, -4097))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, matchesLevelMask, 0xffffffffu, 0x100u, -8193))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0x51230060u, 0x100u, -2))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, matchesLevelMask, 0x80808080u, 0x100u, 2147483647))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0xfu, 0x100u, -2))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule9450(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, matchesLevelMask, 0x0u, 0x100u, -3))
        return false;
    return true;
}

bool testApplyDeckRule12661()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, matchesLevelMask, 0x0u, 0x0u, -2))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0x11006000u, 0x0u, -3))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0xffffffffu, 0x0u, 2147483647))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, matchesLevelMask, 0x80808080u, 0x0u, 2147483647))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, matchesLevelMask, 0xfu, 0x0u, -16777217))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, matchesLevelMask, 0x51230060u, 0x0u, -65))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x11006000u, 0x0u, -4097))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, matchesLevelMask, 0xffffffffu, 0x0u, -8193))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0x51230060u, 0x0u, -2))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, matchesLevelMask, 0x80808080u, 0x0u, 2147483647))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0xfu, 0x0u, -2))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule12661(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, matchesLevelMask, 0x0u, 0x0u, -3))
        return false;
    return true;
}

bool testApplyGraveyardRule11743()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule11743, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule11743, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule11743, 0xffffffffu, 0x0u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule11743, 0x80808080u, 0x0u, 1))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule11743, 0xfu, 0x0u, 0))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule11743, 0x51230060u, 0x0u, 1))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule11743, 0x11006000u, 0x0u, 1))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule11743, 0xffffffffu, 0x0u, 0))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule11743, 0x51230060u, 0x0u, 1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule11743, 0x80808080u, 0x0u, 1))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule11743, 0xfu, 0x0u, 0))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule11743(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule11743, 0x0u, 0x0u, 0))
        return false;
    return true;
}

bool testApplyGraveyardRule12804()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule12804, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule12804, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule12804, 0xffffffffu, 0x8u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule12804, 0x80808080u, 0x8u, 1))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule12804, 0xfu, 0x8u, 0))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule12804, 0x51230060u, 0x8u, 1))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule12804, 0x11006000u, 0x8u, 1))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule12804, 0xffffffffu, 0x8u, 0))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule12804, 0x51230060u, 0x8u, 1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule12804, 0x80808080u, 0x8u, 1))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule12804, 0xfu, 0x8u, 0))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule12804(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule12804, 0x0u, 0x8u, 0))
        return false;
    return true;
}

bool testApplyExtraDeckRule11885()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, -32768, filterExtraDeckRule11885, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, -1, filterExtraDeckRule11885, 0x11000000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, 0, filterExtraDeckRule11885, 0xffff9fffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, 32767, filterExtraDeckRule11885, 0x80808080u, 0x0u))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, 321, filterExtraDeckRule11885, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, -32768, filterExtraDeckRule11885, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, 0, filterExtraDeckRule11885, 0x11006000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, 32767, filterExtraDeckRule11885, 0xffff9fffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, -1, filterExtraDeckRule11885, 0x51230060u, 0x0u))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, -32768, filterExtraDeckRule11885, 0x80808080u, 0x0u))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, -1, filterExtraDeckRule11885, 0xfu, 0x0u))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11885(&row, side, input) != reply ||
        !unkeyed(14, 321, filterExtraDeckRule11885, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyExtraDeckRule11892()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, -32768, filterExtraDeckRule11892, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, -1, filterExtraDeckRule11892, 0x11000000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, 0, filterExtraDeckRule11892, 0xffff9fffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, 32767, filterExtraDeckRule11892, 0x80808080u, 0x0u))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, 321, filterExtraDeckRule11892, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, -32768, filterExtraDeckRule11892, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, 0, filterExtraDeckRule11892, 0x11006000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, 32767, filterExtraDeckRule11892, 0xffff9fffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, -1, filterExtraDeckRule11892, 0x51230060u, 0x0u))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, -32768, filterExtraDeckRule11892, 0x80808080u, 0x0u))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, -1, filterExtraDeckRule11892, 0xfu, 0x0u))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11892(&row, side, input) != reply ||
        !unkeyed(14, 321, filterExtraDeckRule11892, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyGraveyardRule13571()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule13571, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule13571, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule13571(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule13571(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule13571(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule13571, 0x51230060u, 0x8u, 6))
        return false;
    prepare(6, 65535, true);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule13571, 0x0u, 0x8u, 7))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule13571, 0x11006000u, 0x8u, 12))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, 32767, filterGraveyardRule13571, 0xffffffffu, 0x8u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule13571, 0x51230060u, 0x8u, 65536))
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule13571, 0x80808080u, 0x8u, 31))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule13571(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule13571, 0xfu, 0x8u, 32))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule13571(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyGraveyardRule14286()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule14286, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule14286, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule14286(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule14286(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule14286(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule14286, 0x51230060u, 0x8u, 6))
        return false;
    prepare(6, 65535, true);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule14286, 0x0u, 0x8u, 7))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, 0, filterGraveyardRule14286, 0x11006000u, 0x8u, 12))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, 32767, filterGraveyardRule14286, 0xffffffffu, 0x8u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule14286, 0x51230060u, 0x8u, 65536))
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -32768, filterGraveyardRule14286, 0x80808080u, 0x8u, 31))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule14286(&row, side, input);
    if (!keyed(16, -1, filterGraveyardRule14286, 0xfu, 0x8u, 32))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule14286(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyDeckRule15023()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule15023, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -1, filterDeckRule15023, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 0, filterDeckRule15023, 0xffffffffu, 0x0u, 255))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule15023, 0x80808080u, 0x0u, 255))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 321, filterDeckRule15023, 0xfu, 0x0u, 120))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule15023, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 0, filterDeckRule15023, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule15023, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -1, filterDeckRule15023, 0x51230060u, 0x0u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule15023, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -1, filterDeckRule15023, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule15023(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 321, filterDeckRule15023, 0x0u, 0x0u, 1))
        return false;
    return true;
}

bool testApplyDeckRule16301()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule16301, 0x0u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -1, filterDeckRule16301, 0x11006000u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 0, filterDeckRule16301, 0xffffffffu, 0x100u, 255))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule16301, 0x80808080u, 0x100u, 255))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 321, filterDeckRule16301, 0xfu, 0x100u, 120))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule16301, 0x51230060u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 0, filterDeckRule16301, 0x11006000u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule16301, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -1, filterDeckRule16301, 0x51230060u, 0x100u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule16301, 0x80808080u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, -1, filterDeckRule16301, 0xfu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule16301(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(15, 321, filterDeckRule16301, 0x0u, 0x100u, 1))
        return false;
    return true;
}

bool testApplyHandRule15023()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, -32768, filterHandRule15023, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, -1, nullptr, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 0, nullptr, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 32767, filterHandRule15023, 0x80808080u, 0x0u))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 321, nullptr, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, -32768, nullptr, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 0, filterHandRule15023, 0x11006000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 32767, nullptr, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, -1, filterHandRule15023, 0x51230060u, 0x0u))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, -32768, filterHandRule15023, 0x80808080u, 0x0u))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, -1, nullptr, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 0, nullptr, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule15023(&row, side, input) != reply ||
        !unkeyed(13, 321, filterHandRule15023, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyHandRule19192()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, -32768, filterHandRule19192, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, -1, nullptr, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 0, nullptr, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 32767, filterHandRule19192, 0x80808080u, 0x0u))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 321, nullptr, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, -32768, nullptr, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 0, filterHandRule19192, 0x11006000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 32767, nullptr, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, -1, filterHandRule19192, 0x51230060u, 0x0u))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, -32768, filterHandRule19192, 0x80808080u, 0x0u))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, -1, nullptr, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 0, nullptr, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule19192(&row, side, input) != reply ||
        !unkeyed(13, 321, filterHandRule19192, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyDeckRule4852()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, nullptr, 0x0u, 0x1u))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, nullptr, 0x11006000u, 0x2000001u))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 0, nullptr, 0xffffffffu, 0xfe000001u))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 32767, nullptr, 0x80808080u, 0xfe000001u))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 321, nullptr, 0xfu, 0xe000001u))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, nullptr, 0x51230060u, 0xfe000001u))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 0, nullptr, 0x11006000u, 0x18000001u))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 32767, nullptr, 0xffffffffu, 0x1a000001u))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, nullptr, 0x51230060u, 0xfe000001u))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, nullptr, 0x80808080u, 0x3e000001u))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, nullptr, 0xfu, 0xe000001u))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule4852(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, 321, nullptr, 0x0u, 0x2000001u))
        return false;
    return true;
}

bool testApplyDeckRule5131()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x20000u, 0x4u))
        return false;
    prepare(1, 3522, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x11046000u, 0x4u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 0, nullptr, 0xffffffffu, 0x4u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x512f0060u, 0x4u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyDeckRule5131(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyHandRule6281()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule6281(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, -1, nullptr, 0x11026000u, 0x2u))
        return false;
    prepare(2, 7029, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, 0, nullptr, 0xffffffffu, 0x2u))
        return false;
    prepare(3, 65535, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, 32767, nullptr, 0x80988080u, 0x2u))
        return false;
    prepare(4, 5862, true);
    applyHandRule6281(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyHandRule6281(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(7, 3522, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, 0, nullptr, 0x11026000u, 0x2u))
        return false;
    prepare(8, 7029, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, 32767, nullptr, 0xffffffffu, 0x2u))
        return false;
    prepare(11, 7029, true);
    applyHandRule6281(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, -32768, nullptr, 0x80988080u, 0x2u))
        return false;
    prepare(16, 3522, true);
    applyHandRule6281(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyHandRule6281(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(27, 65535, true);
    applyHandRule6281(&row, side, input);
    if (!unkeyed(13, 0, nullptr, 0x80988080u, 0x2u))
        return false;
    return true;
}

bool testApplyDeckRule8378()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -1, nullptr, 0x11026000u, 0x4u))
        return false;
    prepare(2, 7029, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -32768, nullptr, 0x512f0060u, 0x4u))
        return false;
    prepare(6, 65535, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -1, nullptr, 0xe0000u, 0x4u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 0, nullptr, 0x11186000u, 0x4u))
        return false;
    prepare(8, 7029, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(26, 7029, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -1, nullptr, 0xffffffffu, 0x4u))
        return false;
    prepare(28, 3522, true);
    applyDeckRule8378(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 32767, nullptr, 0x2000fu, 0x4u))
        return false;
    return true;
}

bool testApplyDeckRule6951()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(2, 7029, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 0, nullptr, 0xffffffffu, 0x4u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0x80d88080u, 0x4u))
        return false;
    prepare(4, 5862, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x58000fu, 0x4u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x51670060u, 0x4u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 0, nullptr, 0x114c6000u, 0x4u))
        return false;
    prepare(8, 7029, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 32767, nullptr, 0xffffffffu, 0x4u))
        return false;
    prepare(9, 65535, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x80d88080u, 0x4u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x517b0060u, 0x4u))
        return false;
    prepare(15, 65535, false);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -32768, nullptr, 0x80d88080u, 0x4u))
        return false;
    prepare(16, 3522, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, -1, nullptr, 0x58000fu, 0x4u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule6951(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(15, 321, nullptr, 0x580000u, 0x4u))
        return false;
    return true;
}

bool testApplyDeckRule7282()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule7282, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule7282, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule7282, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule7282, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 13491, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule7282, 0xfu, 0x200u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule7282, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule7282, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule7282, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule7282, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule7282, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule7282, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule7282(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule7282, 0x0u, 0x0u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule7649()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, -32768, filterRouteRow10568, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, -1, filterRouteRow10568, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, 0, filterRouteRow10568, 0xffffffffu, 0x8u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, 32767, filterRouteRow10568, 0x80808080u, 0x8u, 1))
        return false;
    prepare(4, 16512, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, 321, filterRouteRow10568, 0xfu, 0x10u, 0))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, -32768, filterRouteRow10568, 0x51230060u, 0x8u, 1))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, 0, filterRouteRow10568, 0x11006000u, 0x8u, 1))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, 32767, filterRouteRow10568, 0xffffffffu, 0x8u, 0))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, -1, filterRouteRow10568, 0x51230060u, 0x8u, 1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, -32768, filterRouteRow10568, 0x80808080u, 0x8u, 1))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, -1, filterRouteRow10568, 0xfu, 0x8u, 0))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule7649(&row, side, input) != reply ||
        !keyed(16, 321, filterRouteRow10568, 0x0u, 0x8u, 0))
        return false;
    return true;
}

bool testApplyDeckRule8055()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, -1, matchesLevelMask, 0x11006000u, 0x0u, 1))
        return false;
    prepare(3, 65535, false);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, 32767, matchesLevelMask, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, 321, matchesLevelMask, 0xfu, 0x0u, 22136))
        return false;
    prepare(5, 7029, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, -32768, matchesLevelMask, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, 0, matchesLevelMask, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, 32767, matchesLevelMask, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, -32768, matchesLevelMask, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, -1, matchesLevelMask, 0xfu, 0x0u, 32))
        return false;
    prepare(18, 65535, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, 32767, matchesLevelMask, 0x0u, 0x0u, 65535))
        return false;
    prepare(24, 65535, true);
    applyDeckRule8055(&row, side, static_cast<unsigned short>(input));
    if (!keyed(15, 321, matchesLevelMask, 0x0u, 0x0u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule8198()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -1, nullptr, 0x11426000u, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 32767, nullptr, 0x80d88080u, 0x0u))
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 321, nullptr, 0x58000fu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -32768, nullptr, 0x516f0060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 0, nullptr, 0x11586000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 32767, nullptr, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -32768, nullptr, 0x80d88080u, 0x0u))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -1, nullptr, 0x58000fu, 0x0u))
        return false;
    prepare(18, 65535, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 32767, nullptr, 0x580000u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule8198(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 321, nullptr, 0x420000u, 0x0u))
        return false;
    return true;
}

bool testApplyExtraDeckRule9068()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(2, 7029, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(10, 3522, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, -32768, filterDeckRow7618, 0xe000fu, 0x0u, 17))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, -1, filterDeckRow7618, 0x51230060u, 0x0u, 0))
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(17, 7029, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 0, filterDeckRow7618, 0x513b0060u, 0x0u, 4095))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(27, 65535, false);
    applyExtraDeckRule9068(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 0, filterDeckRow7618, 0x80848080u, 0x0u, 66))
        return false;
    return true;
}

bool testApplyExtraDeckRule9118()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule9118, 0x800u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule9118, 0x11006800u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule9118, 0xffffffffu, 0x100u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule9118, 0x80808880u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule9118, 0x80fu, 0x100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule9118, 0x51230860u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule9118, 0x11006800u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule9118, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule9118, 0x51230860u, 0x100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule9118, 0x80808880u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule9118, 0x80fu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule9118(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule9118, 0x800u, 0x100u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule10223()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -32768, matchesLevelMask, 0x0u, 0x1000u, -2))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -1, matchesLevelMask, 0x11006000u, 0x1000u, -3))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule10223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, 32767, matchesLevelMask, 0x80808080u, 0x1000u, 2147483647))
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, 321, matchesLevelMask, 0xfu, 0x1000u, -16777217))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -32768, matchesLevelMask, 0x51230060u, 0x1000u, -65))
        return false;
    prepare(6, 65535, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -1, matchesLevelMask, 0x0u, 0x1000u, -129))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, 0, matchesLevelMask, 0x11006000u, 0x1000u, -4097))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, 32767, matchesLevelMask, 0xffffffffu, 0x1000u, -8193))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -1, matchesLevelMask, 0x51230060u, 0x1000u, -2))
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -32768, matchesLevelMask, 0x80808080u, 0x1000u, 2147483647))
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule10223(&row, side, input);
    if (!keyed(16, -1, matchesLevelMask, 0xfu, 0x1000u, -2))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule10223(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyExtraDeckRule10326()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13851, 0x700u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule13851, 0x11006700u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule13851, 0xffffffffu, 0x100u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13851, 0x80808780u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule13851, 0x70fu, 0x100u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13851, 0x51230760u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule13851, 0x11006700u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule13851, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule13851, 0x51230760u, 0x100u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule13851, 0x80808780u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule13851, 0x70fu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule10326(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule13851, 0x700u, 0x100u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule10408()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(28, 3522, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 32767, filterGraveyardRow11203, 0xfu, 0x1001u))
        return false;
    prepare(29, 7029, true);
    applyGraveyardRule10408(&row, side, static_cast<unsigned>(input));
    if (!unkeyed(16, 321, filterGraveyardRow11203, 0x51230060u, 0x1001u))
        return false;
    return true;
}

bool testApplyDeckRule10699()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -32768, filterDeckRule10699Alternate, 0x0u, 0x4u))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -1, filterDeckRule10699, 0x11006000u, 0x4u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 0, filterDeckRule10699, 0xffffffffu, 0x4u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule10699, 0x80808080u, 0x4u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 321, filterDeckRule10699, 0xfu, 0x4u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule10699, 0x51230060u, 0x4u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 0, filterDeckRule10699, 0x11006000u, 0x4u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule10699, 0xffffffffu, 0x4u, 13))
        return false;
    prepare(9, 65535, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 321, filterDeckRule10699, 0x80808080u, 0x4u, 242))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(15, -1, filterDeckRule10699Alternate, 0x51230060u, 0x4u))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule10699, 0x80808080u, 0x4u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -1, filterDeckRule10699, 0xfu, 0x4u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule10699(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 321, filterDeckRule10699, 0x0u, 0x4u, 24577))
        return false;
    return true;
}

bool testApplyHandRule10831()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, -32768, nullptr, 0x0u, 0x8u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, -1, unexpected, 0x11006000u, 0x8u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, 0, unexpected, 0xffffffffu, 0x8u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, 32767, nullptr, 0x80808080u, 0x8u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, 321, unexpected, 0xfu, 0x8u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, -32768, unexpected, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, 0, unexpected, 0x11006000u, 0x8u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, 32767, unexpected, 0xffffffffu, 0x8u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, -1, unexpected, 0x51230060u, 0x8u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, -32768, nullptr, 0x80808080u, 0x8u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, -1, unexpected, 0xfu, 0x8u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule10831(&row, side, input) != reply ||
        !keyed(13, 321, nullptr, 0x0u, 0x8u, -1))
        return false;
    return true;
}

bool testApplyExtraDeckRule11107()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11107, 0x0u, 0x102u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule11107, 0x11006000u, 0x102u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule11107, 0xffffffffu, 0x2u, 255))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11107, 0x80808080u, 0x2u, 255))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule11107, 0xfu, 0x2u, 120))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11107, 0x51230060u, 0x102u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule11107, 0x11006000u, 0x102u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11107, 0xffffffffu, 0x102u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule11107, 0x51230060u, 0x102u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11107, 0x80808080u, 0x102u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule11107, 0xfu, 0x102u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11107(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule11107, 0x0u, 0x2u, 1))
        return false;
    return true;
}

bool testApplyGraveyardRule11609()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule11609(&row, side, input);
    if (!unkeyed(16, -32768, nullptr, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule11609(&row, side, input);
    if (!unkeyed(16, -1, nullptr, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule11609(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyGraveyardRule11610()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(28, 3522, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (!keyed(16, 32767, filterGraveyardRule11610, 0xfu, 0x1005u, 0))
        return false;
    prepare(29, 7029, true);
    applyGraveyardRule11610(&row, side, static_cast<unsigned>(input));
    if (!keyed(16, 321, filterGraveyardRule11610, 0x51230060u, 0x1005u, 1))
        return false;
    return true;
}

bool testApplyExtraDeckRule11683()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule11683(&row, side, input);
    if (!unkeyed(14, -1, filterExtraDeckRule11683, 0x11026800u, 0x100u))
        return false;
    prepare(2, 7029, true);
    applyExtraDeckRule11683(&row, side, input);
    if (!unkeyed(14, 0, filterExtraDeckRule11683, 0xffffffffu, 0x100u))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule11683(&row, side, input);
    if (!unkeyed(14, -32768, filterExtraDeckRule11683, 0x512f0860u, 0x100u))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule11683(&row, side, input);
    if (!unkeyed(14, 0, filterExtraDeckRule11683, 0x11186800u, 0x100u))
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule11683(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule11683(&row, side, input);
    if (!unkeyed(14, 321, filterExtraDeckRule11683, 0xc0020800u, 0x100u))
        return false;
    return true;
}

bool testApplyExtraDeckRule11843()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11843, 0x700u, 0x100u, -1))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11843, 0x11006700u, 0x100u, -32768))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11843, 0xffffffffu, 0x100u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11843, 0x80808780u, 0x100u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11843, 0x70fu, 0x100u, 7))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11843, 0x51230760u, 0x100u, 32767))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, 0, filterExtraDeckRule11843, 0x11006700u, 0x100u, -32768))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, 32767, filterExtraDeckRule11843, 0xffffffffu, 0x100u, -2))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11843, 0x51230760u, 0x100u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, -32768, filterExtraDeckRule11843, 0x80808780u, 0x100u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, -1, filterExtraDeckRule11843, 0x70fu, 0x100u, 7))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule11843(&row, side, input) != reply ||
        !keyed(14, 321, filterExtraDeckRule11843, 0x700u, 0x100u, -1))
        return false;
    return true;
}

bool testApplyHandRule11885()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 1, filterHandRule11885, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 6, filterHandRule11885, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyHandRule11885(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 13, filterHandRule11885, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 65535, filterHandRule11885, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyHandRule11885(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 6, filterHandRule11885, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyHandRule11885(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule11885(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 13, filterHandRule11885, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 65535, filterHandRule11885, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyHandRule11885(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyHandRule11892()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x15006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyHandRule11892(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x3400000fu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0xfd230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyHandRule11892(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyHandRule11892(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule11892(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x3400000fu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0xfd230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyHandRule11892(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule11885, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyExtraDeckRule12059()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, -32768, matchesLevelMask, 0x0u, 0x1002u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, -1, matchesLevelMask, 0x11006000u, 0x1002u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 0, matchesLevelMask, 0xffffffffu, 0x1002u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 32767, matchesLevelMask, 0x80808080u, 0x1002u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 321, matchesLevelMask, 0xfu, 0x1002u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, -32768, matchesLevelMask, 0x51230060u, 0x1002u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 0, matchesLevelMask, 0x11006000u, 0x1002u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 32767, matchesLevelMask, 0xffffffffu, 0x1002u, 13))
        return false;
    prepare(9, 65535, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 321, matchesLevelMask, 0x80808080u, 0x4u, 805306610))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, -1, matchesLevelMask, 0x51230060u, 0x1002u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, -32768, matchesLevelMask, 0x80808080u, 0x1002u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, -1, matchesLevelMask, 0xfu, 0x1002u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule12059(&row, side, input) != reply ||
        !keyed(14, 321, matchesLevelMask, 0x0u, 0x1002u, -40959))
        return false;
    return true;
}

bool testApplyBanishedRule12163()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyBanishedRule12163(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, -1, filterBanishedRule12163, 0x11006000u, 0x41u, 1))
        return false;
    prepare(3, 65535, false);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, 32767, filterBanishedRule12163, 0x80808080u, 0x41u, 65535))
        return false;
    prepare(4, 5862, true);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, 321, filterBanishedRule12163, 0xfu, 0x41u, 305419896))
        return false;
    prepare(5, 7029, true);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, -32768, filterBanishedRule12163, 0x51230060u, 0x41u, 6))
        return false;
    prepare(7, 3522, false);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, 0, filterBanishedRule12163, 0x11006000u, 0x41u, 12))
        return false;
    prepare(8, 7029, true);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, 32767, filterBanishedRule12163, 0xffffffffu, 0x41u, 13))
        return false;
    prepare(11, 7029, false);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, -1, filterBanishedRule12163, 0x51230060u, 0x41u, 65536))
        return false;
    prepare(15, 65535, false);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, -32768, filterBanishedRule12163, 0x80808080u, 0x41u, 31))
        return false;
    prepare(16, 3522, true);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, -1, filterBanishedRule12163, 0xfu, 0x41u, 32))
        return false;
    prepare(18, 65535, true);
    applyBanishedRule12163(&row, side, input);
    if (!keyed(17, 32767, filterBanishedRule12163, 0x0u, 0x41u, 917503))
        return false;
    prepare(24, 65535, true);
    applyBanishedRule12163(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyExtraDeckRule12171()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, -32768, filterRouteRow7449, 0x0u, 0x80u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, -1, filterRouteRow7449, 0x11006000u, 0x80u, 257))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, 0, filterRouteRow7449, 0xffffffffu, 0x80u, 65280))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, 32767, filterRouteRow7449, 0x80808080u, 0x80u, 65281))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, 321, filterRouteRow7449, 0xfu, 0x80u, 30720))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, -32768, filterRouteRow7449, 0x51230060u, 0x80u, 1537))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, 0, filterRouteRow7449, 0x11006000u, 0x80u, 3073))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, 32767, filterRouteRow7449, 0xffffffffu, 0x80u, 3328))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, -1, filterRouteRow7449, 0x51230060u, 0x80u, 1))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, -32768, filterRouteRow7449, 0x80808080u, 0x80u, 7937))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, -1, filterRouteRow7449, 0xfu, 0x80u, 8192))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule12171(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(14, 321, filterRouteRow7449, 0x0u, 0x80u, 256))
        return false;
    return true;
}

bool testApplyGraveyardRule12203()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455, 0x220000u, 0x8u, -32768))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455, 0x11226000u, 0x8u, -1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10455, 0xffffffffu, 0x8u, 0))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10455, 0x80a28080u, 0x8u, 32767))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10455, 0x22000fu, 0x8u, 321))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455, 0x51230060u, 0x8u, -32768))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule10455, 0x11226000u, 0x8u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule10455, 0xffffffffu, 0x8u, 32767))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455, 0x51230060u, 0x8u, -1))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule10455, 0x80a28080u, 0x8u, -32768))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule10455, 0x22000fu, 0x8u, -1))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule12203(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule10455, 0x220000u, 0x8u, 321))
        return false;
    return true;
}

bool testApplyGraveyardRule12223()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule12223(&row, side, input);
    if (!unkeyed(16, -32768, filterGraveyardRule12223, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule12223(&row, side, input);
    if (!unkeyed(16, -1, filterGraveyardRule12223, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule12223(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyDeckRule12392()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, filterDeckRow7618, 0x0u, 0x4u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, filterDeckRow7618, 0x11006000u, 0x20u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, filterDeckRow7618, 0xffffffffu, 0x20u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, filterDeckRow7618, 0x80808080u, 0x20u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, filterDeckRow7618, 0xfu, 0x20u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, filterDeckRow7618, 0x51230060u, 0x20u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, filterDeckRow7618, 0x11006000u, 0x20u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, filterDeckRow7618, 0xffffffffu, 0x4u, 13))
        return false;
    prepare(9, 65535, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, filterDeckRow7618, 0x80808080u, 0x20u, 242))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, filterDeckRow7618, 0x51230060u, 0x4u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, filterDeckRow7618, 0x80808080u, 0x20u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, filterDeckRow7618, 0xfu, 0x4u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule12392(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, filterDeckRow7618, 0x0u, 0x20u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule12412()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule12412(&row, side, input);
    if (!unkeyed(16, -32768, nullptr, 0x0u, 0x8u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule12412(&row, side, input);
    if (!unkeyed(16, -1, nullptr, 0x11026000u, 0x8u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule12412(&row, side, input);
    if (!unkeyed(16, 0, nullptr, 0xffffffffu, 0x8u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule12412(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule12412(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule12412(&row, side, input);
    if (!unkeyed(16, -32768, nullptr, 0x512f0060u, 0x8u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule12412(&row, side, input);
    if (!unkeyed(16, 0, nullptr, 0x11186000u, 0x8u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule12412(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule12412(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule12412(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule12412(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule12412(&row, side, input);
    if (!unkeyed(16, 321, nullptr, 0xc0020000u, 0x8u))
        return false;
    return true;
}

bool testApplyGraveyardRule12440()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule12440(&row, side, input);
    if (!unkeyed(16, -1, nullptr, 0x11026000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule12440(&row, side, input);
    if (!unkeyed(16, 0, nullptr, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule12440(&row, side, input);
    if (!unkeyed(16, -32768, nullptr, 0x512f0060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule12440(&row, side, input);
    if (!unkeyed(16, 0, nullptr, 0x11186000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule12440(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule12440(&row, side, input);
    if (!unkeyed(16, 321, nullptr, 0xc0020000u, 0x0u))
        return false;
    return true;
}

bool testApplyHandRule12622()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule12622, 0x220000u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule12622, 0x11226000u, 0x0u, 285237248))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule12622, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule12622, 0x80a28080u, 0x0u, -2139062144))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule12622, 0x22000fu, 0x0u, 15))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule12622, 0x51230060u, 0x0u, 1361248352))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule12622, 0x11226000u, 0x0u, 285237248))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule12622, 0xffffffffu, 0x0u, -1))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule12622, 0x51230060u, 0x0u, 1361248352))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule12622, 0x80a28080u, 0x0u, -2139062144))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule12622, 0x22000fu, 0x0u, 15))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule12622(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule12622, 0x220000u, 0x0u, 0))
        return false;
    return true;
}

bool testApplyDeckRule12622()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule12622, 0x220000u, 0x10u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule12622, 0x11226000u, 0x10u, 285237248))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule12622, 0xffffffffu, 0x10u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule12622, 0x80a28080u, 0x10u, -2139062144))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule12622, 0x22000fu, 0x10u, 15))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule12622, 0x51230060u, 0x10u, 1361248352))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule12622, 0x11226000u, 0x10u, 285237248))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule12622, 0xffffffffu, 0x10u, -1))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule12622, 0x51230060u, 0x10u, 1361248352))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule12622, 0x80a28080u, 0x10u, -2139062144))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule12622, 0x22000fu, 0x10u, 15))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule12622(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule12622, 0x220000u, 0x10u, 0))
        return false;
    return true;
}

bool testApplyGraveyardRule12657()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -1, nullptr, 0x11026000u, 0x1000u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -32768, nullptr, 0x512f0060u, 0x1000u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 0, nullptr, 0x11186000u, 0x1000u))
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, 321, nullptr, 0x20000u, 0x1000u))
        return false;
    prepare(26, 7029, true);
    applyGraveyardRule12657(&row, side, static_cast<unsigned char>(input));
    if (!unkeyed(16, -1, nullptr, 0xffffffffu, 0x1000u))
        return false;
    return true;
}

bool testApplyGraveyardRule13490()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, -32768, filterGraveyardRule13490, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, -1, filterGraveyardRule13490, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, 0, filterGraveyardRule13490, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, 321, filterGraveyardRule13490, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, -32768, filterGraveyardRule13490, 0x51230060u, 0x8u))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, 32767, filterGraveyardRule13490, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, -1, filterGraveyardRule13490, 0xfu, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule13490(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(16, 321, filterGraveyardRule13490, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyDeckRule13534()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule13534, 0x0u, 0x0u, 65535))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -1, filterDeckRule13534, 0x11006000u, 0x0u, 98304))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 0, filterDeckRule13534, 0xffffffffu, 0x0u, -2))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule13534, 0x80808080u, 0x0u, -65536))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 321, filterDeckRule13534, 0xfu, 0x0u, 1450704903))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule13534, 0x51230060u, 0x0u, 425983))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 0, filterDeckRule13534, 0x11006000u, 0x0u, 819200))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 32767, filterDeckRule13534, 0xffffffffu, 0x0u, 917502))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -1, filterDeckRule13534, 0x51230060u, 0x0u, 32767))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -32768, filterDeckRule13534, 0x80808080u, 0x0u, 2031616))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, -1, filterDeckRule13534, 0xfu, 0x0u, 2097159))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule13534(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(15, 321, filterDeckRule13534, 0x0u, 0x0u, 1610743807))
        return false;
    return true;
}

bool testApplyDeckRule13991()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x0u, 0x4u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x11006000u, 0x4u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -65535, matchesLevelMask, 0xffffffffu, 0x4u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x80808080u, 0x4u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -4660, matchesLevelMask, 0xfu, 0x4u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x51230060u, 0x4u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x11006000u, 0x4u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0xffffffffu, 0x4u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, matchesLevelMask, 0x51230060u, 0x4u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0x80808080u, 0x4u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, matchesLevelMask, 0xfu, 0x4u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule13991(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -65535, matchesLevelMask, 0x0u, 0x4u, 24577))
        return false;
    return true;
}

bool testApplyGraveyardRule14118()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule14118(&row, side, input);
    if (!unkeyed(16, -32768, nullptr, 0x0u, 0x1000u))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule14118(&row, side, input);
    if (!unkeyed(16, -1, nullptr, 0x11006000u, 0x1000u))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule14118(&row, side, input);
    if (calls || !valid)
        return false;
    return true;
}

bool testApplyExtraDeckRule14124()
{
    twoWords = true;
    prepare(0, 65535, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule14124, 0x0u, 0x100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule14124, 0x11006000u, 0x100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule14124, 0xffffffffu, 0x100u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule14124, 0x80808080u, 0x100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule14124, 0xfu, 0x100u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule14124, 0x51230060u, 0x100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule14124, 0x11006000u, 0x100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule14124, 0xffffffffu, 0x100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule14124, 0x51230060u, 0x100u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule14124, 0x80808080u, 0x100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule14124, 0xfu, 0x100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule14124(&row, side, static_cast<unsigned short>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule14124, 0x0u, 0x100u, 24577))
        return false;
    return true;
}

bool testApplyDeckRule14206()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule14206, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule14206, 0x11006000u, 0x200u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule14206, 0xffffffffu, 0x200u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule14206, 0x80808080u, 0x200u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule14206, 0xfu, 0x0u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule14206, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, 0, filterDeckRule14206, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, 32767, filterDeckRule14206, 0xffffffffu, 0x200u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule14206, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, -32768, filterDeckRule14206, 0x80808080u, 0x200u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, -1, filterDeckRule14206, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule14206(&row, side, input) != reply ||
        !keyed(15, 321, filterDeckRule14206, 0x0u, 0x200u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule14316()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14316, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14316, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14316, 0xffffffffu, 0x8u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14316, 0x80808080u, 0x8u, 65535))
        return false;
    prepare(4, 14316, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14316, 0xfu, 0x9u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14316, 0x51230060u, 0x8u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14316, 0x11006000u, 0x8u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14316, 0xffffffffu, 0x8u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14316, 0x51230060u, 0x8u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14316, 0x80808080u, 0x8u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14316, 0xfu, 0x8u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule14316(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14316, 0x0u, 0x8u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule14775()
{
    twoWords = true;
    prepare(0, 65535, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14775, 0x0u, 0x8u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14775, 0x11006000u, 0x8u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14775, 0xffffffffu, 0x8u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14775, 0x80808080u, 0x8u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14775, 0xfu, 0x8u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14775, 0x51230060u, 0x8u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule14775, 0x11006000u, 0x8u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule14775, 0xffffffffu, 0x8u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14775, 0x51230060u, 0x8u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule14775, 0x80808080u, 0x8u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule14775, 0xfu, 0x8u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule14775(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule14775, 0x0u, 0x8u, -40959))
        return false;
    return true;
}

bool testApplyGraveyardRule15319()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRow11287, 0x0u, 0x8000u, 1024))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRow11287, 0x11006000u, 0x8000u, 1025))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRow11287, 0xffffffffu, 0x8000u, 1279))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRow11287, 0x80808080u, 0x8000u, 1279))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRow11287, 0xfu, 0x8000u, 1144))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRow11287, 0x51230060u, 0x8000u, 1030))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRow11287, 0x11006000u, 0x8000u, 1036))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRow11287, 0xffffffffu, 0x8000u, 1037))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRow11287, 0x51230060u, 0x8000u, 1024))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRow11287, 0x80808080u, 0x8000u, 1055))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRow11287, 0xfu, 0x8000u, 1056))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule15319(&row, side, static_cast<unsigned char>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRow11287, 0x0u, 0x8000u, 1025))
        return false;
    return true;
}

bool testApplyExtraDeckRule15850()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(2, 7029, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 0, matchesPropertyMask, 0xffffffffu, 0x0u, 254))
        return false;
    prepare(3, 65535, false);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 32767, matchesPropertyMask, 0x80808080u, 0x0u, 254))
        return false;
    prepare(4, 5862, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 321, matchesPropertyMask, 0xfu, 0x0u, 120))
        return false;
    prepare(5, 7029, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, -32768, matchesPropertyMask, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 0, matchesPropertyMask, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 32767, matchesPropertyMask, 0xffffffffu, 0x0u, 12))
        return false;
    prepare(11, 7029, false);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, -32768, matchesPropertyMask, 0x80808080u, 0x0u, 30))
        return false;
    prepare(16, 3522, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, -1, matchesPropertyMask, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(27, 65535, false);
    applyExtraDeckRule15850(&row, side, static_cast<unsigned>(input));
    if (!keyed(14, 0, matchesPropertyMask, 0x80808080u, 0x0u, 66))
        return false;
    return true;
}

bool testApplyExtraDeckRule16109()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -32768, matchesLevelMask, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -1, matchesLevelMask, 0x11006000u, 0x0u, 0))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 0, matchesLevelMask, 0xffffffffu, 0x0u, 8190))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 32767, matchesLevelMask, 0x80808080u, 0x0u, 8190))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 321, matchesLevelMask, 0xfu, 0x0u, 5752))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -32768, matchesLevelMask, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 0, matchesLevelMask, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 32767, matchesLevelMask, 0xffffffffu, 0x0u, 12))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -1, matchesLevelMask, 0x51230060u, 0x0u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -32768, matchesLevelMask, 0x80808080u, 0x0u, 30))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -1, matchesLevelMask, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule16109(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 321, matchesLevelMask, 0x0u, 0x0u, 0))
        return false;
    return true;
}

bool testApplyGraveyardRule16221()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule16221, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule16221, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule16221, 0xffffffffu, 0x0u, -268435457))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule16221, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule16221, 0xfu, 0x0u, 36984440))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule16221, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, 0, filterGraveyardRule16221, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, 32767, filterGraveyardRule16221, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule16221, 0x51230060u, 0x0u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, -32768, filterGraveyardRule16221, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, -1, filterGraveyardRule16221, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule16221(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(16, 321, filterGraveyardRule16221, 0x0u, 0x0u, -268476415))
        return false;
    return true;
}

bool testApplyGraveyardRule16264()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule16264, 0x0u, 0x0u, 108))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule16264, 0x11006000u, 0x0u, 849))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule16264, 0xffffffffu, 0x0u, 1590))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule16264, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule16264, 0xfu, 0x0u, 3072))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule16264, 0x51230060u, 0x0u, 3813))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule16264, 0x11006000u, 0x0u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule16264, 0xffffffffu, 0x0u, 6036))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule16264, 0x51230060u, 0x0u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule16264, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule16264, 0xfu, 0x0u, 11964))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule16264(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule16264, 0x0u, 0x0u, 17892))
        return false;
    return true;
}

bool testApplyGraveyardRule16329()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !unkeyed(16, -32768, filterGraveyardRule16329, 0x0u, 0x2000u))
        return false;
    prepare(1, 3522, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule16329Alternate, 0x11006000u, 0x2000u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule16329Alternate, 0xffffffffu, 0x2000u, -1))
        return false;
    prepare(3, 65535, false);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule16329Alternate, 0x80808080u, 0x2000u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule16329Alternate, 0xfu, 0x2000u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule16329Alternate, 0x51230060u, 0x2000u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, 0, filterGraveyardRule16329Alternate, 0x11006000u, 0x2000u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, 32767, filterGraveyardRule16329Alternate, 0xffffffffu, 0x2000u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule16329Alternate, 0x51230060u, 0x2000u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, -32768, filterGraveyardRule16329Alternate, 0x80808080u, 0x2000u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, -1, filterGraveyardRule16329Alternate, 0xfu, 0x2000u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyGraveyardRule16329(&row, side, input) != reply ||
        !keyed(16, 321, filterGraveyardRule16329Alternate, 0x0u, 0x2000u, -40959))
        return false;
    return true;
}

bool testApplyHandRule16394()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule16394(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, -1, filterDeckRow7618, 0x11006000u, 0x2u, 1))
        return false;
    prepare(2, 7029, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, 0, filterDeckRow7618, 0xffffffffu, 0x2u, 6))
        return false;
    prepare(3, 65535, false);
    applyHandRule16394(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, 321, filterDeckRow7618, 0xfu, 0x2u, 13))
        return false;
    prepare(5, 7029, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, -32768, filterDeckRow7618, 0x51230060u, 0x2u, 65535))
        return false;
    prepare(7, 3522, false);
    applyHandRule16394(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, 32767, filterDeckRow7618, 0xffffffffu, 0x2u, 6))
        return false;
    prepare(9, 65535, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, 321, filterDeckRow7618, 0x80808080u, 0x2u, 12))
        return false;
    prepare(11, 7029, false);
    applyHandRule16394(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule16394(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, -1, filterDeckRow7618, 0xfu, 0x2u, 13))
        return false;
    prepare(24, 65535, true);
    applyHandRule16394(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(29, 7029, true);
    applyHandRule16394(&row, side, input);
    if (!keyed(13, 321, filterDeckRow7618, 0x51230060u, 0x2u, 65535))
        return false;
    return true;
}

bool testApplyBanishedRule16514()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, -32768, filterBanishedRule16514, 0x580000u, 0x44u))
        return false;
    prepare(1, 3522, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, -1, filterBanishedRule16514, 0x11426000u, 0x44u))
        return false;
    prepare(2, 7029, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 0, filterBanishedRule16514, 0xffffffffu, 0x44u))
        return false;
    prepare(3, 65535, false);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 32767, filterBanishedRule16514, 0x80d88080u, 0x44u))
        return false;
    prepare(4, 5862, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 321, filterBanishedRule16514, 0x58000fu, 0x44u))
        return false;
    prepare(5, 7029, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, -32768, filterBanishedRule16514, 0x516f0060u, 0x44u))
        return false;
    prepare(7, 3522, false);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 0, filterBanishedRule16514, 0x11586000u, 0x44u))
        return false;
    prepare(8, 7029, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 32767, filterBanishedRule16514, 0xffffffffu, 0x44u))
        return false;
    prepare(11, 7029, false);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, -1, filterBanishedRule16514, 0x517b0060u, 0x44u))
        return false;
    prepare(15, 65535, false);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, -32768, filterBanishedRule16514, 0x80d88080u, 0x44u))
        return false;
    prepare(16, 3522, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, -1, filterBanishedRule16514, 0x58000fu, 0x44u))
        return false;
    prepare(24, 65535, true);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 321, filterBanishedRule16514, 0x580000u, 0x44u))
        return false;
    prepare(27, 65535, false);
    if (applyBanishedRule16514(&row, side, static_cast<unsigned short>(input)) != reply ||
        !unkeyed(17, 0, filterBanishedRule16514, 0x80d88080u, 0x44u))
        return false;
    return true;
}

bool testApplyHandRule16626()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule16626(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, -1, nullptr, 0x15006000u, 0x2u))
        return false;
    prepare(2, 7029, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, 0, nullptr, 0xffffffffu, 0x2u))
        return false;
    prepare(3, 65535, false);
    applyHandRule16626(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, 321, nullptr, 0x3400000fu, 0x2u))
        return false;
    prepare(5, 7029, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, -32768, nullptr, 0xfd230060u, 0x2u))
        return false;
    prepare(7, 3522, false);
    applyHandRule16626(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, 32767, nullptr, 0xffffffffu, 0x2u))
        return false;
    prepare(9, 65535, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, 321, nullptr, 0xb0808080u, 0x2u))
        return false;
    prepare(11, 7029, false);
    applyHandRule16626(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule16626(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, -1, nullptr, 0x3400000fu, 0x2u))
        return false;
    prepare(24, 65535, true);
    applyHandRule16626(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(29, 7029, true);
    applyHandRule16626(&row, side, input);
    if (!unkeyed(13, 321, nullptr, 0xfd230060u, 0x2u))
        return false;
    return true;
}

bool testApplyExtraDeckRule17428()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule17428, 0x900u, 0x2100u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule17428, 0x11006900u, 0x2100u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule17428, 0xffffffffu, 0x2100u, -536870913))
        return false;
    prepare(3, 65535, false);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule17428, 0x80808980u, 0x2100u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule17428, 0x90fu, 0x2100u, 305419896))
        return false;
    prepare(5, 7029, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule17428, 0x51230960u, 0x2100u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 0, filterExtraDeckRule17428, 0x11006900u, 0x2100u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 32767, filterExtraDeckRule17428, 0xffffffffu, 0x2100u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule17428, 0x51230960u, 0x2100u, 65536))
        return false;
    prepare(15, 65535, false);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -32768, filterExtraDeckRule17428, 0x80808980u, 0x2100u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, -1, filterExtraDeckRule17428, 0x90fu, 0x2100u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyExtraDeckRule17428(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(14, 321, filterExtraDeckRule17428, 0x900u, 0x2100u, -536911871))
        return false;
    return true;
}

bool testApplyHandRule17621()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16477, 0x0u, 0x0u))
        return false;
    prepare(1, 3522, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16477, 0x11006000u, 0x0u))
        return false;
    prepare(2, 7029, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16477, 0xffffffffu, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyHandRule17621(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16477, 0xfu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, -32768, filterHandRule16477, 0x51230060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyHandRule17621(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, 32767, filterHandRule16477, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyHandRule17621(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule17621(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, -1, filterHandRule16477, 0xfu, 0x0u))
        return false;
    prepare(17, 7029, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, 0, filterHandRule16477, 0x51230060u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyHandRule17621(&row, side, input);
    if (!unkeyed(13, 321, filterHandRule16477, 0x0u, 0x0u))
        return false;
    return true;
}

bool testApplyHandRule18727()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, -32768, nullptr, 0x3c000000u, 0x20u))
        return false;
    prepare(1, 3522, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, -1, nullptr, 0x3d806000u, 0x20u))
        return false;
    prepare(2, 7029, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, 0, nullptr, 0xffffffffu, 0x20u))
        return false;
    prepare(3, 65535, false);
    applyHandRule18727(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, 321, nullptr, 0x3e00000fu, 0x20u))
        return false;
    prepare(5, 7029, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, -32768, nullptr, 0x7fa30060u, 0x20u))
        return false;
    prepare(7, 3522, false);
    applyHandRule18727(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, 32767, nullptr, 0xffffffffu, 0x20u))
        return false;
    prepare(11, 7029, false);
    applyHandRule18727(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule18727(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, -1, nullptr, 0x4400000fu, 0x20u))
        return false;
    prepare(17, 7029, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, 0, nullptr, 0x55a30060u, 0x20u))
        return false;
    prepare(24, 65535, true);
    applyHandRule18727(&row, side, input);
    if (!unkeyed(13, 321, nullptr, 0x48000000u, 0x20u))
        return false;
    return true;
}

bool testApplyDeckRule18734()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(2, 7029, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(3, 65535, false);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(5, 7029, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(7, 3522, false);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(10, 3522, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (!keyed(15, -32768, filterDeckRow7618, 0x380000fu, 0x4u, 17))
        return false;
    prepare(11, 7029, false);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (!keyed(15, -1, filterDeckRow7618, 0x51a30060u, 0x4u, 0))
        return false;
    prepare(15, 65535, false);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(24, 65535, true);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (calls || !valid)
        return false;
    prepare(27, 65535, false);
    applyDeckRule18734(&row, side, static_cast<unsigned>(input));
    if (!keyed(15, 0, filterDeckRow7618, 0x81808080u, 0x4u, 66))
        return false;
    return true;
}

bool testApplyHandRule19220()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, -32768, matchesPropertyMask, 0x0u, 0x20u, 52))
        return false;
    prepare(1, 3522, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, -1, matchesPropertyMask, 0x11006000u, 0x20u, 0))
        return false;
    prepare(2, 7029, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, 0, matchesPropertyMask, 0xffffffffu, 0x20u, 0))
        return false;
    prepare(3, 65535, false);
    applyHandRule19220(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, 321, matchesPropertyMask, 0xfu, 0x20u, 0))
        return false;
    prepare(5, 7029, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, -32768, matchesPropertyMask, 0x51230060u, 0x20u, 0))
        return false;
    prepare(7, 3522, false);
    applyHandRule19220(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, 32767, matchesPropertyMask, 0xffffffffu, 0x20u, 0))
        return false;
    prepare(11, 7029, false);
    applyHandRule19220(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyHandRule19220(&row, side, input);
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, -1, matchesPropertyMask, 0xfu, 0x20u, 0))
        return false;
    prepare(17, 7029, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, 0, matchesPropertyMask, 0x51230060u, 0x20u, 0))
        return false;
    prepare(24, 65535, true);
    applyHandRule19220(&row, side, input);
    if (!keyed(13, 321, matchesPropertyMask, 0x0u, 0x20u, 52))
        return false;
    return true;
}

bool testApplyDeckRule19362()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(1, 3522, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -1, filterDeckRule19362, 0x11426000u, 0x0u))
        return false;
    prepare(3, 65535, false);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 32767, filterDeckRule19362, 0x80d88080u, 0x0u))
        return false;
    prepare(4, 5862, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 321, filterDeckRule19362, 0x58000fu, 0x0u))
        return false;
    prepare(5, 7029, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -32768, filterDeckRule19362, 0x516f0060u, 0x0u))
        return false;
    prepare(7, 3522, false);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 0, filterDeckRule19362, 0x11586000u, 0x0u))
        return false;
    prepare(8, 7029, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 32767, filterDeckRule19362, 0xffffffffu, 0x0u))
        return false;
    prepare(11, 7029, false);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -32768, filterDeckRule19362, 0x80d88080u, 0x0u))
        return false;
    prepare(16, 3522, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, -1, filterDeckRule19362, 0x58000fu, 0x0u))
        return false;
    prepare(18, 65535, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 32767, filterDeckRule19362, 0x580000u, 0x0u))
        return false;
    prepare(24, 65535, true);
    applyDeckRule19362(&row, side, static_cast<unsigned short>(input));
    if (!unkeyed(15, 321, filterDeckRule19362, 0x580000u, 0x0u))
        return false;
    return true;
}

bool testApplyHandRule22072()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule22072, 0x0u, 0x0u, 1))
        return false;
    prepare(1, 3522, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule22072, 0x11006000u, 0x0u, 0))
        return false;
    prepare(2, 7029, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule22072, 0xffffffffu, 0x0u, 1))
        return false;
    prepare(3, 65535, false);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule22072, 0x80808080u, 0x0u, 0))
        return false;
    prepare(4, 5862, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule22072, 0xfu, 0x0u, 1))
        return false;
    prepare(5, 7029, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule22072, 0x51230060u, 0x0u, 0))
        return false;
    prepare(7, 3522, false);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, 0, filterHandRule22072, 0x11006000u, 0x0u, 0))
        return false;
    prepare(8, 7029, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, 32767, filterHandRule22072, 0xffffffffu, 0x0u, 1))
        return false;
    prepare(11, 7029, false);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule22072, 0x51230060u, 0x0u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, -32768, filterHandRule22072, 0x80808080u, 0x0u, 0))
        return false;
    prepare(16, 3522, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, -1, filterHandRule22072, 0xfu, 0x0u, 1))
        return false;
    prepare(24, 65535, true);
    if (applyHandRule22072(&row, side, input) != reply ||
        !keyed(13, 321, filterHandRule22072, 0x0u, 0x0u, 1))
        return false;
    return true;
}

bool testApplyGraveyardRule22075()
{
    twoWords = false;
    prepare(0, 65535, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, -32768, filterGraveyardRule22075, 0x0u, 0x4u, 0))
        return false;
    prepare(1, 3522, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, -1, filterGraveyardRule22075, 0x11006000u, 0x4u, 1))
        return false;
    prepare(2, 7029, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, 0, filterGraveyardRule22075, 0xffffffffu, 0x4u, 255))
        return false;
    prepare(3, 65535, false);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(4, 5862, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, 321, filterGraveyardRule22075, 0xfu, 0x4u, 120))
        return false;
    prepare(5, 7029, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, -32768, filterGraveyardRule22075, 0x51230060u, 0x4u, 6))
        return false;
    prepare(7, 3522, false);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(8, 7029, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, 32767, filterGraveyardRule22075, 0xffffffffu, 0x4u, 13))
        return false;
    prepare(11, 7029, false);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(15, 65535, false);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (calls || !valid)
        return false;
    prepare(16, 3522, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, -1, filterGraveyardRule22075, 0xfu, 0x4u, 32))
        return false;
    prepare(17, 7029, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, 0, filterGraveyardRule22075, 0x51230060u, 0x4u, 255))
        return false;
    prepare(24, 65535, true);
    applyGraveyardRule22075(&row, side, static_cast<unsigned char>(input));
    if (!keyed(16, 321, filterGraveyardRule22075, 0x0u, 0x4u, 1))
        return false;
    return true;
}

bool testApplyDeckRule22579()
{
    twoWords = false;
    prepare(0, 65535, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, differentSelectionKey, 0x0u, 0x0u, 0))
        return false;
    prepare(1, 3522, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, differentSelectionKey, 0x11006000u, 0x0u, 1))
        return false;
    prepare(2, 7029, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, differentSelectionKey, 0xffffffffu, 0xfe000000u, 65535))
        return false;
    prepare(3, 65535, false);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, differentSelectionKey, 0x80808080u, 0x0u, 65535))
        return false;
    prepare(4, 5862, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, differentSelectionKey, 0xfu, 0x68000000u, 22136))
        return false;
    prepare(5, 7029, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, differentSelectionKey, 0x51230060u, 0x0u, 6))
        return false;
    prepare(7, 3522, false);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 0, differentSelectionKey, 0x11006000u, 0x0u, 12))
        return false;
    prepare(8, 7029, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 32767, differentSelectionKey, 0xffffffffu, 0x0u, 13))
        return false;
    prepare(11, 7029, false);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, differentSelectionKey, 0x51230060u, 0x2000000u, 0))
        return false;
    prepare(15, 65535, false);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -32768, differentSelectionKey, 0x80808080u, 0x0u, 31))
        return false;
    prepare(16, 3522, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, -1, differentSelectionKey, 0xfu, 0x0u, 32))
        return false;
    prepare(24, 65535, true);
    if (applyDeckRule22579(&row, side, static_cast<unsigned>(input)) != reply ||
        !keyed(15, 321, differentSelectionKey, 0x0u, 0xfe000000u, 24577))
        return false;
    return true;
}
}

extern "C" __declspec(dllexport) int runRulesTests() noexcept
{
    int failures = 0;
    if (!testApplyGraveyardRule8527())
        ++failures;
    if (!testApplyGraveyardRule9583())
        ++failures;
    if (!testApplyDeckRule9907())
        ++failures;
    if (!testApplyGraveyardRule10440())
        ++failures;
    if (!testApplyExtraDeckRule11549())
        ++failures;
    if (!testApplyDeckRule11549())
        ++failures;
    if (!testApplyGraveyardRule11915())
        ++failures;
    if (!testApplyDeckRule12563())
        ++failures;
    if (!testApplyBanishedRule12590())
        ++failures;
    if (!testApplyExtraDeckRule13851())
        ++failures;
    if (!testApplyGraveyardRule14023())
        ++failures;
    if (!testApplyDeckRule15473())
        ++failures;
    if (!testApplyGraveyardRule15860())
        ++failures;
    if (!testApplyExtraDeckRule16095())
        ++failures;
    if (!testApplyGraveyardRule18201())
        ++failures;
    if (!testApplyExtraDeckRule9066())
        ++failures;
    if (!testApplyExtraDeckRule10292())
        ++failures;
    if (!testApplyExtraDeckRule11188())
        ++failures;
    if (!testApplyExtraDeckRule12088())
        ++failures;
    if (!testApplyExtraDeckRule12715())
        ++failures;
    if (!testApplyExtraDeckRule13432())
        ++failures;
    if (!testApplyExtraDeckRule13625())
        ++failures;
    if (!testApplyExtraDeckRule13864())
        ++failures;
    if (!testApplyExtraDeckRule14679())
        ++failures;
    if (!testApplyExtraDeckRule15286())
        ++failures;
    if (!testApplyBanishedRule18221())
        ++failures;
    if (!testApplyExtraDeckRule22929())
        ++failures;
    if (!testApplyExtraDeckRule23526())
        ++failures;
    if (!testApplyGraveyardRule3753())
        ++failures;
    if (!testApplyGraveyardRule4923())
        ++failures;
    if (!testApplyGraveyardRule4965())
        ++failures;
    if (!testApplyGraveyardRule5606())
        ++failures;
    if (!testApplyBanishedRule5846())
        ++failures;
    if (!testApplyGraveyardRule6644())
        ++failures;
    if (!testApplyExtraDeckRule8576())
        ++failures;
    if (!testApplyExtraDeckRule9093())
        ++failures;
    if (!testApplyGraveyardRule21667())
        ++failures;
    if (!testApplyHandRule6347())
        ++failures;
    if (!testApplyHandRule13782())
        ++failures;
    if (!testApplyHandRule15309())
        ++failures;
    if (!testApplyHandRule16397())
        ++failures;
    if (!testApplyHandRule16477())
        ++failures;
    if (!testApplyHandRule16999())
        ++failures;
    if (!testApplyHandRule18207())
        ++failures;
    if (!testApplyHandRule19157())
        ++failures;
    if (!testApplyExtraDeckRule6901())
        ++failures;
    if (!testApplyExtraDeckRule10405())
        ++failures;
    if (!testApplyExtraDeckRule13985())
        ++failures;
    if (!testApplyExtraDeckRule11410())
        ++failures;
    if (!testApplyExtraDeckRule11841())
        ++failures;
    if (!testApplyExtraDeckRule13991())
        ++failures;
    if (!testApplyExtraDeckRule17105())
        ++failures;
    if (!testApplyGraveyardRule7555())
        ++failures;
    if (!testApplyGraveyardRule12894())
        ++failures;
    if (!testApplyExtraDeckRule17469())
        ++failures;
    if (!testApplyDeckRule18431())
        ++failures;
    if (!testApplyGraveyardRule18619())
        ++failures;
    if (!testApplyExtraDeckRule18668())
        ++failures;
    if (!testApplyGraveyardRule18954())
        ++failures;
    if (!testApplyBanishedRule12435())
        ++failures;
    if (!testApplyBanishedRule12435Alternate())
        ++failures;
    if (!testApplyExtraDeckRule16237())
        ++failures;
    if (!testApplyExtraDeckRule16256())
        ++failures;
    if (!testApplyExtraDeckRule18675())
        ++failures;
    if (!testApplyBanishedRule19921())
        ++failures;
    if (!testApplyBanishedRule20290())
        ++failures;
    if (!testApplyDeckRule13782())
        ++failures;
    if (!testApplyGraveyardRule16226())
        ++failures;
    if (!testApplyGraveyardRule16427())
        ++failures;
    if (!testApplyDeckRule20289())
        ++failures;
    if (!testApplyGraveyardRule20535())
        ++failures;
    if (!testApplyDeckRule20597())
        ++failures;
    if (!testApplyDeckRule23146())
        ++failures;
    if (!testApplyHandRule13853())
        ++failures;
    if (!testApplyHandRule13865())
        ++failures;
    if (!testApplyHandRule14221())
        ++failures;
    if (!testApplyHandRule14641())
        ++failures;
    if (!testApplyHandRule14642())
        ++failures;
    if (!testApplyHandRule21798())
        ++failures;
    if (!testApplyHandRule3731())
        ++failures;
    if (!testApplyHandRule11091())
        ++failures;
    if (!testApplyHandRule12757())
        ++failures;
    if (!testApplyHandRule15853())
        ++failures;
    if (!testApplyHandRule20321())
        ++failures;
    if (!testApplyGraveyardRule8449())
        ++failures;
    if (!testApplyDeckRule11298())
        ++failures;
    if (!testApplyExtraDeckRule12939())
        ++failures;
    if (!testApplyGraveyardRule15612())
        ++failures;
    if (!testApplyGraveyardRule17134())
        ++failures;
    if (!testApplyHandRule10576())
        ++failures;
    if (!testApplyHandRule15768())
        ++failures;
    if (!testApplyHandRule16477Alternate())
        ++failures;
    if (!testApplyHandRule17434())
        ++failures;
    if (!testApplyHandRule18813())
        ++failures;
    if (!testApplyGraveyardRule10455())
        ++failures;
    if (!testApplyGraveyardRule10455Alternate())
        ++failures;
    if (!testApplyGraveyardRule14992())
        ++failures;
    if (!testApplyGraveyardRule15973())
        ++failures;
    if (!testApplyDeckRule10798())
        ++failures;
    if (!testApplyExtraDeckRule11437())
        ++failures;
    if (!testApplyExtraDeckRule13184())
        ++failures;
    if (!testApplyExtraDeckRule22566())
        ++failures;
    if (!testApplyGraveyardRule13170())
        ++failures;
    if (!testApplyDeckRule17757())
        ++failures;
    if (!testApplyGraveyardRule18511())
        ++failures;
    if (!testApplyGraveyardRule18532())
        ++failures;
    if (!testApplyHandRule13478())
        ++failures;
    if (!testApplyHandRule14678())
        ++failures;
    if (!testApplyHandRule15497())
        ++failures;
    if (!testApplyHandRule15973())
        ++failures;
    if (!testApplyGraveyardRule17955())
        ++failures;
    if (!testApplyGraveyardRule18375())
        ++failures;
    if (!testApplyGraveyardRule18375Alternate())
        ++failures;
    if (!testApplyGraveyardRule20784())
        ++failures;
    if (!testApplyGraveyardRule3689())
        ++failures;
    if (!testApplyGraveyardRule10234())
        ++failures;
    if (!testApplyGraveyardRule16037())
        ++failures;
    if (!testApplyDeckRule10023())
        ++failures;
    if (!testApplyDeckRule12684())
        ++failures;
    if (!testApplyGraveyardRule19627())
        ++failures;
    if (!testApplyDeckRule7107())
        ++failures;
    if (!testApplyGraveyardRule9448())
        ++failures;
    if (!testApplyDeckRule7506())
        ++failures;
    if (!testApplyDeckRule18494())
        ++failures;
    if (!testApplyGraveyardRule8664())
        ++failures;
    if (!testApplyGraveyardRule8943())
        ++failures;
    if (!testApplyDeckRule9450())
        ++failures;
    if (!testApplyDeckRule12661())
        ++failures;
    if (!testApplyGraveyardRule11743())
        ++failures;
    if (!testApplyGraveyardRule12804())
        ++failures;
    if (!testApplyExtraDeckRule11885())
        ++failures;
    if (!testApplyExtraDeckRule11892())
        ++failures;
    if (!testApplyGraveyardRule13571())
        ++failures;
    if (!testApplyGraveyardRule14286())
        ++failures;
    if (!testApplyDeckRule15023())
        ++failures;
    if (!testApplyDeckRule16301())
        ++failures;
    if (!testApplyHandRule15023())
        ++failures;
    if (!testApplyHandRule19192())
        ++failures;
    if (!testApplyDeckRule4852())
        ++failures;
    if (!testApplyDeckRule5131())
        ++failures;
    if (!testApplyHandRule6281())
        ++failures;
    if (!testApplyDeckRule8378())
        ++failures;
    if (!testApplyDeckRule6951())
        ++failures;
    if (!testApplyDeckRule7282())
        ++failures;
    if (!testApplyGraveyardRule7649())
        ++failures;
    if (!testApplyDeckRule8055())
        ++failures;
    if (!testApplyGraveyardRule8198())
        ++failures;
    if (!testApplyExtraDeckRule9068())
        ++failures;
    if (!testApplyExtraDeckRule9118())
        ++failures;
    if (!testApplyGraveyardRule10223())
        ++failures;
    if (!testApplyExtraDeckRule10326())
        ++failures;
    if (!testApplyGraveyardRule10408())
        ++failures;
    if (!testApplyDeckRule10699())
        ++failures;
    if (!testApplyHandRule10831())
        ++failures;
    if (!testApplyExtraDeckRule11107())
        ++failures;
    if (!testApplyGraveyardRule11609())
        ++failures;
    if (!testApplyGraveyardRule11610())
        ++failures;
    if (!testApplyExtraDeckRule11683())
        ++failures;
    if (!testApplyExtraDeckRule11843())
        ++failures;
    if (!testApplyHandRule11885())
        ++failures;
    if (!testApplyHandRule11892())
        ++failures;
    if (!testApplyExtraDeckRule12059())
        ++failures;
    if (!testApplyBanishedRule12163())
        ++failures;
    if (!testApplyExtraDeckRule12171())
        ++failures;
    if (!testApplyGraveyardRule12203())
        ++failures;
    if (!testApplyGraveyardRule12223())
        ++failures;
    if (!testApplyDeckRule12392())
        ++failures;
    if (!testApplyGraveyardRule12412())
        ++failures;
    if (!testApplyGraveyardRule12440())
        ++failures;
    if (!testApplyHandRule12622())
        ++failures;
    if (!testApplyDeckRule12622())
        ++failures;
    if (!testApplyGraveyardRule12657())
        ++failures;
    if (!testApplyGraveyardRule13490())
        ++failures;
    if (!testApplyDeckRule13534())
        ++failures;
    if (!testApplyDeckRule13991())
        ++failures;
    if (!testApplyGraveyardRule14118())
        ++failures;
    if (!testApplyExtraDeckRule14124())
        ++failures;
    if (!testApplyDeckRule14206())
        ++failures;
    if (!testApplyGraveyardRule14316())
        ++failures;
    if (!testApplyGraveyardRule14775())
        ++failures;
    if (!testApplyGraveyardRule15319())
        ++failures;
    if (!testApplyExtraDeckRule15850())
        ++failures;
    if (!testApplyExtraDeckRule16109())
        ++failures;
    if (!testApplyGraveyardRule16221())
        ++failures;
    if (!testApplyGraveyardRule16264())
        ++failures;
    if (!testApplyGraveyardRule16329())
        ++failures;
    if (!testApplyHandRule16394())
        ++failures;
    if (!testApplyBanishedRule16514())
        ++failures;
    if (!testApplyHandRule16626())
        ++failures;
    if (!testApplyExtraDeckRule17428())
        ++failures;
    if (!testApplyHandRule17621())
        ++failures;
    if (!testApplyHandRule18727())
        ++failures;
    if (!testApplyDeckRule18734())
        ++failures;
    if (!testApplyHandRule19220())
        ++failures;
    if (!testApplyDeckRule19362())
        ++failures;
    if (!testApplyHandRule22072())
        ++failures;
    if (!testApplyGraveyardRule22075())
        ++failures;
    if (!testApplyDeckRule22579())
        ++failures;
    return failures;
}
