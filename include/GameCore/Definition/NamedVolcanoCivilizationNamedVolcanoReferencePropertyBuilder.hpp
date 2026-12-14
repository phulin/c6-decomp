#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder : public ScalerPropertyBuilder<NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedVolcanoCivilization * namedVolcanoCivilization, const GameCore::Definition::NamedVolcano * namedVolcanoReference);
};

} // namespace GameCore::Definition
