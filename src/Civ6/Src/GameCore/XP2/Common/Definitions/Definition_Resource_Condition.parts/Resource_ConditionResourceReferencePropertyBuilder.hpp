#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Resource_Condition; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Resource_ConditionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConditionResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320470
    static const char * GetPropertySql();
    // XP2 declaration 0x2320490
    static void AssignProperty(GameCore::Definition::Resource_Condition * resource_Condition, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
