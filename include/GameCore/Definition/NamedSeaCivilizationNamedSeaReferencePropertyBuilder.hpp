#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedSeaCivilizationNamedSeaReferencePropertyBuilder : public ScalerPropertyBuilder<NamedSeaCivilizationNamedSeaReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedSeaCivilization * namedSeaCivilization, const GameCore::Definition::NamedSea * namedSeaReference);
};

} // namespace GameCore::Definition
