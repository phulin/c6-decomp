#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MajorStartingUnitEraReferencePropertyBuilder : public ScalerPropertyBuilder<MajorStartingUnitEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
