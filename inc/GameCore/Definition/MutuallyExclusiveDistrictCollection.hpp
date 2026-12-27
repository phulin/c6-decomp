#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MutuallyExclusiveDistrict; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using MutuallyExclusiveDistrictCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveDistrict>;

} // namespace GameCore::Definition
