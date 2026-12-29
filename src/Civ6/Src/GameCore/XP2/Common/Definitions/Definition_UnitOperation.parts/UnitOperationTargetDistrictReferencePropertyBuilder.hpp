#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class UnitOperation; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitOperationTargetDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324ec0
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::District * targetDistrictReference);
};

} // namespace GameCore::Definition
