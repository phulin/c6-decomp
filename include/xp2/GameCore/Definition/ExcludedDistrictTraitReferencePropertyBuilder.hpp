#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ExcludedDistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2292850
    static const char * GetPropertySql();
    // XP2 declaration 0x2292880
    static void AssignProperty(GameCore::Definition::ExcludedDistrict * excludedDistrict, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
