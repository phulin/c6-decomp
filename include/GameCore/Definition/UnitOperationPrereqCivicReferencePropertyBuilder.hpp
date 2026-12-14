#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitOperationPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<UnitOperationPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
