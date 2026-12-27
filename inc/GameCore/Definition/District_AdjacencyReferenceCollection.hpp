#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District_Adjacency; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using District_AdjacencyReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>;

} // namespace GameCore::Definition
