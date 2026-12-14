#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitOperationPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<UnitOperationPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
