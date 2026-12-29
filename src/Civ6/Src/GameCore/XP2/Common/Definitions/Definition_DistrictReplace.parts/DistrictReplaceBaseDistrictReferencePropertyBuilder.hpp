#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class DistrictReplace; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DistrictReplaceBaseDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f990
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9c0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * baseDistrictReference);
};

} // namespace GameCore::Definition
