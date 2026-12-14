#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class FeatureUnitMovementsPropertyBuilder : public CollectionPropertyBuilder<FeatureUnitMovementsPropertyBuilder, Feature_UnitMovementReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
};

} // namespace GameCore::Definition
