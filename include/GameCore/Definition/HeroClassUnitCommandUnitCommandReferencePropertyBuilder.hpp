#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassUnitCommandUnitCommandReferencePropertyBuilder : public ScalerPropertyBuilder<HeroClassUnitCommandUnitCommandReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference);
};

} // namespace GameCore::Definition
