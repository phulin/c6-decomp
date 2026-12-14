#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Project_YieldConversionProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Project_YieldConversionProjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229be20
    static const char * GetPropertySql();
    // XP2 declaration 0x229be50
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference);
};

} // namespace xp2::GameCore::Definition
