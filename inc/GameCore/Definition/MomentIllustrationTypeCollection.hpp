#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MomentIllustrationType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MomentIllustrationTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MomentIllustrationType>;

} // namespace GameCore::Definition
