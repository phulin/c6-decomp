#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivicDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>">> {
public:
    // XP2 declaration 0x22880f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288130
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace xp2::GameCore::Definition
