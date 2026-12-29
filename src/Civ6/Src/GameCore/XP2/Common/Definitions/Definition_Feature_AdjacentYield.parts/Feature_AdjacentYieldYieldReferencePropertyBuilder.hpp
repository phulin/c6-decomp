#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Feature_AdjacentYield; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Feature_AdjacentYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293930
    static const char * GetPropertySql();
    // XP2 declaration 0x2293960
    static void AssignProperty(GameCore::Definition::Feature_AdjacentYield * feature_AdjacentYield, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
