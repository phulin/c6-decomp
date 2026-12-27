#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticAction; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionTargetPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bcc0
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * targetPrereqTechReference);
};

} // namespace GameCore::Definition
