#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282120
    static const char * GetPropertySql();
    // XP2 declaration 0x2282130
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
