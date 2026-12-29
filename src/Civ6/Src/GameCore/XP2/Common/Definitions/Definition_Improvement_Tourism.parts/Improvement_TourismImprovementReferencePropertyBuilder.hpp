#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_Tourism; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_TourismImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bc0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace GameCore::Definition
