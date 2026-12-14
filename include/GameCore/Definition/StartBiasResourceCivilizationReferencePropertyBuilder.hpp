#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasResourceCivilizationReferencePropertyBuilder : public ScalerPropertyBuilder<StartBiasResourceCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320fd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fe0
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
