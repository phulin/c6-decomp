#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Adjacency_YieldChange; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282120
    static const char * GetPropertySql();
    // XP2 declaration 0x2282130
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
