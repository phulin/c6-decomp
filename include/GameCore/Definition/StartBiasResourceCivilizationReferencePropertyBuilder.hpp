#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasResourceCivilizationReferencePropertyBuilder : public ScalerPropertyBuilder<StartBiasResourceCivilizationReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
