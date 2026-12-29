#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_InvalidAdjacentFeature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b70
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
