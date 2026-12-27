#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MutuallyExclusiveDistrict; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using MutuallyExclusiveDistrictReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>;

} // namespace GameCore::Definition
