#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostGovernmentTierReferencePropertyBuilder : public ScalerPropertyBuilder<BoostGovernmentTierReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference);
};

} // namespace GameCore::Definition
