#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_YieldConversionYieldReferencePropertyBuilder : public ScalerPropertyBuilder<Project_YieldConversionYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
