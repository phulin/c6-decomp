#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangeYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22821e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22821f0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference);
};

} // namespace xp2::GameCore::Definition
