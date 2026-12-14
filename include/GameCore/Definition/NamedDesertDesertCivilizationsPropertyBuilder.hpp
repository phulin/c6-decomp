#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedDesertDesertCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedDesertDesertCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::NamedDesert * namedDesert, GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
};

} // namespace GameCore::Definition
