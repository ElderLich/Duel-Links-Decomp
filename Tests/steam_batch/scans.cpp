#include "scans.hpp"

// Each function address is compared by identity. Neither the row predicate
// nor the supplied fixed predicate should run inside these wrappers.
namespace
{
using namespace steam_scans;
SelectionRow row{};
int side;
int input;
int reply;
int expectedZone;
int expectedMode;
int expectedKey;
CandidateTest expectedPredicate;
int calls;
bool valid;

int unexpected(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return -1;
}

int record(int zone, int player, int id, int variant, CandidateTest test,
           int* key, unsigned mask, int mode)
{
    ++calls;
    valid = valid && player == side && zone == expectedZone && test == expectedPredicate &&
            mode == expectedMode && id == 63571 && variant == -321 && key &&
            *key == expectedKey && mask == row.mask;
    if (key)
        *key = 113;
    return reply;
}
}

namespace steam_callbacks
{
extern "C" int scanDeck(int player, int id, int variant, CandidateTest test,
                        int* key, unsigned mask, int mode) noexcept
{
    return record(15, player, id, variant, test, key, mask, mode);
}

extern "C" int scanGraveyard(int player, int id, int variant, CandidateTest test,
                             int* key, unsigned mask, int mode) noexcept
{
    return record(16, player, id, variant, test, key, mask, mode);
}
}

namespace steam_scans
{
extern "C" int deckIdentityRule(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 1;
}

extern "C" int differentSelectionKey(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 2;
}

extern "C" int filterDeckRow10953(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 3;
}

extern "C" int filterDeckRow11364(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 4;
}

extern "C" int filterDeckRow11596(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 5;
}

extern "C" int filterDeckRow12808(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 6;
}

extern "C" int filterDeckRow12944(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 7;
}

extern "C" int filterDeckRow12978(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 8;
}

extern "C" int filterDeckRow13965(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 9;
}

extern "C" int filterDeckRow14309(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 10;
}

extern "C" int filterDeckRow15407(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 11;
}

extern "C" int filterDeckRow15522(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 12;
}

extern "C" int filterDeckRow15532(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 13;
}

extern "C" int filterDeckRow16089(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 14;
}

extern "C" int filterDeckRow16266(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 15;
}

extern "C" int filterDeckRow16550(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 16;
}

extern "C" int filterDeckRow16555(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 17;
}

extern "C" int filterDeckRow16823Mode0(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 18;
}

extern "C" int filterDeckRow16823Mode4(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 19;
}

extern "C" int filterDeckRow17626(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 20;
}

extern "C" int filterDeckRow18791(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 21;
}

extern "C" int filterDeckRow19189(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 22;
}

extern "C" int filterDeckRow20282Mode0(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 23;
}

extern "C" int filterDeckRow20289(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 24;
}

extern "C" int filterDeckRow21163(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 25;
}

extern "C" int filterDeckRow7618(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 26;
}

extern "C" int filterDeckRow9341(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 27;
}

extern "C" int filterGraveyardRow10277(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 28;
}

extern "C" int filterGraveyardRow10289(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 29;
}

extern "C" int filterGraveyardRow10308(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 30;
}

extern "C" int filterGraveyardRow10374(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 31;
}

extern "C" int filterGraveyardRow10398(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 32;
}

extern "C" int filterGraveyardRow10415(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 33;
}

extern "C" int filterGraveyardRow10474(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 34;
}

extern "C" int filterGraveyardRow10797(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 35;
}

extern "C" int filterGraveyardRow11035(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 36;
}

extern "C" int filterGraveyardRow11287(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 37;
}

extern "C" int filterGraveyardRow11418(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 38;
}

extern "C" int filterGraveyardRow11929(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 39;
}

extern "C" int filterGraveyardRow12168(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 40;
}

extern "C" int filterGraveyardRow13584(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 41;
}

extern "C" int filterGraveyardRow13677(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 42;
}

extern "C" int filterGraveyardRow14119(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 43;
}

extern "C" int filterGraveyardRow14175(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 44;
}

extern "C" int filterGraveyardRow14372(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 45;
}

extern "C" int filterGraveyardRow14989(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 46;
}

extern "C" int filterGraveyardRow15312Mode0(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 47;
}

extern "C" int filterGraveyardRow15515(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 48;
}

extern "C" int filterGraveyardRow15586(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 49;
}

extern "C" int filterGraveyardRow16155(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 50;
}

extern "C" int filterGraveyardRow16174(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 51;
}

extern "C" int filterGraveyardRow16206(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 52;
}

extern "C" int filterGraveyardRow16211(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 53;
}

extern "C" int filterGraveyardRow16295(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 54;
}

extern "C" int filterGraveyardRow16377(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 55;
}

extern "C" int filterGraveyardRow16537(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 56;
}

extern "C" int filterGraveyardRow16801(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 57;
}

extern "C" int filterGraveyardRow17267(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 58;
}

extern "C" int filterGraveyardRow17626(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 59;
}

extern "C" int filterGraveyardRow17846(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 60;
}

extern "C" int filterGraveyardRow18745(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 61;
}

extern "C" int filterGraveyardRow18773(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 62;
}

extern "C" int filterGraveyardRow18960(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 63;
}

extern "C" int filterGraveyardRow19489Mode0(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 64;
}

extern "C" int filterGraveyardRow19701(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 65;
}

extern "C" int filterGraveyardRow19749Mode0(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 66;
}

extern "C" int filterGraveyardRow19751(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 67;
}

extern "C" int filterGraveyardRow20104(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 68;
}

extern "C" int filterGraveyardRow21037(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 69;
}

extern "C" int filterGraveyardRow21595(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 70;
}

extern "C" int filterGraveyardRow22559(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 71;
}

extern "C" int filterGraveyardRow22723(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 72;
}

extern "C" int filterGraveyardRow23298(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 73;
}

extern "C" int filterGraveyardRow3602(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 74;
}

extern "C" int filterGraveyardRow3797(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 75;
}

extern "C" int filterGraveyardRow5366(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 76;
}

extern "C" int filterGraveyardRow6615(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 77;
}

extern "C" int filterGraveyardRow7054(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 78;
}

extern "C" int filterGraveyardRow8296(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 79;
}

extern "C" int filterGraveyardRow8543(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 80;
}

extern "C" int filterGraveyardRow8806(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 81;
}

extern "C" int matchesLevelMask(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    valid = false;
    return 82;
}


}

namespace
{
void expect(CandidateTest predicate, int zone, int mode, int parameter)
{
    expectedPredicate = predicate;
    expectedZone = zone;
    expectedMode = mode;
    expectedKey = parameter;
    calls = 0;
    valid = true;
}

bool passed(int result)
{
    return result == reply && valid && calls == 1;
}

int failedChecks()
{
    int failures = 0;
    const unsigned short word = static_cast<unsigned short>(input);
    expect(filterGraveyardRow3602, 16, 0, input);
    if (!passed(scanGraveyardRow3602(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow5366, 16, 8, input);
    if (!passed(scanGraveyardRow5366(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow16155, 16, 8192, input);
    if (!passed(scanGraveyardRow16155(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow8296, 16, 4096, input);
    if (!passed(scanGraveyardRow8296(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow8543, 16, 4096, input);
    if (!passed(scanGraveyardRow8543(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow3797, 16, 0, input);
    if (!passed(scanGraveyardRow3797(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow8806, 16, 32768, input);
    if (!passed(scanGraveyardRow8806(&row, side, input)))
        ++failures;
    expect(filterDeckRow9341, 15, 4, input);
    if (!passed(scanDeckRow9341(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10277, 16, 8, input);
    if (!passed(scanGraveyardRow10277(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10289, 16, 8, input);
    if (!passed(scanGraveyardRow10289(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10308, 16, 0, input);
    if (!passed(scanGraveyardRow10308(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10398, 16, 4096, input);
    if (!passed(scanGraveyardRow10398(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10415, 16, 8, input);
    if (!passed(scanGraveyardRow10415(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10474, 16, 32768, input);
    if (!passed(scanGraveyardRow10474(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow10797, 16, 32768, input);
    if (!passed(scanGraveyardRow10797(&row, side, input)))
        ++failures;
    expect(filterDeckRow10953, 15, 0, input);
    if (!passed(scanDeckRow10953(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow11035, 16, 8, input);
    if (!passed(scanGraveyardRow11035(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow11287, 16, 0, input);
    if (!passed(scanGraveyardRow11287(&row, side, input)))
        ++failures;
    expect(filterDeckRow11364, 15, 4, input);
    if (!passed(scanDeckRow11364(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow3797, 16, 4096, input);
    if (!passed(scanGraveyardRow11368(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow11418, 16, 4096, input);
    if (!passed(scanGraveyardRow11418(&row, side, input)))
        ++failures;
    expect(filterDeckRow11596, 15, 16, input);
    if (!passed(scanDeckRow11596(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow11929, 16, 12, input);
    if (!passed(scanGraveyardRow11929(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow8806, 15, 128, input);
    if (!passed(scanDeckRow12586(&row, side, input)))
        ++failures;
    expect(filterDeckRow12808, 15, 0, input);
    if (!passed(scanDeckRow12808(&row, side, input)))
        ++failures;
    expect(filterDeckRow12944, 15, 0, input);
    if (!passed(scanDeckRow12944(&row, side, input)))
        ++failures;
    expect(filterDeckRow12978, 15, 0, input);
    if (!passed(scanDeckRow12978(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow3797, 16, 8, input);
    if (!passed(scanGraveyardRow13042(&row, side, input)))
        ++failures;
    expect(matchesLevelMask, 16, 4096, input);
    if (!passed(scanGraveyardRow13155(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow6615, 16, 8, input);
    if (!passed(scanGraveyardRow6615(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow13584, 16, 0, input);
    if (!passed(scanGraveyardRow13584(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow13677, 16, 1, input);
    if (!passed(scanGraveyardRow13677(&row, side, input)))
        ++failures;
    expect(filterDeckRow13965, 15, 0, input);
    if (!passed(scanDeckRow13965(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow14119, 16, 0, input);
    if (!passed(scanGraveyardRow14119(&row, side, input)))
        ++failures;
    expect(filterDeckRow14309, 15, 516, input);
    if (!passed(scanDeckRow14309(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow14372, 16, 4096, input);
    if (!passed(scanGraveyardRow14372(&row, side, input)))
        ++failures;
    expect(deckIdentityRule, 15, 4, input);
    if (!passed(scanDeckRow9949(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow14989, 16, 8, input);
    if (!passed(scanGraveyardRow14989(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow15312Mode0, 16, 0, input);
    if (!passed(scanGraveyardRow15312(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow15515, 16, 4096, input);
    if (!passed(scanGraveyardRow15515(&row, side, input)))
        ++failures;
    expect(filterDeckRow15522, 15, 4, input);
    if (!passed(scanDeckRow15522(&row, side, input)))
        ++failures;
    expect(filterDeckRow15532, 15, 4, input);
    if (!passed(scanDeckRow15532(&row, side, input)))
        ++failures;
    expect(filterDeckRow16089, 15, 4, input);
    if (!passed(scanDeckRow16089(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow16174, 16, 0, input);
    if (!passed(scanGraveyardRow16174(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow16211, 16, 0, input);
    if (!passed(scanGraveyardRow16211(&row, side, input)))
        ++failures;
    expect(filterDeckRow16266, 15, 0, input);
    if (!passed(scanDeckRow16266(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow16295, 16, 12, input);
    if (!passed(scanGraveyardRow16295(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow16537, 16, 8, input);
    if (!passed(scanGraveyardRow16537(&row, side, input)))
        ++failures;
    expect(filterDeckRow16550, 15, 0, input);
    if (!passed(scanDeckRow16550(&row, side, input)))
        ++failures;
    expect(filterDeckRow16555, 15, 0, input);
    if (!passed(scanDeckRow16555(&row, side, input)))
        ++failures;
    expect(filterDeckRow17626, 15, 4, input);
    if (!passed(scanDeckRow17626(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow17846, 16, 1, input);
    if (!passed(scanGraveyardRow17846(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow18773, 16, 0, input);
    if (!passed(scanGraveyardRow18773(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow18960, 16, 0, input);
    if (!passed(scanGraveyardRow18960(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow19701, 16, 8, input);
    if (!passed(scanGraveyardRow19701(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow20104, 16, 0, input);
    if (!passed(scanGraveyardRow20104(&row, side, input)))
        ++failures;
    expect(filterGraveyardRow21037, 16, 8192, input);
    if (!passed(scanGraveyardRow21037(&row, side, input)))
        ++failures;
    expect(filterDeckRow21163, 15, 0, input);
    if (!passed(scanDeckRow21163(&row, side, input)))
        ++failures;
    expect(differentSelectionKey, 16, 0, word);
    if (!passed(scanGraveyardRow5449(&row, side, word)))
        ++failures;
    expect(differentSelectionKey, 16, 8, word);
    if (!passed(scanGraveyardRow6439(&row, side, word)))
        ++failures;
    expect(differentSelectionKey, 16, 4096, word);
    if (!passed(scanGraveyardRow7183(&row, side, word)))
        ++failures;
    expect(filterDeckRow7618, 15, 0, word);
    if (!passed(scanDeckRow7618(&row, side, word)))
        ++failures;
    expect(filterDeckRow7618, 16, 0, word);
    if (!passed(scanGraveyardRow8105(&row, side, word)))
        ++failures;
    expect(matchesLevelMask, 16, 8, word);
    if (!passed(scanGraveyardRow10341(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow10374, 16, 0, word);
    if (!passed(scanGraveyardRow10374(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow12168, 16, 4097, word);
    if (!passed(scanGraveyardRow12168(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow7054, 16, 0, word);
    if (!passed(scanGraveyardRow7054(&row, side, word)))
        ++failures;
    expect(differentSelectionKey, 15, 4, word);
    if (!passed(scanDeckRow13542(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow15312Mode0, 15, 4, word);
    if (!passed(scanDeckRow13861(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow15312Mode0, 16, 8, word);
    if (!passed(scanGraveyardRow13881(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow14175, 16, 8, word);
    if (!passed(scanGraveyardRow14175(&row, side, word)))
        ++failures;
    expect(filterDeckRow15407, 15, 0, word);
    if (!passed(scanDeckRow15407(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow15586, 16, 4096, word);
    if (!passed(scanGraveyardRow15586(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow16206, 16, 8, word);
    if (!passed(scanGraveyardRow16206(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow16377, 16, 0, word);
    if (!passed(scanGraveyardRow16377(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow16801, 16, 4096, word);
    if (!passed(scanGraveyardRow16801(&row, side, word)))
        ++failures;
    expect(filterDeckRow16823Mode4, 15, 4, word);
    if (!passed(scanDeckRow16823Mode4(&row, side, word)))
        ++failures;
    expect(filterDeckRow16823Mode0, 15, 0, word);
    if (!passed(scanDeckRow16823Mode0(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow17267, 16, 0, word);
    if (!passed(scanGraveyardRow17267(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow17626, 16, 0, word);
    if (!passed(scanGraveyardRow17626(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow15312Mode0, 15, 0, word);
    if (!passed(scanDeckRow17779(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow18745, 16, 0, word);
    if (!passed(scanGraveyardRow18745(&row, side, word)))
        ++failures;
    expect(filterDeckRow18791, 15, 0, word);
    if (!passed(scanDeckRow18791(&row, side, word)))
        ++failures;
    expect(filterDeckRow19189, 15, 0, word);
    if (!passed(scanDeckRow19189(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow19489Mode0, 16, 0, word);
    if (!passed(scanGraveyardRow19489(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow19749Mode0, 16, 0, word);
    if (!passed(scanGraveyardRow19749(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow19751, 16, 8, word);
    if (!passed(scanGraveyardRow19751(&row, side, word)))
        ++failures;
    expect(differentSelectionKey, 16, 24576, word);
    if (!passed(scanGraveyardRow20196(&row, side, word)))
        ++failures;
    expect(filterDeckRow20282Mode0, 15, 0, word);
    if (!passed(scanDeckRow20282(&row, side, word)))
        ++failures;
    expect(filterDeckRow20289, 15, 0, word);
    if (!passed(scanDeckRow20289(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow21595, 16, 0, word);
    if (!passed(scanGraveyardRow21674(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow22559, 16, 12, word);
    if (!passed(scanGraveyardRow22559(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow22723, 16, 4096, word);
    if (!passed(scanGraveyardRow22723(&row, side, word)))
        ++failures;
    expect(filterGraveyardRow23298, 16, 24576, word);
    if (!passed(scanGraveyardRow23298(&row, side, word)))
        ++failures;

    return failures;
}
}

extern "C" __declspec(dllexport) int runScansTests() noexcept
{
    constexpr int keys[] = {0, 0xffff, 0x12345678, -1};
    constexpr unsigned masks[] = {0, 0x80000022u, 0xffffffffu};
    constexpr int replies[] = {0, 7, -9};
    row.cardID = 63571;
    row.variant = -321;
    row.parameter = 777;
    for (side = 0; side < 2; ++side)
    {
        row.predicate = side ? unexpected : nullptr;
        for (int parameter : keys)
        {
            input = parameter;
            for (unsigned flags : masks)
            {
                row.mask = flags;
                for (int answer : replies)
                {
                    reply = answer;
                    const int failures = failedChecks();
                    if (failures)
                        return failures;
                    if (input != parameter || row.parameter != 777 || row.mask != flags)
                        return 95;
                }
            }
        }
    }
    return 0;
}
