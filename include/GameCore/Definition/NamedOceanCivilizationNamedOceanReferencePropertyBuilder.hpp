#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedOceanCivilizationNamedOceanReferencePropertyBuilder : public ScalerPropertyBuilder<NamedOceanCivilizationNamedOceanReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference);
};

} // namespace GameCore::Definition
