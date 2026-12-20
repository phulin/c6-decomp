#pragma once

#include "GameCore/Interfaces/ScriptSystem.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/StringStream.hpp"

namespace Simulation::UnitScript {
void WriteMap(std::ostream&, const GameCore::Lua::Parameters&);
void ReadMap(std::istream&, GameCore::Lua::Parameters&);
}
