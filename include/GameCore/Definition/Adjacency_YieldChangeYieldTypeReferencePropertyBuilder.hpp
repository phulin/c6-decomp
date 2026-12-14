#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangeYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22821e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22821f0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference);
};

} // namespace GameCore::Definition
