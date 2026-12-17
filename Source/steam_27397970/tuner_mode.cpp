extern "C" __declspec(dllexport) int tunerOnlyMode(int cardId) noexcept
{
    switch (cardId) {
    case 8334:
    case 18506:
    case 18826:
    case 22145:
    case 22193:
    case 22194:
    case 22551:
    case 25635:
        return 1;
    case 21957:
    case 21958:
    case 21959:
    case 21960:
    case 22550:
        return 2;
    default:
        return 0;
    }
}
