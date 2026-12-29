#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostBoostingTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284290
    static const char * GetPropertySql();
    // XP2 declaration 0x22842a0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * boostingTechReference);
};

} // namespace GameCore::Definition
