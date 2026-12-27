#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ObsoletePolicy; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using ObsoletePolicyCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::ObsoletePolicy>;

} // namespace GameCore::Definition
