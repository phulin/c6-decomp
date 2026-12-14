#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedDesertDesertCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedDesertDesertCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    // XP2 declaration 0x2299ef0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299f30
    static void AssignProperty(GameCore::Definition::NamedDesert * namedDesert, GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
};

} // namespace GameCore::Definition
