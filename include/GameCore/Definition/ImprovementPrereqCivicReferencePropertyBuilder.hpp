#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<ImprovementPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
