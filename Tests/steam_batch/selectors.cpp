#include "selectors.hpp"

// Synthetic scanners record every argument without invoking a game helper.
namespace
{
using namespace steam_selectors;
using steam_callbacks::Effect;
using steam_callbacks::EffectState;
EffectState state{};
Effect beforeScan{}, afterScan{};
SelectionRow row{};
unsigned calls, unexpectedPredicates;
int returned;
int visitor, side, id, handSlot, variant;
unsigned mask, mode;
CandidateTest predicate;
const void* parameter;

int capture(int which, int player, int cardID, int slot, int kind, CandidateTest test,
            int* value, unsigned flags, unsigned options) noexcept
{
    ++calls;
    visitor = which;
    side = player;
    id = cardID;
    handSlot = slot;
    variant = kind;
    predicate = test;
    parameter = value;
    mask = flags;
    mode = options;
    state.activeEffect = &afterScan;
    return returned;
}

int rowPredicate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return -1;
}

bool observed(int answer, int which, int player, int cardID, int slot, int kind,
              CandidateTest test, const void* value, unsigned flags, unsigned options,
              int finalID = 992) noexcept
{
    const bool success = calls == 1 && !unexpectedPredicates && answer == returned &&
        visitor == which && side == player && id == cardID && handSlot == slot &&
        variant == kind && predicate == test && parameter == value &&
        mask == flags && mode == options && beforeScan.cardID == 991 &&
        afterScan.cardID == finalID && state.activeEffect == &afterScan;
    state.activeEffect = &beforeScan;
    calls = unexpectedPredicates = 0;
    afterScan.cardID = 992;
    return success;
}
}

namespace steam_callbacks
{
EffectState* effectState = &state;

extern "C" int scanGraveyard(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(1, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

extern "C" int checkHandSlot(unsigned player, int cardID, int slot, int kind, CandidateTest test,
                             int* value, unsigned flags, unsigned options) noexcept
{
    return capture(4, static_cast<int>(player), cardID, slot, kind, test,
                   value, flags, options);
}

extern "C" int scanDeck(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(5, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

}

namespace steam_selectors
{
extern "C" int scanBanished(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(2, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

extern "C" int scanExtraDeck(int player, int cardID, int kind, CandidateTest test,
                             int* value, unsigned flags, int options) noexcept
{
    return capture(3, player, cardID, 0, kind, test,
                   value, flags, static_cast<unsigned>(options));
}

extern "C" int filterHandRow4988(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 1;
}

extern "C" int filterHandRow5837(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 2;
}

extern "C" int filterHandRow6293(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 3;
}

extern "C" int filterHandRow6736(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 4;
}

extern "C" int filterHandRow7382(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 5;
}

extern "C" int filterHandRow8089(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 6;
}

extern "C" int filterHandRow8197(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 7;
}

extern "C" int filterHandRow8222(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 8;
}

extern "C" int filterHandRow8402(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 9;
}

extern "C" int filterHandRow8504(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 10;
}

extern "C" int filterHandRow8641(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 11;
}

extern "C" int filterHandRow9667(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 12;
}

extern "C" int filterHandRow9752(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 13;
}

extern "C" int filterHandRow10121(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 14;
}

extern "C" int filterHandRow10683(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 15;
}

extern "C" int filterHandRow6407(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 16;
}

extern "C" int filterHandRow11036(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 17;
}

extern "C" int filterHandRow11202(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 18;
}

extern "C" int filterHandRow11584(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 19;
}

extern "C" int filterHandRow11761(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 20;
}

extern "C" int filterHandRow11933(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 21;
}

extern "C" int filterHandRow12208(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 22;
}

extern "C" int filterHandRow12339(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 23;
}

extern "C" int filterHandRow12395(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 24;
}

extern "C" int filterHandRow12477(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 25;
}

extern "C" int filterHandRow12915(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 26;
}

extern "C" int filterHandRow13913(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 27;
}

extern "C" int filterHandRow14107(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 28;
}

extern "C" int filterHandRow10948(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 29;
}

extern "C" int filterHandRow14312(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 30;
}

extern "C" int filterHandRow14440(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 31;
}

extern "C" int filterHandRow14927(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 32;
}

extern "C" int filterHandRow14978(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 33;
}

extern "C" int filterHandRow15045(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 34;
}

extern "C" int filterHandRow15407(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 35;
}

extern "C" int filterHandRow15478(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 36;
}

extern "C" int filterHandRow15531(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 37;
}

extern "C" int filterHandRow15693(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 38;
}

extern "C" int filterHandRow15780(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 39;
}

extern "C" int filterHandRow15956(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 40;
}

extern "C" int filterHandRow16237(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 41;
}

extern "C" int filterHandRow16301(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 42;
}

extern "C" int filterHandRow16489(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 43;
}

extern "C" int filterHandRow16541(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 44;
}

extern "C" int filterHandRow16544(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 45;
}

extern "C" int filterHandRow16555(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 46;
}

extern "C" int filterHandRow17134(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 47;
}

extern "C" int filterHandRow17834(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 48;
}

extern "C" int filterHandRow18311(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 49;
}

extern "C" int filterHandRow18390(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 50;
}

extern "C" int filterHandRow18520(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 51;
}

extern "C" int filterHandRow18737(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 52;
}

extern "C" int filterHandRow19189(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 53;
}

extern "C" int filterHandRow19562(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 54;
}

extern "C" int filterHandRow20233(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 55;
}

extern "C" int filterHandRow24323(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 56;
}

extern "C" int filterBanishedRow9527(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 57;
}

extern "C" int filterBanishedRow10602(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 58;
}

extern "C" int filterBanishedRow11498(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 59;
}

extern "C" int filterBanishedRow12588Mode68(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 60;
}

extern "C" int filterBanishedRow14474(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 61;
}

extern "C" int filterBanishedRow15478(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 62;
}

extern "C" int filterBanishedRow19827(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 63;
}

extern "C" int filterDeckRow4962(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 64;
}

extern "C" int filterDeckRow5097Alternate(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 65;
}

extern "C" int filterDeckRow7508(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 66;
}

extern "C" int filterDeckRow8428(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 67;
}

extern "C" int filterDeckRow9161(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 68;
}

extern "C" int filterDeckRow9755(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 69;
}

extern "C" int filterDeckRow10215(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 70;
}

extern "C" int filterDeckRow11371(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 71;
}

extern "C" int filterDeckRow11452(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 72;
}

extern "C" int filterDeckRow11554(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 73;
}

extern "C" int filterDeckRow11759(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 74;
}

extern "C" int filterDeckRow11762(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 75;
}

extern "C" int filterDeckRow12001(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 76;
}

extern "C" int filterDeckRow12009(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 77;
}

extern "C" int filterDeckRow12250(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 78;
}

extern "C" int filterDeckRow12254(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 79;
}

extern "C" int filterDeckRow12337(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 80;
}

extern "C" int filterDeckRow12721(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 81;
}

extern "C" int filterDeckRow12786(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 82;
}

extern "C" int filterDeckRow13100(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 83;
}

extern "C" int filterDeckRow13506(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 84;
}

extern "C" int filterDeckRow13872(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 85;
}

extern "C" int filterDeckRow13967(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 86;
}

extern "C" int filterDeckRow14269(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 87;
}

extern "C" int filterDeckRow14416(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 88;
}

extern "C" int filterDeckRow14474(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 89;
}

extern "C" int filterDeckRow14506(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 90;
}

extern "C" int filterDeckRow14770(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 91;
}

extern "C" int filterDeckRow14953(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 92;
}

extern "C" int filterDeckRow15247(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 93;
}

extern "C" int filterDeckRow15841(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 94;
}

extern "C" int filterDeckRow15874(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 95;
}

extern "C" int filterDeckRow15982(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 96;
}

extern "C" int filterDeckRow15986(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 97;
}

extern "C" int filterDeckRow16012(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 98;
}

extern "C" int filterDeckRow16397(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 99;
}

extern "C" int filterDeckRow16482(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 100;
}

extern "C" int filterDeckRow16621(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 101;
}

extern "C" int filterDeckRow17050(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 102;
}

extern "C" int filterDeckRow17258(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 103;
}

extern "C" int filterDeckRow17361(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 104;
}

extern "C" int filterDeckRow17428(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 105;
}

extern "C" int filterDeckRow17825(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 106;
}

extern "C" int filterDeckRow18213(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 107;
}

extern "C" int filterDeckRow18436(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 108;
}

extern "C" int filterDeckRow18481(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 109;
}

extern "C" int filterDeckRow18725(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 110;
}

extern "C" int filterDeckRow19410(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 111;
}

extern "C" int filterDeckRow19906(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 112;
}

extern "C" int filterDeckRow20282(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 113;
}

extern "C" int filterDeckRow21465(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 114;
}

extern "C" int filterDeckRow21435(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 115;
}

extern "C" int filterDeckRow22139(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 116;
}

extern "C" int filterDeckRow23551(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 117;
}

extern "C" int filterExtraDeckRow7262(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 118;
}

extern "C" int filterExtraDeckRow7381(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 119;
}

extern "C" int filterExtraDeckRow7382(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 120;
}

extern "C" int filterExtraDeckRow8988(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 121;
}

extern "C" int filterExtraDeckRow10213(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 122;
}

extern "C" int filterExtraDeckRow10277(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 123;
}

extern "C" int filterExtraDeckRow11177(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 124;
}

extern "C" int filterExtraDeckRow11188(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 125;
}

extern "C" int filterExtraDeckRow11371(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 126;
}

extern "C" int filterExtraDeckRow11831(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 127;
}

extern "C" int filterExtraDeckRow12174(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 128;
}

extern "C" int filterExtraDeckRow12767(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 129;
}

extern "C" int filterExtraDeckRow13477(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 130;
}

extern "C" int filterExtraDeckRow14335(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 131;
}

extern "C" int filterExtraDeckRow15243(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 132;
}

extern "C" int filterExtraDeckRow16377(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 133;
}

extern "C" int filterExtraDeckRow16541(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 134;
}

extern "C" int filterExtraDeckRow16856(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 135;
}

extern "C" int filterExtraDeckRow20187(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 136;
}

extern "C" int filterExtraDeckRow20479(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 137;
}

extern "C" int filterExtraDeckRow21937(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 138;
}

extern "C" int filterExtraDeckRow23003(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 139;
}

extern "C" int filterGraveyardRow6453(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 140;
}

extern "C" int filterGraveyardRow6951(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 141;
}

extern "C" int filterGraveyardRow7134(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 142;
}

extern "C" int filterGraveyardRow7419(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 143;
}

extern "C" int filterGraveyardRow8150(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 144;
}

extern "C" int filterGraveyardRow8393(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 145;
}

extern "C" int filterGraveyardRow8827(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 146;
}

extern "C" int filterGraveyardRow8843(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 147;
}

extern "C" int filterGraveyardRow9208(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 148;
}

extern "C" int filterGraveyardRow9918(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 149;
}

extern "C" int filterGraveyardRow10047(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 150;
}

extern "C" int filterGraveyardRow10189(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 151;
}

extern "C" int filterGraveyardRow10535(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 152;
}

extern "C" int filterGraveyardRow10552(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 153;
}

extern "C" int filterGraveyardRow11203(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 154;
}

extern "C" int filterGraveyardRow11470(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 155;
}

extern "C" int filterGraveyardRow11841(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 156;
}

extern "C" int filterGraveyardRow12179(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 157;
}

extern "C" int filterGraveyardRow12213(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 158;
}

extern "C" int filterGraveyardRow12254(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 159;
}

extern "C" int filterGraveyardRow12330(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 160;
}

extern "C" int filterGraveyardRow12590(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 161;
}

extern "C" int filterGraveyardRow12929(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 162;
}

extern "C" int filterGraveyardRow13003(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 163;
}

extern "C" int filterGraveyardRow13438(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 164;
}

extern "C" int filterGraveyardRow13976(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 165;
}

extern "C" int filterGraveyardRow13988(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 166;
}

extern "C" int filterGraveyardRow14196(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 167;
}

extern "C" int filterGraveyardRow14804(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 168;
}

extern "C" int filterGraveyardRow14934(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 169;
}

extern "C" int filterGraveyardRow15121(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 170;
}

extern "C" int filterGraveyardRow15232(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 171;
}

extern "C" int filterGraveyardRow15243(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 172;
}

extern "C" int filterGraveyardRow15312(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 173;
}

extern "C" int filterGraveyardRow15370(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 174;
}

extern "C" int filterGraveyardRow15528(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 175;
}

extern "C" int filterGraveyardRow15886(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 176;
}

extern "C" int filterGraveyardRow16038(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 177;
}

extern "C" int filterGraveyardRow16233(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 178;
}

extern "C" int filterGraveyardRow16406(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 179;
}

extern "C" int filterGraveyardRow16548(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 180;
}

extern "C" int filterGraveyardRow16552(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 181;
}

extern "C" int filterGraveyardRow16563(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 182;
}

extern "C" int filterGraveyardRow16569(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 183;
}

extern "C" int filterGraveyardRow16899(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 184;
}

extern "C" int filterGraveyardRow17010(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 185;
}

extern "C" int filterGraveyardRow17115(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 186;
}

extern "C" int filterGraveyardRow18227(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 187;
}

extern "C" int filterGraveyardRow18436(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 188;
}

extern "C" int filterGraveyardRow18628(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 189;
}

extern "C" int filterGraveyardRow18629(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 190;
}

extern "C" int filterGraveyardRow18675(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 191;
}

extern "C" int filterGraveyardRow18927(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 192;
}

extern "C" int filterGraveyardRow18940(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 193;
}

extern "C" int filterGraveyardRow18954(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 194;
}

extern "C" int filterGraveyardRow19489(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 195;
}

extern "C" int filterGraveyardRow19749(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 196;
}

extern "C" int filterGraveyardRow21593(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 197;
}

extern "C" int filterGraveyardRow21594(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 198;
}

extern "C" int filterGraveyardRow21595(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 199;
}

extern "C" int filterGraveyardRow21842(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 200;
}

extern "C" int filterGraveyardRow22442(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 201;
}

extern "C" int filterGraveyardRow23371(int, int, int, int, const SelectionCard*, const int*) noexcept
{
    ++unexpectedPredicates;
    return 202;
}

}

namespace
{
constexpr int players[] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
constexpr unsigned inputs[] = {0x0u, 0x1u, 0x7u, 0x8u, 0xcu, 0xdu, 0x40u, 0x7fu, 0xffu, 0xffffu, 0x10000u, 0x80000000u, 0xffffffffu, 0x80000001u, 0x12345678u, 0x2u};
constexpr unsigned short ids[] = {17111, 65535, 5862, 6929, 6930, 7029, 5999, 17111, 65535, 5862, 6929, 6930, 7029, 5999, 17111, 65535};
constexpr short variants[] = {-32768, -1, 0, 32767, 321, -32768, -1, 0, 32767, 321, -32768, -1, 0, 32767, 321, -32768};
constexpr short parameters[] = {-77, 12, 300, 0, -77, 12, 300, 0, -77, 12, 300, 0, -77, 12, 300, 0};
constexpr unsigned masks[] = {0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u};
constexpr int answers[] = {-77, 0, 1, 91, -77, 0, 1, 91, -77, 0, 1, 91, -77, 0, 1, 91};
}

static int checkChoiceWidth() noexcept
{
    constexpr int highParts[] = {0, 65536, -65536, 2147418112};
    constexpr unsigned originalMasks[] = {0x800eu, 0xffffffffu};
    row.cardID = 15738;
    row.variant = 0;
    row.parameter = -1;
    row.predicate = nullptr;
    for (int player = 0; player <= 1; ++player)
        for (int high : highParts)
            for (unsigned initial : originalMasks)
                for (int low = 0; low < 65536; ++low)
                {
                    unsigned expected = initial;
                    switch (low)
                    {
                    case 1: expected &= ~12u; break;
                    case 7: expected &= ~10u; break;
                    case 8: expected &= ~6u; break;
                    }
                    row.mask = initial;
                    calls = unexpectedPredicates = 0;
                    beforeScan.cardID = 991;
                    afterScan.cardID = 992;
                    state.activeEffect = &beforeScan;
                    returned = player ? -9 : 5;
                    const int actual = selectGraveyardRow15738(&row, player, high + low);
                    if (row.mask != initial || !observed(actual, 1, player, 15738, 0, 0,
                            filterBanishedRow10602, nullptr, expected, 0u))
                        return 17;
                }
    return 0;
}

extern "C" __declspec(dllexport) int runSelectorsTests()
{
    using namespace steam_selectors;
    int failures = 0;
    for (unsigned trial = 0; trial < 16; ++trial)
    {
        const int player = players[trial];
        const unsigned input = inputs[trial];
        row.cardID = ids[trial];
        row.variant = variants[trial];
        row.parameter = parameters[trial];
        row.mask = masks[trial];
        row.predicate = rowPredicate;
        returned = answers[trial];
        calls = unexpectedPredicates = 0;
        beforeScan.cardID = 991;
        afterScan.cardID = 992;
        state.activeEffect = &beforeScan;
        if (!observed(checkHandRow4988(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow4988, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow5837(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow5837, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow7322(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow5837, nullptr, masks[trial], 0x22u)) ++failures;
        if (!observed(checkHandRow6753(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow5837, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow6293(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow6293, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow6736(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow6736, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow7382(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow7382, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow8073(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], nullptr, nullptr, masks[trial], 0x10u)) ++failures;
        if (!observed(checkHandRow8089(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8089, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow8197(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8197, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow8222(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8222, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow8402(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8402, nullptr, masks[trial], 0x22u)) ++failures;
        if (!observed(checkHandRow8504(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8504, nullptr, masks[trial], 0x22u)) ++failures;
        if (!observed(checkHandRow8641(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8641, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow9050(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], nullptr, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(checkHandRow9667(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow9667, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow9752(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow9752, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(checkHandRow10121(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow10121, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow10286(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow8089, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow10683(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow10683, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(checkHandRow6407(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow6407, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow11036(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow11036, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow11202(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow11202, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(checkHandRow11584(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow11584, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow11761(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow11761, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow11933(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow11933, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow12208(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow12208, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow12339(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow12339, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow12395(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow12395, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow12477(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow12477, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow12915(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow12915, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(checkHandRow13913(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow13913, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow14107(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow14107, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(checkHandRow10948(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow10948, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow14312(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow14312, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow14440(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow14440, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow14927(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow14927, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow14978(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow14978, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow15045(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15045, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow15407(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15407, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow15478(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15478, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow15531(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15531, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow15693(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15693, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow15780(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15780, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow15956(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow15956, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow16237(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow16237, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow16301(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow16301, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow16489(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow16489, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow16541(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow16541, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow16544(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow16544, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow16555(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow16555, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow17134(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow17134, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow17834(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow17834, nullptr, masks[trial], 0x20u)) ++failures;
        if (!observed(checkHandRow18311(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow18311, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow18390(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow18390, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow18520(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow18520, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow18737(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow18737, nullptr, masks[trial], 0x2u)) ++failures;
        if (!observed(checkHandRow19189(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow19189, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(checkHandRow19562(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow19562, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(checkHandRow20233(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow20233, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(checkHandRow24323(&row, static_cast<unsigned>(player), static_cast<int>(input)), 4,
                      player, ids[trial], static_cast<int>(input), variants[trial], filterHandRow24323, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow8027(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x41u)) ++failures;
        if (!observed(selectBanishedRow9527(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow9527, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow10602(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow10602, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow11412(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x48u)) ++failures;
        if (!observed(selectBanishedRow11498(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow11498, nullptr, masks[trial], 0x44u)) ++failures;
        if (!observed(selectBanishedRow12588Mode68(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow12588Mode68, nullptr, masks[trial], 0x44u)) ++failures;
        if (!observed(selectBanishedRow12588Mode64(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow12588Mode68, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow14474(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow14474, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow15028(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(selectBanishedRow15478(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow15478, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow18318(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x45u)) ++failures;
        if (!observed(selectBanishedRow18311(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterHandRow18311, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectBanishedRow19827(&row, player, static_cast<int>(input)), 2,
                      player, ids[trial], 0, variants[trial], filterBanishedRow19827, nullptr, masks[trial], 0x40u)) ++failures;
        static constexpr unsigned selectDeckRow4913Mode[] = {0x10u, 0x2000010u, 0xe000010u, 0x10000010u, 0x18000010u, 0x1a000010u, 0x80000010u, 0xfe000010u, 0xfe000010u, 0xfe000010u, 0x10u, 0x10u, 0xfe000010u, 0x2000010u, 0xf0000010u, 0x4000010u};
        if (!observed(selectDeckRow4913(&row, player, input), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], selectDeckRow4913Mode[trial])) ++failures;
        if (!observed(selectDeckRow4962(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow4962, nullptr, masks[trial], 0x0u)) ++failures;
        static constexpr unsigned selectDeckRow4969Mode[] = {0x8u, 0x2000008u, 0xe000008u, 0x10000008u, 0x18000008u, 0x1a000008u, 0x80000008u, 0xfe000008u, 0xfe000008u, 0xfe000008u, 0x8u, 0x8u, 0xfe000008u, 0x2000008u, 0xf0000008u, 0x4000008u};
        if (!observed(selectDeckRow4969(&row, player, static_cast<unsigned short>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], selectDeckRow4969Mode[trial])) ++failures;
        static constexpr CandidateTest selectDeckRow5097Predicate[] = {filterHandRow20233, filterDeckRow5097Alternate, filterHandRow20233, filterHandRow20233, filterHandRow20233, filterDeckRow5097Alternate, filterHandRow20233, filterDeckRow5097Alternate, filterHandRow20233, filterHandRow20233, filterHandRow20233, filterDeckRow5097Alternate, filterHandRow20233, filterDeckRow5097Alternate, filterHandRow20233, filterHandRow20233};
        if (!observed(selectDeckRow5097(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], selectDeckRow5097Predicate[trial], nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(selectDeckRow7508(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow7508, nullptr, masks[trial], 0x0u)) ++failures;
        static constexpr int selectDeckRow15584Variant[] = {0, -1, -7, -8, -12, -13, -64, -127, -255, -65535, -65536, (-2147483647 - 1), 1, 2147483647, -305419896, -2};
        if (!observed(selectDeckRow15584(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, selectDeckRow15584Variant[trial], nullptr, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow8428(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow8428, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow9161(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow9161, nullptr, masks[trial], 0x6000000u)) ++failures;
        static constexpr unsigned selectDeckRow9530Mode[] = {0x66000000u, 0x18000000u, 0x58000000u, 0x0u, 0x66000000u, 0x18000000u, 0x58000000u, 0x0u, 0x66000000u, 0x18000000u, 0x58000000u, 0x0u, 0x66000000u, 0x18000000u, 0x58000000u, 0x0u};
        if (!observed(selectDeckRow9530(&row, player, static_cast<int>(input)), 5,
                      static_cast<int>(input), ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], selectDeckRow9530Mode[trial])) ++failures;
        if (!observed(selectDeckRow9755(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow9755, &row.mask, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow10215(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow10215, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow10318(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x200u)) ++failures;
        if (!observed(selectDeckRow11371(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow11371, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow11452(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow11452, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow11554(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow11554, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow10992(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x204u)) ++failures;
        if (!observed(selectDeckRow11651(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x300u)) ++failures;
        if (!observed(selectDeckRow11759(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow11759, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow11762(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow11762, nullptr, masks[trial], 0x100u)) ++failures;
        if (!observed(selectDeckRow12001(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12001, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow12009(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12009, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow12093(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow11759, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow12250(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12250, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow12254(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12254, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow12337(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12337, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow12721(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12721, nullptr, masks[trial], 0x200u)) ++failures;
        if (!observed(selectDeckRow12786(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow12786, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow11089(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterBanishedRow10602, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow13100(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow13100, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow13232(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x208u)) ++failures;
        if (!observed(selectDeckRow13429(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterHandRow14440, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow13506(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow13506, nullptr, masks[trial], 0x100u)) ++failures;
        static constexpr unsigned selectDeckRow13554Mask[] = {0x0u, 0x4000060u, 0xffffffffu, 0xa0808080u, 0x3000000fu, 0x75230060u, 0x0u, 0xfc000060u, 0xffffffffu, 0xfc808080u, 0xfu, 0x51230060u, 0xfc000000u, 0x4000060u, 0xffffffffu, 0x88808080u};
        if (!observed(selectDeckRow13554(&row, player, static_cast<unsigned short>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, selectDeckRow13554Mask[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow13872(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow13872, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow13967(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow13967, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow14269(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow14269, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow14416(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow14416, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow14474(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow14474, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow14506(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow14506, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow14770(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow14770, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow14953(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow14953, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow15247(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow15247, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow15841(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow15841, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow15874(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow15874, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow15982(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow15982, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow15986(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow15986, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow16012(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow16012, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow16258(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x1u)) ++failures;
        static constexpr unsigned selectDeckRow16397Mode[] = {0x0u, 0x4u, 0x4u, 0x4u, 0x4u, 0x4u, 0x4u, 0x0u, 0x4u, 0x4u, 0x4u, 0x4u, 0x4u, 0x4u, 0x0u, 0x4u};
        if (!observed(selectDeckRow16397(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow16397, nullptr, masks[trial], selectDeckRow16397Mode[trial])) ++failures;
        if (!observed(selectDeckRow16482(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow16482, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow16490(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterHandRow16489, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow16621(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow16621, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow17050(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow17050, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow17258(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow17258, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow17361(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow17361, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow17428(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow17428, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow17825(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow17825, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(selectDeckRow18213(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow18213, nullptr, masks[trial], 0x100u)) ++failures;
        if (!observed(selectDeckRow18436(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow18436, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow18481(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow18481, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow18725(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow18725, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow19410(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow19410, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectDeckRow19906(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow19906, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow20282(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow20282, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow20461(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterHandRow7382, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow21465(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow21465, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow21435(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow21435, nullptr, masks[trial], 0x100u)) ++failures;
        static constexpr unsigned selectDeckRow21934Mode[] = {0x5u, 0x2000005u, 0xe000005u, 0x10000005u, 0x18000005u, 0x1a000005u, 0x80000005u, 0xfe000005u, 0xfe000005u, 0xfe000005u, 0x5u, 0x5u, 0xfe000005u, 0x2000005u, 0xf0000005u, 0x4000005u};
        if (!observed(selectDeckRow21934(&row, player, static_cast<unsigned char>(input)), 5,
                      player, ids[trial], 0, variants[trial], rowPredicate, nullptr, masks[trial], selectDeckRow21934Mode[trial])) ++failures;
        if (!observed(selectDeckRow22139(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow22139, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectDeckRow23551(&row, player, static_cast<int>(input)), 5,
                      player, ids[trial], 0, variants[trial], filterDeckRow23551, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow7162(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, static_cast<int>(input), nullptr, nullptr, masks[trial], 0x0u)) ++failures;
        static constexpr unsigned selectExtraDeckRow7262Mask[] = {0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u};
        if (!observed(selectExtraDeckRow7262(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow7262, nullptr, selectExtraDeckRow7262Mask[trial], 0x100u)) ++failures;
        static constexpr unsigned selectExtraDeckRow7381Mask[] = {0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u};
        if (!observed(selectExtraDeckRow7381(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow7381, nullptr, selectExtraDeckRow7381Mask[trial], 0x100u)) ++failures;
        if (!observed(selectExtraDeckRow7382(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow7382, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow7920(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x110u)) ++failures;
        static constexpr unsigned selectExtraDeckRow8988Mask[] = {0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u};
        if (!observed(selectExtraDeckRow8988(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow8988, nullptr, selectExtraDeckRow8988Mask[trial], 0x100u)) ++failures;
        static constexpr unsigned selectExtraDeckRow9774Mask[] = {0x0u, 0x20060u, 0xffffffffu, 0x80908080u, 0x18000fu, 0x513b0060u, 0x800000u, 0xfe0060u, 0xffffffffu, 0xfffe8080u, 0xfu, 0x51230060u, 0xfffe0000u, 0x20060u, 0xffffffffu, 0x80848080u};
        if (!observed(selectExtraDeckRow9774(&row, player, input), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, selectExtraDeckRow9774Mask[trial], 0x0u)) ++failures;
        static constexpr unsigned selectExtraDeckRow10213Mask[] = {0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u};
        if (!observed(selectExtraDeckRow10213(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow10213, nullptr, selectExtraDeckRow10213Mask[trial], 0x0u)) ++failures;
        static constexpr unsigned selectExtraDeckRow10277Mask[] = {0x900u, 0x960u, 0xffffffffu, 0x80808980u, 0x90fu, 0x51230960u, 0x900u, 0x960u, 0xffffffffu, 0x80808980u, 0x90fu, 0x51230960u, 0x900u, 0x960u, 0xffffffffu, 0x80808980u};
        if (!observed(selectExtraDeckRow10277(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow10277, nullptr, selectExtraDeckRow10277Mask[trial], 0x2100u)) ++failures;
        static constexpr unsigned selectExtraDeckRow10958Mask[] = {0x900u, 0x4000960u, 0xffffffffu, 0xa0808980u, 0x3000090fu, 0x75230960u, 0x900u, 0xfc000960u, 0xffffffffu, 0xfdfe8980u, 0x90fu, 0x51230960u, 0xfdfe0900u, 0x4000960u, 0xffffffffu, 0x88808980u};
        if (!observed(selectExtraDeckRow10958(&row, player, static_cast<unsigned short>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, selectExtraDeckRow10958Mask[trial], 0x2u)) ++failures;
        if (!observed(selectExtraDeckRow11177(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow11177, nullptr, masks[trial], 0x1002u)) ++failures;
        if (!observed(selectExtraDeckRow11188(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow11188, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow11329(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x42u)) ++failures;
        if (!observed(selectExtraDeckRow11330(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(selectExtraDeckRow11371(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow11371, nullptr, masks[trial], 0x80u)) ++failures;
        if (!observed(selectExtraDeckRow11747(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectExtraDeckRow11831(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow11831, nullptr, masks[trial], 0x800u)) ++failures;
        if (!observed(selectExtraDeckRow12174(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow12174, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow12767(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow12767, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow13133(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterBanishedRow10602, nullptr, masks[trial], 0x40u)) ++failures;
        if (!observed(selectExtraDeckRow13477(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow13477, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow14335(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow14335, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow14441(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterHandRow14440, nullptr, masks[trial], 0x42u)) ++failures;
        if (!observed(selectExtraDeckRow15066(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x100u)) ++failures;
        if (!observed(selectExtraDeckRow15243(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow15243, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow15337(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x201u)) ++failures;
        if (!observed(selectExtraDeckRow16377(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow16377, nullptr, masks[trial], 0x2u)) ++failures;
        static constexpr unsigned selectExtraDeckRow16541Mask[] = {0x0u, 0x4000060u, 0xffffffffu, 0xa0808080u, 0x3000000fu, 0x75230060u, 0x0u, 0xfc000060u, 0xffffffffu, 0xfc808080u, 0xfu, 0x51230060u, 0xfc000000u, 0x4000060u, 0xffffffffu, 0x88808080u};
        if (!observed(selectExtraDeckRow16541(&row, player, static_cast<unsigned short>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow16541, nullptr, selectExtraDeckRow16541Mask[trial], 0x0u)) ++failures;
        static constexpr unsigned selectExtraDeckRow16856Mask[] = {0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u, 0x70fu, 0x51230760u, 0x700u, 0x760u, 0xffffffffu, 0x80808780u};
        if (!observed(selectExtraDeckRow16856(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow16856, nullptr, selectExtraDeckRow16856Mask[trial], 0x100u)) ++failures;
        static constexpr unsigned selectExtraDeckRow16859Mode[] = {0x0u, 0x0u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x0u, 0x1u, 0x1u, 0x0u, 0x1u, 0x1u};
        if (!observed(selectExtraDeckRow16859(&row, player, static_cast<unsigned short>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], selectExtraDeckRow16859Mode[trial])) ++failures;
        if (!observed(selectExtraDeckRow18196(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x1003u)) ++failures;
        if (!observed(selectExtraDeckRow18828(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x800u)) ++failures;
        if (!observed(selectExtraDeckRow20187(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow20187, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectExtraDeckRow20479(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow20479, nullptr, masks[trial], 0x400u)) ++failures;
        if (!observed(selectExtraDeckRow21937(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow21937, nullptr, masks[trial], 0x1103u)) ++failures;
        if (!observed(selectExtraDeckRow23003(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow23003, nullptr, masks[trial], 0x101u)) ++failures;
        if (!observed(selectExtraDeckRow23871(&row, player, static_cast<int>(input)), 3,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x200u)) ++failures;
        if (!observed(selectGraveyardRow5654(&row, player, static_cast<int>(input)), 1,
                      static_cast<int>(input), ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x0u)) ++failures;
        selectGraveyardRow6453(&row, player, static_cast<int>(input));
        if (!observed(returned, 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow6453, nullptr, masks[trial], 0x1000u, ids[trial])) ++failures;
        if (!observed(selectGraveyardRow6951(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow6951, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow7134(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow7134, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow7419(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow7419, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow8150(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow8150, nullptr, masks[trial], 0x4000u)) ++failures;
        selectGraveyardRow8222(&row, player, static_cast<int>(input));
        if (!observed(returned, 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow6453, nullptr, masks[trial], 0x1u, 8222)) ++failures;
        if (!observed(selectGraveyardRow8393(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow8393, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow8472(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterExtraDeckRow12174, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow8827(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow8827, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow8843(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow8843, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow9208(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow9208, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(selectGraveyardRow9918(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow9918, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow10047(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow10047, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow10189(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow10189, nullptr, masks[trial], 0x1000u)) ++failures;
        static constexpr unsigned selectGraveyardRow10535Mode[] = {0x0u, 0x0u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u};
        if (!observed(selectGraveyardRow10535(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow10535, nullptr, masks[trial], selectGraveyardRow10535Mode[trial])) ++failures;
        if (!observed(selectGraveyardRow10552(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow10552, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow10693(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow8843, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow11203(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, static_cast<int>(input), filterGraveyardRow11203, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow11470(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow11470, nullptr, masks[trial], 0x8000u)) ++failures;
        if (!observed(selectGraveyardRow11758(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow11759, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow11841(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow11841, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow12092(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow11759, nullptr, masks[trial], 0x8u)) ++failures;
        static constexpr unsigned selectGraveyardRow12168Mask[] = {0x0u, 0x4000060u, 0xffffffffu, 0xa0808080u, 0x3000000fu, 0x75230060u, 0x0u, 0xfc000060u, 0xffffffffu, 0xfc808080u, 0xfu, 0x51230060u, 0xfc000000u, 0x4000060u, 0xffffffffu, 0x88808080u};
        if (!observed(selectGraveyardRow12168(&row, player, static_cast<unsigned short>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow11203, nullptr, selectGraveyardRow12168Mask[trial], 0x1001u)) ++failures;
        if (!observed(selectGraveyardRow12179(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12179, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow12213(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12213, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow12254(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12254, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow12272(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterHandRow12477, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow12330(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12330, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow12396(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow9208, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow12590(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12590, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow12929(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12929, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow13003(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow13003, nullptr, masks[trial], 0x1000u)) ++failures;
        static constexpr unsigned selectGraveyardRow13082Mode[] = {0x0u, 0x0u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u, 0x1u};
        if (!observed(selectGraveyardRow13082(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow11203, nullptr, masks[trial], selectGraveyardRow13082Mode[trial])) ++failures;
        if (!observed(selectGraveyardRow13394(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterHandRow14440, nullptr, masks[trial], 0x8u)) ++failures;
        static constexpr unsigned selectGraveyardRow13438Mode[] = {0xcu, 0xcu, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u, 0x45u};
        if (!observed(selectGraveyardRow13438(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow13438, nullptr, masks[trial], selectGraveyardRow13438Mode[trial])) ++failures;
        static constexpr unsigned selectGraveyardRow13913Mask[] = {0x0u, 0x60u, 0xfffffff7u, 0x80808080u, 0xdu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0x1u, 0x51230060u, 0x0u, 0x60u, 0xfffffff9u, 0x80808080u};
        if (!observed(selectGraveyardRow13913(&row, player, static_cast<unsigned char>(input)), 1,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, selectGraveyardRow13913Mask[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow13976(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow13976, nullptr, masks[trial], 0x1000u)) ++failures;
        static constexpr CandidateTest selectGraveyardRow13988Predicate[] = {filterGraveyardRow13988, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203, filterGraveyardRow11203};
        if (!observed(selectGraveyardRow13988(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, static_cast<int>(input), selectGraveyardRow13988Predicate[trial], nullptr, masks[trial], 0x8000u)) ++failures;
        static constexpr unsigned selectGraveyardRow14056Mode[] = {0x1004u, 0x1004u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u, 0x1005u};
        if (!observed(selectGraveyardRow14056(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], selectGraveyardRow14056Mode[trial])) ++failures;
        static constexpr CandidateTest selectGraveyardRow14196Predicate[] = {filterGraveyardRow14196, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, filterGraveyardRow14196, filterGraveyardRow14196, nullptr, nullptr, nullptr, nullptr};
        if (!observed(selectGraveyardRow14196(&row, player, static_cast<unsigned short>(input)), 1,
                      player, ids[trial], 0, variants[trial], selectGraveyardRow14196Predicate[trial], nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow14268(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow14269, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow14354(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterBanishedRow10602, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(selectGraveyardRow14482(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow11554, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow14804(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow14804, nullptr, masks[trial], 0x2000u)) ++failures;
        if (!observed(selectGraveyardRow14807(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow14804, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow14934(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow14934, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow15121(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15121, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow15232(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15232, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow15243(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15243, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow15312(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15312, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow15370(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15370, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow15528(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15528, nullptr, masks[trial], 0x1000u)) ++failures;
        static constexpr unsigned selectGraveyardRow15738Mask[] = {0x0u, 0x60u, 0xfffffff5u, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u, 0xfu, 0x51230060u, 0x0u, 0x60u, 0xffffffffu, 0x80808080u};
        if (!observed(selectGraveyardRow15738(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterBanishedRow10602, nullptr, selectGraveyardRow15738Mask[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow15886(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow15886, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow16038(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16038, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow16233(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16233, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow16406(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16406, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow16490(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterHandRow16489, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow16540(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterHandRow16489, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow16548(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16548, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow16552(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16552, nullptr, masks[trial], 0x1000u)) ++failures;
        static constexpr unsigned selectGraveyardRow16563Mask[] = {0x400000u, 0x420060u, 0xffffffffu, 0x80d08080u, 0x58000fu, 0x517b0060u, 0x580000u, 0x580060u, 0xffffffffu, 0x80d88080u, 0x58000fu, 0x517b0060u, 0x580000u, 0x580060u, 0xffffffffu, 0x80c48080u};
        if (!observed(selectGraveyardRow16563(&row, player, input), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16563, nullptr, selectGraveyardRow16563Mask[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow16569(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16569, nullptr, masks[trial], 0x2000u)) ++failures;
        if (!observed(selectGraveyardRow16899(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow16899, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow17010(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow17010, nullptr, masks[trial], 0x10000u)) ++failures;
        if (!observed(selectGraveyardRow17115(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow17115, nullptr, masks[trial], 0x8000u)) ++failures;
        if (!observed(selectGraveyardRow17385(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow18481, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow17659(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow12786, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow18017(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterDeckRow17825, nullptr, masks[trial], 0x8000u)) ++failures;
        static constexpr int selectGraveyardRow18183Variant[] = {0, 1, 7, 8, 12, 13, 64, 127, 255, 65535, 0, 0, 65535, 1, 22136, 2};
        if (!observed(selectGraveyardRow18183(&row, player, static_cast<unsigned short>(input)), 1,
                      player, ids[trial], 0, selectGraveyardRow18183Variant[trial], nullptr, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(selectGraveyardRow18227(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18227, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow18436(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18436, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow18628(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18628, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow18629(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18629, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow18675(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18675, nullptr, masks[trial], 0x1000u)) ++failures;
        if (!observed(selectGraveyardRow18927(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18927, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow18940(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18940, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow18954(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow18954, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow19388(&row, player, static_cast<int>(input)), 1,
                      static_cast<int>(input), ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow19489(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow19489, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow19749(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow19749, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow20037(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow12590, nullptr, masks[trial], 0x6000u)) ++failures;
        if (!observed(selectGraveyardRow20502(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterBanishedRow19827, nullptr, masks[trial], 0x10u)) ++failures;
        if (!observed(selectGraveyardRow20995(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x51u)) ++failures;
        if (!observed(selectGraveyardRow21593(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow21593, nullptr, masks[trial], 0x4u)) ++failures;
        if (!observed(selectGraveyardRow21594(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow21594, nullptr, masks[trial], 0x10u)) ++failures;
        if (!observed(selectGraveyardRow21595(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow21595, nullptr, masks[trial], 0x8u)) ++failures;
        if (!observed(selectGraveyardRow21754(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], nullptr, nullptr, masks[trial], 0x801u)) ++failures;
        if (!observed(selectGraveyardRow21842(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow21842, nullptr, masks[trial], 0x0u)) ++failures;
        if (!observed(selectGraveyardRow22442(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow22442, nullptr, masks[trial], 0x1u)) ++failures;
        if (!observed(selectGraveyardRow23371(&row, player, static_cast<int>(input)), 1,
                      player, ids[trial], 0, variants[trial], filterGraveyardRow23371, nullptr, masks[trial], 0x0u)) ++failures;
    }
    return failures + checkChoiceWidth();
}
