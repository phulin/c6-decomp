#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictReplaceBaseDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228f990
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9c0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * baseDistrictReference);
};

} // namespace xp2::GameCore::Definition
