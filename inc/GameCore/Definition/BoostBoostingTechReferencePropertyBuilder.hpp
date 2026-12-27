#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostBoostingTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostBoostingTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284290
    static const char * GetPropertySql();
    // XP2 declaration 0x22842a0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * boostingTechReference);
};

} // namespace GameCore::Definition
