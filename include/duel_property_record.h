#pragma once

// Steam lookup records have an 80-byte stride.
struct PropertyRecord
{
    unsigned char prefix[8];
    unsigned long long groups;
    unsigned flags;
    unsigned char reserved[44];
    unsigned long long properties;
    unsigned char remainder[8];
};

static_assert(sizeof(PropertyRecord) == 80);
static_assert(__builtin_offsetof(PropertyRecord, groups) == 8);
static_assert(__builtin_offsetof(PropertyRecord, flags) == 16);
static_assert(__builtin_offsetof(PropertyRecord, properties) == 64);
