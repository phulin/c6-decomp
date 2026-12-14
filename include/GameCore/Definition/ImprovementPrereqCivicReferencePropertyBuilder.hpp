#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297710
    static const char * GetPropertySql();
    // XP2 declaration 0x2297720
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
