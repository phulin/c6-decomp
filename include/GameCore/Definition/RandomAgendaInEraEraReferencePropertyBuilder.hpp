#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraEraReferencePropertyBuilder : public ScalerPropertyBuilder<RandomAgendaInEraEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
