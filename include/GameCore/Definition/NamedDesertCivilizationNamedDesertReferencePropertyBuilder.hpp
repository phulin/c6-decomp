#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedDesertCivilizationNamedDesertReferencePropertyBuilder : public ScalerPropertyBuilder<NamedDesertCivilizationNamedDesertReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299f50
    static const char * GetPropertySql();
    // XP2 declaration 0x2299fe0
    static void AssignProperty(GameCore::Definition::NamedDesertCivilization * namedDesertCivilization, const GameCore::Definition::NamedDesert * namedDesertReference);
};

} // namespace GameCore::Definition
