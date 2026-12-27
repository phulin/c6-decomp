#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class GreatPersonIndividual; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296070
    static const char * GetPropertySql();
    // XP2 declaration 0x2296080
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
