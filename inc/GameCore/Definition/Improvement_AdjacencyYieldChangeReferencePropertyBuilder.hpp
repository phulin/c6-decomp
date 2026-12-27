#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class Improvement_Adjacency; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22989e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a10
    static void AssignProperty(GameCore::Definition::Improvement_Adjacency * improvement_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};

} // namespace GameCore::Definition
