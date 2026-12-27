#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CityName; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using CityNameReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CityName>;

} // namespace GameCore::Definition
