#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2281f10
    static const char * GetPropertySql();
    // XP2 declaration 0x2281f50
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference);
};

} // namespace xp2::GameCore::Definition
