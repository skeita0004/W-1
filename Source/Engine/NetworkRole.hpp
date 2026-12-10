#pragma once

#include <cstdint>

enum class NetworkRole : uint8_t
{
    NONE = 0,
    SERVER,
    CLIENT,
    MAX
};