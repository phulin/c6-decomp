#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Government; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using GovernmentReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>;

} // namespace GameCore::Definition
