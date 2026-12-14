#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298e50
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e80
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
