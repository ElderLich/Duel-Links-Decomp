#include "fields.hpp"
namespace steam_fields
{
namespace
{
FieldState field;
BattlePair battle;
PromptState prompt;
PromptState alternate;
Effect e;
int placeholder;
auto input=static_cast<EffectInput*>(static_cast<void*>(&placeholder));
auto entry=static_cast<Attachment*>(static_cast<void*>(&placeholder));
int p, z, response, follow, mode, kind, calls, fields, aux;
unsigned mask, second;
bool bad, swapPrompt;
void reset()
{
    fieldState=&field;
    battlePair=&battle;
    promptState=&prompt;
    e.cardID=9111;
    e.player=0;
    e.position=4;
    e.unknown[3]=0;
    e.unknown[7]=361;
    e.unknown[12]=0;
    e.unknown[13]=0;
    e.unknown[14]=0;
    e.choice=0;
    e.event=15;
    e.eventData=0;
    p=1;
    z=8;
    field.turnPlayer=0;
    field.phase=3;
    prompt.count=3;
    prompt.stage=0;
    prompt.step=66;
    alternate.stage=8;
    alternate.step=42;
    battle={0,1,0,{},3,8};
    for (auto& side:field.players)
        for (auto& slot:side.positions)
            slot={};
    response=-7;
    follow=9;
    calls=fields=kind=aux=mode=0;
    mask=second=0;
    bad=swapPrompt=false;
}
int after(int tag, bool fits)
{
    bad|=!fits || kind!=tag;
    ++calls;
    return follow;
}
bool slot(int side, int pos) { return side==p && pos==z; }
bool original(const Effect* effect, int side, int pos) { return effect==&e && slot(side,pos); }
bool result(int actual,int expected,int n,int count)
{
    return !bad && actual==expected && fields==n && calls==count;
}
}
FieldState* fieldState=&field;
BattlePair* battlePair=&battle;
PromptState* promptState=&prompt;
extern "C"
{
int testSourceSideMonster(const Effect* a,int b,int c) noexcept { return after(40,original(a,b,c)); }
int hasCardAttached(int a,int b,int c) noexcept { return after(44,slot(a,b)&&c==8338); }
int testDefaultFieldRule(const Effect* a,int b,int c) noexcept { return after(46,original(a,b,c)); }
int checkBackRowType(int a,int b) noexcept { return after(47,slot(a,b)); }
int attachmentToSource(int a,int b,int c,int d) noexcept { return after(53,slot(a,b)&&c==e.player&&d==e.position); }
int linkedFromSource(int a,int b,int c,int d) noexcept { return after(54,slot(a,b)&&c==e.player&&d==e.position); }
int sameCardIdentity(int a,int b) noexcept { return after(56,a==23456&&b==24407&&calls==1); }
int canChangeFieldPosition(int a,int b,int c,int d,int f) noexcept
{ return after(58,a==e.player&&slot(b,c)&&!d&&f==1); }
int isListedPosition(const Effect* a,int b,int c) noexcept { return after(61,original(a,b,c)); }
int excludedFieldCard(int a,int b,int c) noexcept { return after(63,slot(a,b)&&c==aux); }
unsigned short findLinkedPosition(int a,int b) noexcept
{ return static_cast<unsigned short>(after(66,a==e.player&&b==e.position)); }
int positionValue(const Effect* a,int b,int c,unsigned* d) noexcept { return after(70,!a&&slot(b,c)&&!d); }
int checkTurnPlayerTarget(unsigned a,int b,int c,int d,int f,int g) noexcept
{ return after(72,a==field.turnPlayer&&slot(b,c)&&d==-1&&f==3&&!g); }
int continueChoice(Effect* a,EffectInput* b) noexcept
{
    if (swapPrompt) promptState=&alternate;
    return after(73,a==&e&&b==input);
}
const Attachment* findAttachment(unsigned a,int b,int c) noexcept
{ return after(75,a==60002&&b==e.cardID&&c==4) ? entry : nullptr; }
}
}

namespace steam_dispatch
{
extern "C" int classifyFieldMonster(unsigned player, int position, int mode) noexcept
{
    return steam_fields::after(49, steam_fields::slot(static_cast<int>(player), position) && !mode);
}

extern "C" int resolveMonsterLevel(const FieldStats* stats, unsigned player, int position, int mode) noexcept
{
    return steam_fields::after(52, !stats && steam_fields::slot(static_cast<int>(player), position) && !mode);
}

extern "C" int fieldCardID(unsigned player, int position) noexcept
{
    steam_fields::after(56, steam_fields::slot(static_cast<int>(player), position) && !steam_fields::calls);
    return 23456;
}
}

namespace steam_callbacks
{
extern "C" int testField(const Effect* a,int b,int c,unsigned m,int f,unsigned g) noexcept
{
    using namespace steam_fields;
    bad|=!original(a,b,c) || f!=0 || g!=0 || m!=(fields?second:mask) || calls!=0;
    return fields++ ? follow:response;
}
extern "C" int chooseMode(Effect* a,EffectInput* b,int m) noexcept
{
    using namespace steam_fields;
    if (swapPrompt) promptState=&alternate;
    return after(99,a==&e&&b==input&&m==mode);
}
}

extern "C" __declspec(dllexport) int runFieldsTests()
{
    using namespace steam_fields;
    const int replies[]={0,-3,1,4,7,8,105};
    for (int side=0;side!=2;++side)
    for (int r:replies)
    {
        reset();
        e.player=static_cast<unsigned short>(side);
        kind=99; follow=r; mode=342;
        if (!result(requestMode342(&e,input),r,0,1)) return 1;
        mode=101; calls=0; e.position=6;
        if (!result(requestMode101InMonsterZone(&e,input),r,0,1)) return 2;
        e.position=7; calls=0;
        if (!result(requestMode101InMonsterZone(&e,input),1,0,0)) return 2;

        const struct { steam_callbacks::FieldTest test; unsigned bits; bool normalize; } rules[]={
            {ownMonsterWithSearchCheck, 0x2011, false},
            {opposingMonsterWithTypeChecks, 0x100412, false},
            {faceDownOpposingMonster, 0x1a, false},
            {relaxedCheckedOpposingMonster, 0xc12, false},
            {checkedFaceDownOpposingCard, 0x47a, false},
            {checkedOtherFaceDownBackRow, 0x41448, false},
            {relaxedCheckedMonster, 0xc10, false},
            {opposingFaceUpMonsterWithStanceCheck, 0x80496, false},
            {standardCheckedFaceUpMonster, 0x1414, false},
            {opposingFaceUpMonsterWithExtraRestrictions, 0x80416, false},
            {faceDownOpposingBackRow, 0x4a, false},
            {standardCheckedFaceUpBackRow, 0x1444, false},
            {opposingMonsterWithCombinedChecks, 0x200412, false},
            {faceUpMonsterWithSearchCheck, 0x2414, false},
            {checkedOwnFaceUpMonster, 0x415, false},
            {fieldOnEitherSide, 0x70, false},
            {opposingFieldWithCombinedChecks, 0x200472, false},
            {opposingMonsterWithExtraRestrictions, 0x80412, false},
            {checkedOpposingFieldForSearch, 0x2472, false},
            {otherFaceUpBackRow, 0x41044, false},
            {checkedOwnMonster, 0x411, false},
            {opposingFaceUpMonsterWithStatus, 0x800016, false},
            {checkedFaceUpOpposingField, 0x1476, false},
            {checkedOtherFaceUpBackRow, 0x41444, false},
            {opposingMonsterWithEligibilityCheck, 0x412, false},
            {checkedFaceDownField, 0x1478, false},
            {standardFaceDownOpposingBackRow, 0x104a, false},
            {flaggedOpposingMonsterWithStanceCheck, 0x880496, false},
            {standardFaceUpOpposingBackRow, 0x1046, false},
            {checkedFaceUpField, 0x1474, false},
            {monsterWithExtraRestrictions, 0x80410, false},
            {faceUpMonsterOnEitherSide, 0x14, false},
            {opposingMonsterWithOverlayCheck, 0x1000812, false},
            {ownSpecialZoneWithStandardCheck, 0x1061, false},
            {relaxedFaceUpOpponentWithTypeCheck, 0x100816, false},
            {matchesOpposingFieldType, 0x100472, true},
            {matchesRestrictedOpposingMonster, 0x80012, true},
            {matchesFaceDownOpponentStance, 0x191a, true},
        };
        int n=2;
        for (const auto& rule:rules)
        {
            reset(); p=side; z=side?2:11; response=r; mask=rule.bits;
            if (!result(rule.test(&e,p,z),rule.normalize ? (r!=0):r,1,0)) return n+1;
            ++n;
        }

        reset(); p=side; mask=0x800416; kind=40; response=r;
        if (!result(testMonsterBySourceSide(&e,p,z),side?r:9,side,1-side)) return 41;
        for (z=11;z<=13;++z)
        {
            fields=calls=0; mask=0x1000;
            if (!result(matchesStandardFieldZone(&e,p,z),z==12&&r,z==12,0)) return 42;
            fields=0; mask=0x100000;
            if (!result(matchesFieldZoneWithTypeCheck(&e,p,z),z==12&&r,z==12,0)) return 43;
        }
        for (unsigned short choice=0;choice<=3;++choice)
        {
            reset(); p=side; e.choice=choice; response=r; mask=choice==1?0x60011:0x20012;
            const bool valid=choice==1||choice==2;
            if (!result(testMonsterForSideChoice(&e,p,z),valid?r:0,valid,0)) return 44;
        }
        for (unsigned short count=0;count<=6;++count)
        {
            reset(); p=side; e.unknown[12]=count; response=r;
            mask=count>=5?0x41440:count>=2?0x41448:0x41444;
            if (!result(testBackRowBySelectionCount(&e,p,z),r,1,0)) return 46;
        }
        for (unsigned short key=5893;key<=5898;++key)
        {
            reset(); p=side; e.unknown[14]=key; kind=46; response=r;
            mask=key==5894?0x1410:0x1440;
            const bool fixed=key==5894||key==5897;
            if (!result(testZoneForRecordedCard(&e,p,z),fixed?r:9,fixed,!fixed)) return 47;
        }
        for (int first=0;first<=1;++first)
        {
            const int check=first ? -3 : 0;
            reset(); p=side; mask=0x80491; response=check; kind=44; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(testMonsterWithAttachment8338(&e,p,z),first?r:0,1,first)) return 45;
            reset(); p=side; mask=0x425; response=check; kind=47; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesOwnFaceUpSpellType(&e,p,z),first&&r,1,first)) return 48;
            reset(); p=side; mask=0x200441; response=check; kind=47; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesOwnBackRowType(&e,p,z),first&&r,1,first)) return 49;
            reset(); p=side; mask=0x814; response=check; kind=49; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(hasPositiveMonsterClass(&e,p,z),first&&r>0,1,first)) return 50;
            reset(); p=side; mask=0x1016; response=check; kind=52; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesFaceUpOpponentAtLevelFour(&e,p,z),first&&r==4,1,first)) return 53;
            reset(); p=side; mask=0x49; response=check; kind=53; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesFaceDownCardLinkedToSource(&e,p,z),first&&r,1,first)) return 54;
            reset(); p=side; mask=0x4021; response=check; kind=54; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesOwnSpellLinkedFromSource(&e,p,z),first&&r,1,first)) return 55;
            reset(); p=side; mask=0x45a; response=check; kind=53; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesUnlinkedOpposingSetCard(&e,p,z),first&&!r,1,first)) return 56;
            reset(); p=side; mask=0x1814; response=check; kind=56; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(matchesFaceUpCard24407(&e,p,z),first&&r,1,first*2)) return 57;
            reset(); p=side; mask=0x416; response=check; kind=58; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(canChangeCheckedOpponentPosition(&e,p,z),first&&r,1,first)) return 59;
            reset(); p=side; mask=0x16; response=check; kind=58; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(canChangeFaceUpOpponentPosition(&e,p,z),first&&r,1,first)) return 60;
            reset(); p=side; mask=0x816; response=check; kind=58; follow=r; e.player=static_cast<unsigned short>(1-side);
            if (!result(canChangeRelaxedOpponentPosition(&e,p,z),first&&r,1,first)) return 61;
            reset(); p=side; mask=0x814; response=check; kind=72; follow=r; e.player=static_cast<unsigned short>(1-side);
            field.turnPlayer=1-side;
            if (!result(matchesTurnPlayerTarget(&e,p,z),first&&r,1,first)) return 73;
            reset(); p=side; mask=0x1010; response=check; kind=75; follow=r; e.player=static_cast<unsigned short>(1-side);
            field.players[side].positions[z].attachment=60002;
            if (!result(matchesSourceAttachmentOfTypeFour(&e,p,z),first&&r,1,first)) return 76;
            for (int bit=0;bit<=1;++bit)
            {
                reset(); p=side+2; z=6; response=check;
                field.players[side].positions[z].flags=bit?0x10:0xffffffef;
                mask=0x1010;
                if (!result(matchesMonsterWithFlagFour(&e,p,z),first&&bit,1,0)) return 51;
                mask=0x100412; fields=0;
                if (!result(matchesOpposingMonsterWithFlagFour(&e,p,z),first&&bit,1,0)) return 52;
                reset(); p=side; response=check; e.unknown[14]=bit?4:0; kind=52; follow=r; mask=0x1814;
                if (!result(matchesRecordedMonsterLevel(&e,p,z),first&&bit&&r==4,1,first&&bit)) return 58;
                reset(); p=side; response=check; e.unknown[3]=static_cast<unsigned short>(bit); follow=r;
                kind=61; mask=0x80094;
                if (!result(matchesListedFaceUpMonster(&e,p,z),first&&(!bit||r),1,first&&bit)) return 62;
                reset(); p=side; response=check; e.unknown[3]=static_cast<unsigned short>(bit); follow=r;
                mask=0x1470; second=0x44;
                if (!result(matchesFaceUpBackRowOutsideSearch(&e,p,z),first&&(bit||r),1+(first&&!bit),0)) return 68;
                fields=0; mask=0x100470; second=0x60;
                if (!result(matchesSpecialZoneOutsideSearch(&e,p,z),first&&(bit||r),1+(first&&!bit),0)) return 69;
                fields=0; mask=0x1118; second=0x4040000;
                if (!result(matchesFaceDownMonsterOutsideSearch(&e,p,z),first&&(bit||r),1+(first&&!bit),0)) return 70;
                reset(); p=side; response=check; mask=0x419; kind=70; follow=r;
                e.cardID=bit?7933:7934;
                if (!result(matchesFaceDownMonsterForCard7933(&e,p,z),first&&(!bit||(r!=0&&r<=7)),1,first&&bit)) return 71;
                reset(); p=side; response=check; z=bit?3:8; mask=0x411;
                if (!result(matchesOwnMonsterOutsideSecondBattleSlot(&e,p,z),first&&(!side||bit),1,0)) return 72;
                for (int phase=2;phase<=3;++phase)
                for (int flag=0;flag<=1;++flag)
                {
                    fields=0; mask=0x40014; field.phase=phase; battle.skipSecond=static_cast<unsigned char>(flag);
                    if (!result(matchesBattlePairInPhaseThree(&e,p,z),first&&phase==3&&
                        ((!side&&bit)||(side&&!bit&&!flag)),1,0)) return 75;
                }
            }
            for (int t=0;t!=4;++t)
            {
                reset(); p=side; response=check; mask=0x10;
                e.event=t==1?14:15;
                e.eventData=0xffc059ca | ((p^(t==2))<<16) | ((z+(t==3))<<17);
                if (!result(matchesEventMonsterPosition(&e,p,z),first&&!t,1,0)) return 63;
                reset(); p=side; response=check; kind=66; mask=0x80094;
                follow=t==1?65535:(p^(t==2))|((z+(t==3))<<8);
                if (!result(matchesFirstLinkedMonster(&e,p,z),first&&!t,1,first)) return 67;
            }
            reset(); p=side; kind=63; follow=first; response=check; prompt.count=r; aux=r>0;
            mask=0x40074;
            if (!result(matchesOtherFaceUpCardWithoutExclusion(&e,p,z),0,1,first)) return 64;
            fields=calls=0; mask=0x76;
            if (!result(matchesFaceUpOpponentWithoutExclusion(&e,p,z),0,1,first)) return 65;
            fields=calls=0; mask=0x40074; follow=0;
            if (!result(matchesOtherFaceUpCardWithoutExclusion(&e,p,z),first,1,first)) return 64;
            fields=calls=0; mask=0x76;
            if (!result(matchesFaceUpOpponentWithoutExclusion(&e,p,z),first,1,first)) return 65;
        }
        for (int t=0;t<5;++t)
        {
            reset(); e.player=static_cast<unsigned short>(side+2); e.position=t==2?13:12; e.event=t==1?2:1;
            auto& current=field.players[side].positions[12];
            current.card.flags=t==3?0xb4fe:0xb4ff;
            current.status=t==4?0x400:0x200;
            mode=101; kind=99; follow=r;
            if (!result(promptForCurrentFieldInstance(&e,input),t?1:r,0,!t)) return 66;
        }
        for (unsigned stage=0;stage<3;++stage)
        for (int request=0;request<2;++request)
        {
            reset(); e.eventData=request?0x280:0; prompt.stage=stage; kind=stage?73:99; mode=281;
            follow=r; swapPrompt=side!=0;
            const bool called=stage<2&&request;
            const bool advance=stage<2&&(!request||r);
            if (!result(advanceTwoStageChoice(&e,input),advance&&stage==1,0,called)) return 74;
            const bool useAlternate=side&&called;
            if (prompt.stage!=((advance&&!useAlternate)?1-stage:stage)
                || prompt.step!=((advance&&!useAlternate&&!stage)?0u:66u)
                || alternate.stage!=((advance&&useAlternate)?(stage?0u:9u):8u)
                || alternate.step!=((advance&&useAlternate&&!stage)?0u:42u)) return 74;
        }
        const unsigned short ids[]={7153,7153,15344,23325,15343};
        for (int t=0;t!=5;++t)
        for (int loc=0;loc!=3;++loc)
        {
            reset(); p=side; z=loc==2?12:11; response=r; mask=0x4a;
            field.players[side].positions[z].flags=loc==1?0x400:0x200;
            e.cardID=ids[t]; e.unknown[13]=t==0?1:2;
            const bool bypass=loc!=0&&t>0&&t<4;
            if (!result(testRestrictedFaceDownBackRow(&e,p,z),bypass?0:r,!bypass,0)) return 77;
        }
    }
    return 0;
}
