#pragma once

#include "Data/TypedVariant.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace Simulation::Modifiers::Property {

enum class Storage { scalar, player_buffer };

// Remove converts the replacement according to the original Value.
bool write(Data::TypedVariantMap& properties, std::uint32_t key, const std::string& original,
           const std::string& value, Storage storage = Storage::scalar);

} // namespace Simulation::Modifiers::Property
