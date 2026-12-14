#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Project_YieldConversionProjectReferencePropertyBuilder : public ScalerPropertyBuilder<Project_YieldConversionProjectReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Project_YieldConversion * project_YieldConversion, const GameCore::Definition::Project * projectReference);
};

} // namespace GameCore::Definition
