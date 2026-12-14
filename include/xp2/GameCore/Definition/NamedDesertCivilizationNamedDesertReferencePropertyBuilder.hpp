#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedDesertCivilizationNamedDesertReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299f50
    static const char * GetPropertySql();
    // XP2 declaration 0x2299fe0
    static void AssignProperty(GameCore::Definition::NamedDesertCivilization * namedDesertCivilization, const GameCore::Definition::NamedDesert * namedDesertReference);
};

} // namespace xp2::GameCore::Definition
