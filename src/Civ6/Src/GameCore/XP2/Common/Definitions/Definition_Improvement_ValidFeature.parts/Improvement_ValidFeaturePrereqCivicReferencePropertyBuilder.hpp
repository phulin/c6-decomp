#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement_ValidFeature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e00
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
