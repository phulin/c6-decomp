#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_YieldConversionProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229be20
    static const char * GetPropertySql();
    // XP2 declaration 0x229be50
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
