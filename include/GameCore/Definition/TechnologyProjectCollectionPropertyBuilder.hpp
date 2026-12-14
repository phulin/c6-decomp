#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyProjectCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyProjectCollectionPropertyBuilder, ProjectReferenceCollection> {
public:
    // XP2 declaration 0x2322720
    static const char * GetPropertySql();
    // XP2 declaration 0x2322730
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ProjectReferenceCollection && projectCollection);
};

} // namespace GameCore::Definition
