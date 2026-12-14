#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartBiasResourceCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasResourceCivilizationReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fe0
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace xp2::GameCore::Definition
