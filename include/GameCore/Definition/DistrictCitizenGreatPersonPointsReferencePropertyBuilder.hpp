#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictCitizenGreatPersonPointsReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictCitizenGreatPersonPointsReferencePropertyBuilder, District_CitizenGreatPersonPointReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference);
};

} // namespace GameCore::Definition
