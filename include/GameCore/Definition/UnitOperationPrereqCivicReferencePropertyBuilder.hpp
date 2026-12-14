#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitOperationPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e60
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
