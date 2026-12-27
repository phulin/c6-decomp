#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingBoostedCivic; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingBoostedCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321120
    static const char * GetPropertySql();
    // XP2 declaration 0x2321130
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
