#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidResourceImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298e50
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e80
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
