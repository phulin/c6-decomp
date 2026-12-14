#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedMountainCivilizationNamedMountainReferencePropertyBuilder : public ScalerPropertyBuilder<NamedMountainCivilizationNamedMountainReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedMountainCivilization * namedMountainCivilization, const GameCore::Definition::NamedMountain * namedMountainReference);
};

} // namespace GameCore::Definition
