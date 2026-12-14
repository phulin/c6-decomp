#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class LeaderInheritLeaderReferencePropertyBuilder : public ScalerPropertyBuilder<LeaderInheritLeaderReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Leader * leader, const GameCore::Definition::Leader * inheritLeaderReference);
};

} // namespace GameCore::Definition
