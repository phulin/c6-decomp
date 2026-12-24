#pragma once

// C++ translation of the expansion map script DLC/Expansion2/Maps/Pangaea.lua
// and the scripts it includes. It is host code with no XP2 address: the
// original runs in the executable's Lua VM, reached from
// Map::Generator::GenerateRandomMap (0x2d01c30). With C6_NATIVE_SCRIPTS
// defined, that method calls GenerateNativePangaea instead.

#include "Host/Scripting/Maps/Game.hpp"

namespace Host::Scripting::Maps {

// GenerateMap(). Makes the same draws, in the same order, and the same
// changes to the map as the Lua script. Returns false where that would
// raise an error, leaving the map as it was at that point.
bool GeneratePangaea(Game& game, const Rules& rules);

// GeneratePangaea on the game's map, defined in NativeGame.cpp.
bool GenerateNativePangaea();
// Whether a map script path names the script above.
bool IsPangaea(const wchar_t* path);

} // namespace Host::Scripting::Maps
