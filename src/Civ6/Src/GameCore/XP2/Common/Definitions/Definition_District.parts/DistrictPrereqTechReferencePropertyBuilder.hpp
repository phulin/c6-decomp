#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DistrictPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ee50
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee60
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
