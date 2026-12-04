#pragma once
#include <array>
namespace skelly::playground {
inline constexpr std::array<unsigned,4> finalListeningFlags{{5,0,0,0}};
static_assert(finalListeningFlags[1]==0 && finalListeningFlags[2]==0);
}
