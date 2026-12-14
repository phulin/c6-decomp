#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraVisibilityReferencePropertyBuilder : public ScalerPropertyBuilder<RandomAgendaInEraVisibilityReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference);
};

} // namespace GameCore::Definition
