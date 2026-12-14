#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedRiverCivilizationNamedRiverReferencePropertyBuilder : public ScalerPropertyBuilder<NamedRiverCivilizationNamedRiverReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedRiverCivilization * namedRiverCivilization, const GameCore::Definition::NamedRiver * namedRiverReference);
};

} // namespace GameCore::Definition
