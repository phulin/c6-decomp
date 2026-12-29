#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class Civic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Adjacency_YieldChangePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22820f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282100
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
