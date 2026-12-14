#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>">> {
public:
    // XP2 declaration 0x22880f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288130
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace GameCore::Definition
