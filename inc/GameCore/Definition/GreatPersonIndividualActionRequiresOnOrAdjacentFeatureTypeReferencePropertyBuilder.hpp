#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class GreatPersonIndividual; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296010
    static const char * GetPropertySql();
    // XP2 declaration 0x2296020
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference);
};

} // namespace GameCore::Definition
