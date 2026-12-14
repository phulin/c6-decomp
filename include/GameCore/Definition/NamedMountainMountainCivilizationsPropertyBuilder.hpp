#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedMountainMountainCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedMountainMountainCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    // XP2 declaration 0x229a110
    static const char * GetPropertySql();
    // XP2 declaration 0x229a150
    static void AssignProperty(GameCore::Definition::NamedMountain * namedMountain, GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
};

} // namespace GameCore::Definition
