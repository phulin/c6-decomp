#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ResourceReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource>;

} // namespace GameCore::Definition
