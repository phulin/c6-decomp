#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using FeatureReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>;

} // namespace GameCore::Definition
