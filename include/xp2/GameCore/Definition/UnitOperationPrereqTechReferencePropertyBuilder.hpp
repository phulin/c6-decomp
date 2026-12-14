#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitOperationPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e90
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
