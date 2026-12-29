#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Project_YieldConversion; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Project_YieldConversionYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229be70
    static const char * GetPropertySql();
    // XP2 declaration 0x229be80
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
