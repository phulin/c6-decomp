#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DistrictReferenceCollection.hpp"

namespace GameCore::Definition {

class TechnologyDistrictCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyDistrictCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District> > {
public:
    // XP2 declaration 0x2321f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321f40
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
};

} // namespace GameCore::Definition
