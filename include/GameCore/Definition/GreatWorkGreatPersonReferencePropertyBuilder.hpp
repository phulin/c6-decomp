#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkGreatPersonReferencePropertyBuilder : public ScalerPropertyBuilder<GreatWorkGreatPersonReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
};

} // namespace GameCore::Definition
