#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExcludedDistrict; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using ExcludedDistrictCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::ExcludedDistrict>;

} // namespace GameCore::Definition
