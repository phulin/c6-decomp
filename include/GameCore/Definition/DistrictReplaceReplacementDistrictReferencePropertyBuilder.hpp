#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictReplaceReplacementDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228f9e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9f0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * replacementDistrictReference);
};

} // namespace GameCore::Definition
