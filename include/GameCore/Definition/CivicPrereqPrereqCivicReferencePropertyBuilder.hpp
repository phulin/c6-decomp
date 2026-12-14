#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicPrereqPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2289640
    static const char * GetPropertySql();
    // XP2 declaration 0x2289650
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
