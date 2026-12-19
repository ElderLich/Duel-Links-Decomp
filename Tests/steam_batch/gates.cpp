#include "gates.hpp"

namespace steam_gates
{
namespace
{
GateDuel board;
GateContext context;
GateBattle battle;
unsigned key=0x9abc8765u;
Effect current;
int calls, expectedSlot, expectedSkill, reply;
bool bad;
int probe(int ordinal, int slot)
{
    bad|=ordinal!=expectedSkill || slot!=expectedSlot;
    ++calls;
    return reply;
}
}
GateDuel* gateDuel=&board;
GateContext* gateContext=&context;
GateBattle* gateBattle=&battle;
const unsigned* lifeMask=&key;
extern "C"
{
int checkSkill393And520(int slot) noexcept { return probe(0, slot); }
int checkSkill444(int slot) noexcept { return probe(1, slot); }
int checkSkill481(int slot) noexcept { return probe(2, slot); }
int checkSkill491(int slot) noexcept { return probe(3, slot); }
int checkSkill492(int slot) noexcept { return probe(4, slot); }
int checkSkill535(int slot) noexcept { return probe(5, slot); }
int checkSkill536(int slot) noexcept { return probe(6, slot); }
int checkSkill537(int slot) noexcept { return probe(7, slot); }
int checkSkill538(int slot) noexcept { return probe(8, slot); }
int checkSkill557(int slot) noexcept { return probe(9, slot); }
int checkSkill573(int slot) noexcept { return probe(10, slot); }
int checkSkill624(int slot) noexcept { return probe(11, slot); }
int checkSkill677And678(int slot) noexcept { return probe(12, slot); }
int checkSkill742(int slot) noexcept { return probe(13, slot); }
int checkSkill796(int slot) noexcept { return probe(14, slot); }
int checkSkill917(int slot) noexcept { return probe(15, slot); }
int checkSkill947(int slot) noexcept { return probe(16, slot); }
int checkSkill977(int slot) noexcept { return probe(17, slot); }
int checkSkill1020(int slot) noexcept { return probe(18, slot); }
int checkSkill1145(int slot) noexcept { return probe(19, slot); }
int checkSkill1184(int slot) noexcept { return probe(20, slot); }
int checkSkill1195And1219And2036And2039(int slot) noexcept { return probe(21, slot); }
int checkSkill554(int slot) noexcept { return probe(22, slot); }
int checkSkill738(int slot) noexcept { return probe(23, slot); }
}
}

namespace steam_callbacks
{
extern "C" int hasAdmissionException(Effect* effect) noexcept
{
    using namespace steam_gates;
    bad|=effect!=&current;
    ++calls;
    return reply;
}
}

namespace
{
using namespace steam_gates;
using SkillTest=int (*)(int);
const SkillTest skills[]={
    mainPhaseSkill393And520,
    mainPhaseSkill444,
    mainPhaseSkill481,
    mainPhaseSkill491,
    mainPhaseSkill492,
    mainPhaseSkill535,
    mainPhaseSkill536,
    mainPhaseSkill537,
    mainPhaseSkill538,
    mainPhaseSkill557,
    mainPhaseSkill573,
    mainPhaseSkill624,
    mainPhaseSkill677And678,
    mainPhaseSkill742,
    mainPhaseSkill796,
    mainPhaseSkill917,
    mainPhaseSkill947,
    mainPhaseSkill977,
    mainPhaseSkill1020,
    mainPhaseSkill1145,
    mainPhaseSkill1184,
    mainPhaseSkill1195And1219And2036And2039,
    mainPhaseSkill554,
    mainPhaseSkill738
};
const steam_callbacks::Admission guards[]={
    admitOpposingDirectAttack,
    admitFlaggedDirectAttack,
    admitByBanishedCount,
    admitByGraveyardMinimum,
    admitEmptyExtraMonsterZones,
    admitSmallOpposingHand,
    admitLargeOpposingHand,
    admitByOpposingHandLimit,
    admitEmptyHandOutsideHand,
    admitFirstMainPhase,
    admitBattlePhase,
    admitStandbyOutsideHand,
    admitEitherActiveFieldZone,
    admitLowerAdjustedLife,
    admitEmptyFieldZone,
    admitOccupiedFieldZone,
    admitOwnFlag15Clear,
    admitEmptyExtraDeck,
    admitOwnFlag14Clear,
    admitLargerAdjustedHand,
    admitSmallerAdjustedHand,
    admitMainOrOpposingBattlePhase,
    admitOwnFlag21Clear,
    admitLargerOpposingGraveyard,
    admitFirstPlayerLink16882,
    admitEitherOpposingHighFlag,
    admitOpponentFlag21Set,
    admitOwnFlag4Set,
    admitOwnFlag19Clear,
    admitEmptyGraveyard,
    admitOwnActiveFieldZone,
    admitOpposingActiveFieldZone,
    admitByOpposingGraveyardMinimum,
    admitOnlyOpposingFieldZone,
    admitMainOrBattlePhase,
    admitOpponentFlag14Set,
    admitAnyOccupiedFieldZone,
    admitBothFieldZonesEmpty,
    admitHandAtMostTwo,
    admitSecondMainByRules,
    admitAdjustedHandOfThree,
    admitAfterTurnZero,
    admitBothOwnHighFlagsClear,
    admitEmptyDeck,
    admitSourceLink19904,
    admitOwnFlag30Clear,
    admitWithoutLink20334,
    admitEitherPlayerFlag19,
    admitSourceStatus25Set,
    admitSourceStatus25Clear,
    admitDuelFlag18,
    admitValuedLink20593,
    offerWithEmptyExtraDeck,
    offerWithFlag14Clear,
    offerWithoutLink20334
};
const unsigned long long results[]={
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0x300030000300ull,
    0xf04400886000c220ull,
    0x6004000820004020ull,
    0xfffffcffffcffffeull,
    0xffffebfefeffffeeull,
    0xf860606061f86060ull,
    0xf2d0b4b62d6d0b4bull,
    0xfd2d0b494292d0b4ull,
    0xf090342629490e43ull,
    0xf0c8000000448800ull,
    0xf030030030030030ull,
    0xf0c00c00c00c00c0ull,
    0xf008000004000000ull,
    0xf498f834b07c64b8ull,
    0xf75d75d75d75d75dull,
    0xf787878787878787ull,
    0xf878787878787878ull,
    0xffdceff73bfdceffull,
    0xf861861861861861ull,
    0xfefde7bf79efde7bull,
    0xfa12b6a6ada9236bull,
    0xf56d49595216d494ull,
    0xf3b03b03b03b03b0ull,
    0xfffd6bff5affd6bfull,
    0xfc1745d17c1745d1ull,
    0xfe74b9e363ce973cull,
    0xfd28434a10d28434ull,
    0xf528014a00528014ull,
    0xf00a50029400a500ull,
    0xfbfdceff73bfdcefull,
    0xf000000100000001ull,
    0xf018780000786018ull,
    0xf4808034b00404b0ull,
    0xfe8ffff8fe7fcff7ull,
    0xf484848484848484ull,
    0xf3f03f03f03f03f0ull,
    0xf430810c20430810ull,
    0xfcfcfcfcfcfcfcfcull,
    0xf303030303030303ull,
    0xf1e8585a12568c85ull,
    0xf110000100401100ull,
    0xff37a7a5edbb737aull,
    0xfaaaaaaaaaaaaaaaull,
    0xff796bde5af796bdull,
    0xf024090240902409ull,
    0xfe7639e963c6979cull,
    0xfdedef7b7bdedef7ull,
    0xf189c6169c396863ull,
    0xf46231188c462311ull,
    0xf333333333333333ull,
    0xfcccccccccccccccull,
    0xfaaaaaaaaaaaaaaaull,
    0xfe64a8e262ce862cull,
    0xf861861861861861ull,
    0xfefde7bf79efde7bull,
    0xf189c6169c396863ull
};
const unsigned short cards[]={5841,16937,3686,5360,5852,15011,6145,16578,17888,17306,21518,11024,20557,20818,21218,13527,22213,8339,1111,9444};
const unsigned flags[]={0,16,16384,32768,524288,1048576,2097152,1073741824,2147483647};

void prepare(int index,int n)
{
    const int g=index-24;
    const int side=n%2;
    const int slot=n%13;
    calls=0;
    bad=false;
    expectedSlot=n*37-35;
    expectedSkill=index;
    const int skillReply[]={0,5,-2};
    reply=g<0 ? skillReply[(n/6)%3] : (n>=60?-8:0);
    const unsigned short events[]={18,6,24,7,18};
    current.cardID=cards[n%20];
    current.player=static_cast<unsigned short>(side);
    current.position=static_cast<unsigned short>(slot);
    current.event=events[n%5];
    current.unknown[1]=static_cast<unsigned short>(n/3);
    current.eventData=n%7==3?8192:0;
    board.phase=(n/2)%6;
    board.turnPlayer=(n/3)%2;
    board.turnNumber=n%2;
    board.rules=(n/4)&1;
    board.flags=side?0x40000:0;
    context.location=n%4<2?13:16;
    context.amount=n%3?300u:static_cast<unsigned>(-750);
    battle.player=static_cast<signed char>(n%4?1-side:side);
    battle.direct=n%3!=1;
    battle.position=static_cast<short>(slot);
    const int banished[]={-1,3,7,2,8};
    const unsigned short heads[]={0,1,1,1,1,1,256};
    for (int s=0;s<2;++s)
    {
        auto& pl=board.players[s];
        pl.encodedLife=(4000+s*500)^(key & 0xffffu);
        pl.handCount=n%11?(n+3*s)%9:0;
        pl.deckCount=(n+2*s)%5;
        pl.graveyardCount=(13*n+s*8)%32;
        pl.extraDeckCount=(n+s)%3;
        pl.banishedCount=banished[(s+n/3)%5];
        pl.firstLink=heads[(n+s)%7];
        pl.flags=flags[(n+s*4)%9];
        for (int pos=0;pos<13;++pos)
        {
            auto& field=pl.positions[pos];
            field.cardID=(n/2+s+pos)%4<2?0:9012;
            field.faceUp=static_cast<unsigned char>((n+s)%3);
            field.status=((n+s+pos)%5==0?0x20:0)|(n%3?0x200:0)|(n%4<2?0x2000000:0);
        }
    }
    const unsigned short id=g==24?16882:g==44?19904:g==46||g==54?20334:g==51?20593:3000;
    for (int j=1;j<=2;++j)
    {
        auto& link=board.links[j];
        link.cardID=j==2||n%4==0?id:999;
        link.type=n%5==1?6:0x85;
        link.value=j==2?3:-1;
        link.next=j==1?2:0;
    }
}
}
extern "C" __declspec(dllexport) int runGatesTests()
{
    using namespace steam_gates;
    for (int i=0;i<79;++i)
    for (int n=0;n<64;++n)
    {
        prepare(i,n);
        const int expectedCalls=i>=24||board.phase==2||board.phase==4;
        const int actual=i<24 ? skills[i](expectedSlot) : guards[i-24](&current,nullptr);
        if (bad || calls!=expectedCalls || actual!=static_cast<int>((results[i]>>n)&1))
            return i+1;
    }
    return 0;
}
