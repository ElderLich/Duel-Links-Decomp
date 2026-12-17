extern "C" __declspec(dllexport) int requiredTunerCount(int cardId) noexcept
{
    switch (cardId) {
    case 9119:
    case 9394:
    case 12080:
    case 12449:
    case 12781:
    case 20607:
    case 22723:
        return 2;
    case 14957:
        return 3;
    case 22547:
        return 4;
    default:
        return 1;
    }
}
