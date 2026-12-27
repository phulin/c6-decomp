#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & GetDistrictDefinitions();

} // namespace GameCore::Definitions
