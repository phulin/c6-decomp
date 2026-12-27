#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Feature_UnitMovement; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Feature_UnitMovementReferenceCollection.hpp"

namespace GameCore::Definition {

class FeatureUnitMovementsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::FeatureUnitMovementsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> > {
public:
    // XP2 declaration 0x2293200
    static const char * GetPropertySql();
    // XP2 declaration 0x2293290
    static void AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
};

} // namespace GameCore::Definition
