#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282090
    static const char * GetPropertySql();
    // XP2 declaration 0x22820a0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * obsoleteCivicReference);
};

} // namespace xp2::GameCore::Definition
