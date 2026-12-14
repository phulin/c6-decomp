#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
