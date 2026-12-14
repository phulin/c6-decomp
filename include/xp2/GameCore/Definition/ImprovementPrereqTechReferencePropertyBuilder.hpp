#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2297740
    static const char * GetPropertySql();
    // XP2 declaration 0x2297750
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
