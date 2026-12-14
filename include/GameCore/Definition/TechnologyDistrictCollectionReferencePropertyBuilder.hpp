#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyDistrictCollectionReferencePropertyBuilder : public CollectionPropertyBuilder<TechnologyDistrictCollectionReferencePropertyBuilder, DistrictReferenceCollection> {
public:
    // XP2 declaration 0x2321f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f40
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace GameCore::Definition
