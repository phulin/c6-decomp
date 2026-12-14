#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder : public ScalerPropertyBuilder<GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
};

} // namespace GameCore::Definition
