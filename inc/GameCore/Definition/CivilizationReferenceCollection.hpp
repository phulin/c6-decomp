#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using CivilizationReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>;

} // namespace GameCore::Definition
