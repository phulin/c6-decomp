#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284380
    static const char * GetPropertySql();
    // XP2 declaration 0x2284390
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * civicReference);
};

} // namespace xp2::GameCore::Definition
