#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyDistrictCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<TechnologyDistrictCollectionReferencePropertyBuilder, DistrictReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace GameCore::Definition
