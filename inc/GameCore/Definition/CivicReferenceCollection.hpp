#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using CivicReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>;

} // namespace GameCore::Definition
