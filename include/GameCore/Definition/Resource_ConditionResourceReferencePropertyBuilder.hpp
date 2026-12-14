#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_ConditionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320470
    static const char * GetPropertySql();
    // XP2 declaration 0x2320490
    static void AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
