#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ScoringLineItem; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using ScoringLineItemReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>;

} // namespace GameCore::Definition
