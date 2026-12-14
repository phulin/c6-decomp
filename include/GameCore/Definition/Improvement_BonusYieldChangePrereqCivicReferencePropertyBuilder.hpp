#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
