#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class DistrictReplace; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DistrictReplaceReferenceCollection.hpp"

namespace GameCore::Definition {

class DistrictReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f520
    static const char * GetPropertySql();
    // XP2 declaration 0x228f530
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
