#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureUnitMovementsPropertyBuilder : public CollectionPropertyBuilder<FeatureUnitMovementsPropertyBuilder, Feature_UnitMovementReferenceCollection> {
public:
    // XP2 declaration 0x2293200
    static const char * GetPropertySql();
    // XP2 declaration 0x2293290
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
};

} // namespace GameCore::Definition
