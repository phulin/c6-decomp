#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Policy; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & GetPolicyDefinitions();

} // namespace GameCore::Definitions
