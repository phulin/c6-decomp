#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictReplaceReplacementDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<DistrictReplaceReplacementDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * replacementDistrictReference);
};

} // namespace GameCore::Definition
