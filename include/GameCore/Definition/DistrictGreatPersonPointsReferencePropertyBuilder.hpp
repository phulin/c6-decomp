#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictGreatPersonPointsReferencePropertyBuilder : public CollectionPropertyBuilder<DistrictGreatPersonPointsReferencePropertyBuilder, District_GreatPersonPointReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

} // namespace GameCore::Definition
