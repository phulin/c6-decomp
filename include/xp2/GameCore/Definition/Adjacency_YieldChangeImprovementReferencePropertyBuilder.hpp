#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2282000
    static const char * GetPropertySql();
    // XP2 declaration 0x2282060
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
