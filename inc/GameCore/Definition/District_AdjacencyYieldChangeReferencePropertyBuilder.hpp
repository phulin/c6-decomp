#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class District_Adjacency; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_AdjacencyYieldChangeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_AdjacencyYieldChangeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fa10
    static const char * GetPropertySql();
    // XP2 declaration 0x228fa90
    static void AssignProperty(GameCore::Definition::District_Adjacency * district_Adjacency, const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
};

} // namespace GameCore::Definition
