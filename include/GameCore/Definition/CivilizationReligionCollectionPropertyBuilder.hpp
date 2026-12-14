#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationReligionCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationReligionCollectionPropertyBuilder, ReligionReferenceCollection> {
public:
    // XP2 declaration 0x2289e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2289e90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

} // namespace GameCore::Definition
