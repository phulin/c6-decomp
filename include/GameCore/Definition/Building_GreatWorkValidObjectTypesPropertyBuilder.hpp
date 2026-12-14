#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_GreatWorkValidObjectTypesPropertyBuilder : public CollectionPropertyBuilder<Building_GreatWorkValidObjectTypesPropertyBuilder, GreatWorkObjectTypeReferenceCollection> {
public:
    // XP2 declaration 0x22876b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287760
    static void AssignProperty(GameCore::Definition::Building_GreatWork * building_GreatWork, GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
};

} // namespace GameCore::Definition
