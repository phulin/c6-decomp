#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictMutuallyExclusiveDistrictReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>">> {
public:
    // XP2 declaration 0x228eaa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228eb30
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference);
};

} // namespace GameCore::Definition
