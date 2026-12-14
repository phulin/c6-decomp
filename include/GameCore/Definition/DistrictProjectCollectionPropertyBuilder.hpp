#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>">> {
public:
    // XP2 declaration 0x228ee80
    static const char * GetPropertySql();
    // XP2 declaration 0x228eec0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

} // namespace GameCore::Definition
