#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class DistrictReplace; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictReplaceReplacementDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f9e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9f0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * replacementDistrictReference);
};

} // namespace GameCore::Definition
