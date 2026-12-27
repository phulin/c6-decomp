#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ProjectReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictProjectCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictProjectCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project> > {
public:
    // XP2 declaration 0x228ee80
    static const char * GetPropertySql();
    // XP2 declaration 0x228eec0
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

} // namespace GameCore::Definition
