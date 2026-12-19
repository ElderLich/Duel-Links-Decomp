#pragma once

// The lookup returns an 80-byte row. Only the property field is named here.
struct PropertyRecord
{
    unsigned char prefix[64];
    unsigned long long properties;
    unsigned char remainder[8];
};

static_assert(sizeof(PropertyRecord) == 80);
static_assert(__builtin_offsetof(PropertyRecord, properties) == 64);
