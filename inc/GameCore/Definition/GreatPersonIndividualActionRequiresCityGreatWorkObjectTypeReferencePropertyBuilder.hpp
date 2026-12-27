#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonIndividual; }
namespace GameCore::Definition { class GreatWorkObjectType; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f90
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
};

} // namespace GameCore::Definition
