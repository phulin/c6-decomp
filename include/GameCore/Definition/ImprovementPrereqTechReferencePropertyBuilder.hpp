#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2297740
    static const char * GetPropertySql();
    // XP2 declaration 0x2297750
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
