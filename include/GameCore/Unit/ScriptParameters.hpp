#pragma once

#include "GameCore/Interfaces/ScriptSystem.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/StringStream.hpp"

namespace Simulation::UnitScript {
void WriteMap(std::ostream&, const GameCore::Lua::Parameters&);
void ReadMap(std::istream&, GameCore::Lua::Parameters&);

// Route the same message codecs through a borrowed stream service when supplied.
void WriteFields(Serialization::OStream&, const std::function<void(std::ostream&)>&);
void ReadFields(Serialization::IStream&, const std::function<void(std::istream&)>&);
}
