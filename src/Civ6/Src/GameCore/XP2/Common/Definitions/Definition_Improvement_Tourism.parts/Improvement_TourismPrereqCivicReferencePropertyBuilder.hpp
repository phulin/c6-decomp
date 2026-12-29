#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement_Tourism; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Improvement_TourismPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bf0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
