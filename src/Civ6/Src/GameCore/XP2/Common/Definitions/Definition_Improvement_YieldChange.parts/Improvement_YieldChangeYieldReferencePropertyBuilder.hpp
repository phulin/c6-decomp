#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299010
    static const char * GetPropertySql();
    // XP2 declaration 0x2299020
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
