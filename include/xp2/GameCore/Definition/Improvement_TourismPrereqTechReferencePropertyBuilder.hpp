#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_TourismPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298c10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c20
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
