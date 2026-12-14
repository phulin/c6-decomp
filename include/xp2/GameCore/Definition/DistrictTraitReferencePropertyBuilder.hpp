#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictTraitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228f930
    static const char * GetPropertySql();
    // XP2 declaration 0x228f940
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Trait * traitReference);
};

} // namespace xp2::GameCore::Definition
