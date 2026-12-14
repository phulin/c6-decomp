#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ac0
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
