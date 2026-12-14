#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassUnitReferencePropertyBuilder : public ScalerPropertyBuilder<HeroClassUnitReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
