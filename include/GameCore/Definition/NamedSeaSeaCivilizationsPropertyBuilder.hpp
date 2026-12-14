#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedSeaSeaCivilizationsPropertyBuilder : public CollectionPropertyBuilder<NamedSeaSeaCivilizationsPropertyBuilder, CivilizationReferenceCollection> {
public:
    // XP2 declaration 0x229a440
    static const char * GetPropertySql();
    // XP2 declaration 0x229a480
    static void AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
};

} // namespace GameCore::Definition
