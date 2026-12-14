#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidResourceImprovementReferencePropertyBuilder : public ScalerPropertyBuilder<Improvement_ValidResourceImprovementReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Improvement_ValidResource * improvement_ValidResource, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
