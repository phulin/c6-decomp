#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2297710
    static const char * GetPropertySql();
    // XP2 declaration 0x2297720
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
