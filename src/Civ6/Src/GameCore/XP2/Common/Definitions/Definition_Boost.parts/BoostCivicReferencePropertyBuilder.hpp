#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Civic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BoostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284380
    static const char * GetPropertySql();
    // XP2 declaration 0x2284390
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
