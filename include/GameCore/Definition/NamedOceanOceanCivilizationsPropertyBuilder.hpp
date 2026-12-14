#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedOceanOceanCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedOceanOceanCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    // XP2 declaration 0x229a220
    static const char * GetPropertySql();
    // XP2 declaration 0x229a260
    static void AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
};

} // namespace GameCore::Definition
