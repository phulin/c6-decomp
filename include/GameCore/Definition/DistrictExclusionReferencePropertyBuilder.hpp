#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictExclusionReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictExclusionReferencePropertyBuilder, ExcludedDistrictReferenceCollection> {
public:
    // XP2 declaration 0x228e3a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228e430
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
