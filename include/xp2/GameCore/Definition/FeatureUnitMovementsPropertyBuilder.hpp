#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class FeatureUnitMovementsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::FeatureUnitMovementsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>">> {
public:
    // XP2 declaration 0x2293200
    static const char * GetPropertySql();
    // XP2 declaration 0x2293290
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
};

} // namespace xp2::GameCore::Definition
