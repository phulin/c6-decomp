#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class District; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22843c0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
