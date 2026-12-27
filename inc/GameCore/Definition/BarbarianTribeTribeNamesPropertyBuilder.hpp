#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BarbarianTribe; }
namespace GameCore::Definition { class BarbarianTribeName; }

#include "GameCore/Definition/BarbarianTribeNameReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BarbarianTribeTribeNamesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName> > {
public:
    // XP2 declaration 0x22837a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283830
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
};

} // namespace GameCore::Definition
