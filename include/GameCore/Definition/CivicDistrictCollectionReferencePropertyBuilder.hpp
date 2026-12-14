#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicDistrictCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<CivicDistrictCollectionReferencePropertyBuilder, DistrictReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace GameCore::Definition
