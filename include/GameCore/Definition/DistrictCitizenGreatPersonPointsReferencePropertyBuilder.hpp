#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictCitizenGreatPersonPointsReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictCitizenGreatPersonPointsReferencePropertyBuilder, District_CitizenGreatPersonPointReferenceCollection> {
public:
    // XP2 declaration 0x228dca0
    static const char * GetPropertySql();
    // XP2 declaration 0x228dd30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
};

} // namespace GameCore::Definition
