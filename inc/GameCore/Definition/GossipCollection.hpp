#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Gossip; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GossipCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Gossip>;

} // namespace GameCore::Definition
