#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivicPrereqPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2289640
    static const char * GetPropertySql();
    // XP2 declaration 0x2289650
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
