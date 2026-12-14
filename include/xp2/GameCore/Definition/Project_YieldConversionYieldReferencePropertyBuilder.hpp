#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_YieldConversionYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_YieldConversionYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229be70
    static const char * GetPropertySql();
    // XP2 declaration 0x229be80
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
