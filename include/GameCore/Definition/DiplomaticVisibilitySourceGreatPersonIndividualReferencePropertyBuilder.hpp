#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
};

} // namespace GameCore::Definition
