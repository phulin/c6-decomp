#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_GreatWorkValidObjectTypesPropertyBuilder : public CollectionPropertyBuilder<Building_GreatWorkValidObjectTypesPropertyBuilder, GreatWorkObjectTypeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_GreatWork * building_GreatWork, GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
};

} // namespace GameCore::Definition
