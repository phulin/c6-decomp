#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f90
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
};

} // namespace xp2::GameCore::Definition
