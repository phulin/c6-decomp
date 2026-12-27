#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Notification; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NotificationCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>;

} // namespace GameCore::Definition
