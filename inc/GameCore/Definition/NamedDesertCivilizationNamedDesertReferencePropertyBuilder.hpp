#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedDesert; }
namespace GameCore::Definition { class NamedDesertCivilization; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedDesertCivilizationNamedDesertReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299f50
    static const char * GetPropertySql();
    // XP2 declaration 0x2299fe0
    static void AssignProperty(GameCore::Definition::NamedDesertCivilization * namedDesertCivilization, const GameCore::Definition::NamedDesert * namedDesertReference);
};

} // namespace GameCore::Definition
