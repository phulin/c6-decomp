#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictCitizenYieldChangesReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictCitizenYieldChangesReferencePropertyBuilder, District_CitizenYieldChangeReferenceCollection> {
public:
    // XP2 declaration 0x228e020
    static const char * GetPropertySql();
    // XP2 declaration 0x228e0b0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

} // namespace GameCore::Definition
