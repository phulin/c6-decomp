#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Adjacency_YieldChangeYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22821e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22821f0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference);
};

} // namespace GameCore::Definition
