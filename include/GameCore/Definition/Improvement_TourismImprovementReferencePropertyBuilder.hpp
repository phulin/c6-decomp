#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_TourismImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_TourismImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bc0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
