#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitOperationTargetDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2324eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324ec0
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::District * targetDistrictReference);
};

} // namespace GameCore::Definition
