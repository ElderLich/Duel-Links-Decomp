#include "actions.hpp"

namespace
{
using namespace steam_actions;
Effect effect{};
// Only pointer identity is tested. The input remains opaque to these callbacks.
int inputToken;
EffectInput* input;
steam_callbacks::DuelState duel{};
BattleState battle{};
PaymentState payment{};

int path;
bool wrongInput;
int passedMode;
int allow;
int stop;

void record(int step, Effect* current, EffectInput* second = input) noexcept
{
    wrongInput |= current != &effect || second != input;
    path = path * 10 + step;
}
}

namespace steam_callbacks
{
DuelState* duelState = &duel;
extern "C" int chooseMode(Effect* current, EffectInput* second, int mode) noexcept
{
    record(1, current, second);
    passedMode = mode;
    return -23;
}
extern "C" int resolveMode(Effect* current, EffectInput* second, int mode) noexcept
{
    record(2, current, second);
    passedMode = mode;
    return 17;
}
}

namespace steam_actions
{
BattleState* battleState = &battle;
PaymentState* paymentState = &payment;
extern "C" int processPayment(Effect* current, EffectInput* second, int mode) noexcept
{
    record(3, current, second);
    passedMode = mode;
    return -7;
}
extern "C" void queueModeSixteen(Effect* current) noexcept { record(4, current); }
extern "C" int applyFixedDamage(Effect* current) noexcept
{
    record(5, current);
    return 19;
}
extern "C" int phaseForPlayer(unsigned player, int cardID, unsigned mode) noexcept
{
    return player == 0x11220001u && cardID == -6 && mode == 77 ? -5 : 6;
}
extern "C" int resolveAction(Effect* current, EffectInput* second, unsigned mode) noexcept
{
    record(6, current, second);
    passedMode = static_cast<int>(mode);
    return -2;
}
extern "C" int lifePayment(Effect* current, EffectInput* second) noexcept
{
    record(7, current, second);
    return -37;
}
extern "C" int recheckAction(Effect* current, EffectInput* second) noexcept
{
    record(1, current, second);
    return allow;
}
extern "C" int shouldStopPayment(Effect* current) noexcept
{
    record(2, current);
    return stop;
}
extern "C" void stopPayment(Effect* current) noexcept { record(3, current); }
extern "C" int continuePayment(Effect* current, EffectInput* second) noexcept
{
    record(4, current, second);
    return 37;
}
}

extern "C" __declspec(dllexport) int runActionsTests()
{
    using namespace steam_actions;
    input = static_cast<EffectInput*>(static_cast<void*>(&inputToken));
    wrongInput = false;
    path = 0;
    passedMode = -1;
    if (zeroAdmission(nullptr, nullptr) || zeroAdmission(&effect, input)) return 1;
    if (resolveWithModeZero(&effect, input) != 17 || path != 2 || passedMode) return 2;
    passedMode = -1;
    if (payWithModeZero(&effect, input) != -7 || path != 23 || passedMode) return 3;

    using Choice = decltype(&chooseWithMode111);
    const Choice prompts[] = {
        chooseWithMode111, chooseWithMode124, chooseWithMode100, chooseWithMode281,
        chooseWithMode119, chooseWithMode133, chooseWithMode210, chooseWithMode78,
        chooseWithMode293, chooseWithMode58, chooseWithMode282, chooseWithMode392, chooseWithMode101
    };
    const int expected[] = {111, 124, 100, 281, 119, 133, 210, 78, 293, 58, 282, 392, 101};
    static_assert(sizeof(prompts) / sizeof(*prompts) == sizeof(expected) / sizeof(*expected));
    unsigned index = 0;
    for (Choice prompt : prompts)
    {
        path = 0;
        if (prompt(&effect, input) != -23 || path != 1 || passedMode != expected[index++])
            return 4;
    }
    effect.event = 4;
    if (matchesEventFour(&effect, nullptr) != 1) return 5;
    effect.event = 260;
    if (matchesEventFour(&effect, nullptr)) return 6;
    path = 0;
    if (requestModeSixteen(&effect) || path != 4) return 7;
    if (resolveFixedDamage(&effect) || path != 45) return 8;
    battle.beforeGate[1] = 1;
    battle.gate = 0;
    if (battleByteIsClear(nullptr, nullptr) != 1) return 9;
    battle.gate = 128;
    if (battleByteIsClear(&effect, input)) return 10;
    duel.sideFlag = 0x11220000u;
    if (forwardPhaseForSide(1, -6, 77) != -5) return 11;
    if (requestDefaultResolution(&effect, input) || path != 456 || passedMode) return 12;
    if (forwardLifePayment(&effect, input) != -37 || path != 4567) return 13;

    for (int stage = -1; stage <= 1; ++stage)
    {
        payment.stage = stage;
        for (allow = -1; allow <= 1; ++allow)
        {
            for (stop = -1; stop <= 1; ++stop)
            {
                const int sequence = stage ? 4 : !allow ? 1 : stop ? 123 : 124;
                const int result = stage || (allow && !stop) ? 37 : -1;
                path = 0;
                if (recheckPayment(&effect, input) != result || path != sequence) return 14;
                path = 0;
                if (forwardPaymentRecheck(&effect, input) != result || path != sequence) return 15;
            }
        }
    }
    return wrongInput ? 16 : 0;
}
