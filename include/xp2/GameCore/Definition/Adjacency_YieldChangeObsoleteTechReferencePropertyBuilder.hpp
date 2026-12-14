#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22820c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22820d0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * obsoleteTechReference);
};

} // namespace xp2::GameCore::Definition
