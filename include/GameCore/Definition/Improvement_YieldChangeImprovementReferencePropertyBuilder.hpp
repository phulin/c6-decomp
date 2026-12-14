#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_YieldChangeImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_YieldChangeImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
