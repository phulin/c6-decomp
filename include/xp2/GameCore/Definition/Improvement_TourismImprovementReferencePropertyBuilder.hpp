#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_TourismImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bc0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
