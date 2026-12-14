#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedLakeCivilizationNamedLakeReferencePropertyBuilder : public ScalerPropertyBuilder<NamedLakeCivilizationNamedLakeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference);
};

} // namespace GameCore::Definition
