#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidFeature; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidFeaturePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e30
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
