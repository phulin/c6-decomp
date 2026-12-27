#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Happiness; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using HappinessCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>;

} // namespace GameCore::Definition
