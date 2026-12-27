#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CorporationName; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using CorporationNameCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::CorporationName>;

} // namespace GameCore::Definition
