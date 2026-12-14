#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartingGovernmentGovernmentReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321300
    static const char * GetPropertySql();
    // XP2 declaration 0x2321310
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Government * governmentReference);
};

} // namespace GameCore::Definition
