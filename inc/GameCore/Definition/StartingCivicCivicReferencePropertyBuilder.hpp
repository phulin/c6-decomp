#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class StartingCivic; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321270
    static const char * GetPropertySql();
    // XP2 declaration 0x2321280
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Civic * civicReference);
};

} // namespace GameCore::Definition
