#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class GreatPersonIndividual; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296040
    static const char * GetPropertySql();
    // XP2 declaration 0x2296050
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
