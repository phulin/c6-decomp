#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class ImprovementYieldFromAppealReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22989c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference);
};

} // namespace GameCore::Definition
