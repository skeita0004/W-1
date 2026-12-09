#pragma once

#include <cstdint>

enum class NetworkRole : uint8_t
{
    SERVER = 0,
    CLIENT,
    MAX
};