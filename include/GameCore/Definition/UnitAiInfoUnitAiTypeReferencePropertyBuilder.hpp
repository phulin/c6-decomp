#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitAiInfoUnitAiTypeReferencePropertyBuilder : public ScalerPropertyBuilder<UnitAiInfoUnitAiTypeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference);
};

} // namespace GameCore::Definition
