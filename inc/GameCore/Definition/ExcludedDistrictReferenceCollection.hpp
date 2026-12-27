#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ExcludedDistrict; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ExcludedDistrictReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>;

} // namespace GameCore::Definition
