#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>">> {
public:
    // XP2 declaration 0x2321f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f40
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace xp2::GameCore::Definition
