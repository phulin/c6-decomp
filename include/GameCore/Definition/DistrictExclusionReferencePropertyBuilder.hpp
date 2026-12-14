#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictExclusionReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictExclusionReferencePropertyBuilder, ExcludedDistrictReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
