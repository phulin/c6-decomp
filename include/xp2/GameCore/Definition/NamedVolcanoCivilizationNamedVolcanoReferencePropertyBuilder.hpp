#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a640
    static void AssignProperty(GameCore::Definition::NamedVolcanoCivilization * namedVolcanoCivilization, const GameCore::Definition::NamedVolcano * namedVolcanoReference);
};

} // namespace xp2::GameCore::Definition
