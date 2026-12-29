#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District_CitizenYieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class District_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb90
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
