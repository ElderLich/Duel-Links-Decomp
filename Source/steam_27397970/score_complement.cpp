// Cap the signed input first. Use unsigned subtraction to keep the low 32 bits for negative values.
extern "C" __declspec(dllexport) unsigned int complementWithFloor(int value) noexcept
{
    const int capped = value > 999999 ? 999999 : value;
    return 1000000u - static_cast<unsigned int>(capped);
}
