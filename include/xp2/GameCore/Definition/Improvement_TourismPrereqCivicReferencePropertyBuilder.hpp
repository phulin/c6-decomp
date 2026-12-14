#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_TourismPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bf0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
