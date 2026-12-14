#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22989e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a10
    static void AssignProperty(GameCore::Definition::Improvement_Adjacency * improvement_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};

} // namespace xp2::GameCore::Definition
