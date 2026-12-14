#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionPropertyBuilder : public CollectionPropertyBuilder<CivilizationCitizenNameCollectionPropertyBuilder, CivilizationCitizenNameReferenceCollection> {
public:
    // XP2 declaration 0x22896d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289790
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
};

} // namespace GameCore::Definition
