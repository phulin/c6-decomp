#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyPrereqTechCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyPrereqTechCollectionPropertyBuilder, TechnologyPrereqReferenceCollection> {
public:
    static const char * GetPropertySql();
    // XP2 declaration 0x2322430
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection);
};

} // namespace GameCore::Definition
