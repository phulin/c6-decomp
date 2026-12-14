#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeTribeNamesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>">> {
public:
    // XP2 declaration 0x22837a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283830
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames);
};

} // namespace GameCore::Definition
