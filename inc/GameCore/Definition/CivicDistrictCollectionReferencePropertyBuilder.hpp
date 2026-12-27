#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DistrictReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> > {
public:
    // XP2 declaration 0x22880f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288130
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace GameCore::Definition
