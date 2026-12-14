#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyEmbarkUnitReferencePropertyBuilder : public ScalerPropertyBuilder<TechnologyEmbarkUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Unit * embarkUnitReference);
};

} // namespace GameCore::Definition
