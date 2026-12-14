#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitOperationPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e60
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
